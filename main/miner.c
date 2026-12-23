// Lucky Little Lottery: the hashing task.
// Uses the ESP32-C5's built-in SHA-256 circuit with a saved midstate (it can resume from one).
// Every way of hashing is checked against plain software before it's trusted, and every guess that could count
// (a share or a new best) is worked out again in software before it's used. Software is the fallback.
//
// The startup speed test tries several ways of driving the circuit and keeps the fastest one that gives the right
// answers. On the ESP32-C5 the circuit sits on a 40 MHz bus (ESP-IDF runs the bus at a sixth of the CPU's 240 MHz),
// so most of the time goes to talking to it, and the CPU spends the rest waiting. The newer ways use that:
//   overlap:  write the next block's words while the circuit is still busy with this one
//   gaps:     while the circuit is busy, the CPU works on another guess in software instead of just waiting
//   tight:    the same steps as overlap, written so the chip keeps the circuit's address and the midstate in its own
//             registers, so nothing extra happens between talking to the circuit (1.0.3)
// Nothing here changes a clock, a voltage or any safety setting. It only changes the order of the same steps.
#include "miner.h"
#include "mine.h"
#include <string.h>
#include <stdio.h>
#ifndef MINER_HOST
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_task_wdt.h"
#include "esp_log.h"
#include "esp_cpu.h"
#include "sha/sha_core.h"
#include "hal/sha_ll.h"
#include "soc/reg_base.h"
#define LOGW(...) ESP_LOGW("miner",__VA_ARGS__)
// the circuit's registers through one base address the compiler keeps in a register
#define TBASE_DECL volatile uint32_t *B=(volatile uint32_t*)DR_REG_SHA_BASE;__asm__ volatile("":"+r"(B));
#define TW(a,v) (B[((a)-DR_REG_SHA_BASE)>>2]=(v))
#define TR(a) (B[((a)-DR_REG_SHA_BASE)>>2])
static inline uint32_t cycles(void){return esp_cpu_get_cycle_count();}
#else
#include "miner_host.h"   // a pretend SHA circuit, for testing on a computer
#define TBASE_DECL
#define TW(a,v) REG_WRITE((a),(v))
#define TR(a) REG_READ(a)
static inline uint32_t cycles(void){return (uint32_t)(esp_timer_get_time()*240);}
#endif

volatile bool g_mine_on;volatile float g_duty=1;volatile double g_rate,g_best,g_life_best;volatile uint32_t g_shares;volatile uint64_t g_guesses;
volatile bool ev_best,ev_share,ev_block;

// ---------------- the ways of hashing
enum{P_SW=0,P_FULL=1,P_FAST=2,P_OVA=3,P_OVAB=4,P_TIGHT=5,P_TIGHT2=6,P_N=7};
static const char *PNAME[P_N]={"software","full","fast","overlap","overlap+","tight","tight2"};
typedef struct{uint8_t pipe;int8_t k1,k2;}meth_t;   // k1, k2: software rounds done in the two waits (0 none, -1 a round at a time until the circuit is done)
static meth_t s_m={P_SW,0,0};   // the one in use
static meth_t s_safe={P_SW,0,0};// the plainest one that passed, used if the one in use ever gives a wrong answer
static int s_bad;               // wrong answers seen from the circuit
static double s_test_rate;      // what the speed test measured for the one it picked
static double s_block_us;       // how long the circuit takes for one block, measured at startup
bool miner_uses_hw(void){return s_m.pipe!=P_SW;}
const char *miner_method(void){static char b[24];if(s_m.k1||s_m.k2)snprintf(b,sizeof b,"%s %d/%d",PNAME[s_m.pipe],s_m.k1,s_m.k2);else snprintf(b,sizeof b,"%s",PNAME[s_m.pipe]);return b;}
double miner_test_rate(void){return s_test_rate;}
double miner_block_us(void){return s_block_us;}

#define MW(i,v) REG_WRITE(SHA_M_MEM+(i)*4,(v))
#define HW(i,v) REG_WRITE(SHA_H_MEM+(i)*4,(v))
#define HR(i)   REG_READ(SHA_H_MEM+(i)*4)
#define BUSY()  REG_READ(SHA_BUSY_REG)

// ---------------- the second guesser: software SHA-256, a few rounds at a time, run while the circuit is busy.
// It takes nonces from the top down while the circuit goes from the bottom up, so the two never meet.
// 1.0.3: unrolled, and everything that's the same for every nonce of a job is worked out once per job
// (the first 3 rounds, and the parts of the message words that don't depend on the nonce). See swfast.h.
static const DRAM_ATTR uint32_t KK[64]={
 0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
 0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
 0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
 0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
typedef struct{
    uint32_t st[8];                 // working state (a..h)
    uint32_t w1[64],w2[64];         // the message words that change from guess to guess, for hash 1 and hash 2
    uint32_t kw1[18],cp1[64],kcp1[64];  // per job: round constant + word (rounds 4..17), the fixed part of words 18..63 (alone and with the round constant)
    uint32_t mid[8],s3[8];          // midstate, and the state after the 3 rounds that are the same for every nonce
    int seg;                        // where the next piece starts
    uint32_t nonce;                 // the guess being worked on (counts down)
    uint32_t lim,done;              // tops at or under lim are kept for checking; done counts finished guesses
    uint32_t found[8];int nfound;   // nonces that could matter
    uint32_t last_nonce,last_top;   // the latest finished guess, for spot checks
    uint32_t *rec;int nrec,maxrec;  // speed test only: every top word, in order
}swj_t;
static swj_t s_sj;
#define ROR(x,n) (((x)>>(n))|((x)<<(32-(n))))
static inline uint32_t be32p(const uint8_t *p){return (uint32_t)p[0]<<24|(uint32_t)p[1]<<16|(uint32_t)p[2]<<8|p[3];}
#include "swfast.h"
static void sw_init(swj_t *j,const uint32_t mid[8],const uint8_t tail[12],uint32_t top_nonce){
    memcpy(j->mid,mid,32);j->nonce=top_nonce;
    uint32_t W[18];memset(W,0,sizeof W);W[0]=be32p(tail);W[1]=be32p(tail+4);W[2]=be32p(tail+8);W[4]=0x80000000;W[15]=640;
    for(int r=16;r<18;r++)W[r]=S1x(W[r-2])+W[r-7]+S0x(W[r-15])+W[r-16];   // these never use word 3 (the nonce)
    uint32_t a=mid[0],b=mid[1],c=mid[2],d=mid[3],e=mid[4],f=mid[5],g=mid[6],h=mid[7];
    for(int r=0;r<3;r++){uint32_t t1=h+S1(e)+CH(e,f,g)+KK[r]+W[r];uint32_t t2=S0(a)+MAJ(a,b,c);h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}
    j->s3[0]=a;j->s3[1]=b;j->s3[2]=c;j->s3[3]=d;j->s3[4]=e;j->s3[5]=f;j->s3[6]=g;j->s3[7]=h;
    for(int r=4;r<18;r++)j->kw1[r]=KK[r]+W[r];
    for(int r=18;r<64;r++){uint32_t v=0;
        if(swf_c1(r-2))v+=S1x(W[r-2]);if(swf_c1(r-7))v+=W[r-7];if(swf_c1(r-15))v+=S0x(W[r-15]);if(swf_c1(r-16))v+=W[r-16];
        j->cp1[r]=v;j->kcp1[r]=v+KK[r];}
    j->nfound=0;j->done=0;j->last_nonce=0;j->last_top=0;
    j->w1[3]=__builtin_bswap32(j->nonce);memcpy(j->st,j->s3,32);j->seg=0;
}

// ---------------- hardware: the plain way, two hardware blocks per guess
static uint32_t s_mid[8];       // midstate, in the circuit's byte order (plain memory order)
static uint32_t s_b2[16];       // second header block: 12 tail bytes, nonce, padding for 640 bits
static uint32_t s_b3[16]={0,0,0,0,0,0,0,0,0x00000080,0,0,0,0,0,0,0x00010000}; // 32-byte hash + padding for 256 bits

static volatile bool s_stuck;   // the circuit stayed busy far longer than a block takes: nothing it says is trusted
#define WAIT_MAX 200000
static inline void hw_wait(void){int n=0;while(sha_ll_busy())if(++n>WAIT_MAX){s_stuck=true;break;}}
static void hw_mid(const uint8_t hdr[80]){
    sha_ll_set_mode(SHA2_256);
    sha_ll_fill_text_block(hdr,16);sha_ll_start_block(SHA2_256);hw_wait();
    sha_ll_read_digest(SHA2_256,s_mid,8);
    memcpy(s_b2,hdr+64,12);s_b2[4]=0x00000080;for(int i=5;i<15;i++)s_b2[i]=0;s_b2[15]=0x80020000;
}
static inline IRAM_ATTR void hw_one(uint32_t nonce,uint32_t out[8]){
    s_b2[3]=nonce;
    sha_ll_write_digest(SHA2_256,s_mid,8);
    sha_ll_fill_text_block(s_b2,16);sha_ll_continue_block(SHA2_256);hw_wait();
    sha_ll_read_digest(SHA2_256,s_b3,8);
    sha_ll_fill_text_block(s_b3,16);sha_ll_start_block(SHA2_256);hw_wait();
    sha_ll_read_digest(SHA2_256,out,8);
}
static void hw_take(const uint8_t hdr[80]){esp_sha_acquire_hardware();hw_mid(hdr);}   // also puts the circuit in SHA-256 mode

// ---------------- hardware: the quick ways. The circuit keeps its message words between blocks, so only the words
// that change are written, and only the top word of the result is read unless it could matter.
// A wait never runs forever: if the circuit ever stayed busy, the run is marked as stuck, its answers aren't trusted,
// and the miner steps back to a plainer way, instead of hanging until the watchdog restarts the POOM.
static inline __attribute__((always_inline)) void wait_gap(int k){
    int n=0;
    if(k>0){swf_run(&s_sj,k);while(BUSY())if(++n>WAIT_MAX){s_stuck=true;break;}}
    else if(k<0){while(BUSY()){swf_run(&s_sj,1);if(++n>WAIT_MAX){s_stuck=true;break;}}}
    else while(BUSY())if(++n>WAIT_MAX){s_stuck=true;break;}
}
// n guesses from nonce. Stops at the first one whose top word is at or under lim and copies its whole result to out.
// Returns how many it got through before that (n if none). tops, if given, gets every top word (checks only).
static inline __attribute__((always_inline)) int scan_core(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,
                                                          const int ovA,const int ovB,int k1,int k2){
    const uint32_t t0=s_b2[0],t1=s_b2[1],t2=s_b2[2];
    HW(0,s_mid[0]);HW(1,s_mid[1]);HW(2,s_mid[2]);HW(3,s_mid[3]);HW(4,s_mid[4]);HW(5,s_mid[5]);HW(6,s_mid[6]);HW(7,s_mid[7]);
    MW(0,t0);MW(1,t1);MW(2,t2);MW(3,nonce);MW(4,0x00000080);for(int i=5;i<15;i++)MW(i,0);MW(15,0x80020000);
    for(int i=0;i<n;i++){
        REG_WRITE(SHA_CONTINUE_REG,1);
        if(ovB){MW(8,0x00000080);MW(15,0x00010000);}          // the second hash's padding, written while the first one runs
        wait_gap(k1);if(s_stuck)return i;   // the circuit stayed busy: stop now, nothing it says is trusted
        MW(0,HR(0));MW(1,HR(1));MW(2,HR(2));MW(3,HR(3));MW(4,HR(4));MW(5,HR(5));MW(6,HR(6));MW(7,HR(7));
        if(!ovB){MW(8,0x00000080);MW(15,0x00010000);}
        REG_WRITE(SHA_START_REG,1);
        if(ovA&&i+1<n){MW(0,t0);MW(1,t1);MW(2,t2);MW(3,nonce+i+1);MW(4,0x00000080);MW(5,0);MW(6,0);MW(7,0);MW(8,0);MW(15,0x80020000);}   // the next guess, written while this one runs
        wait_gap(k2);if(s_stuck)return i;
        uint32_t top=HR(7);
        if(tops)tops[i]=top;
        if(top<=lim){if(out)for(int k=0;k<8;k++)out[k]=HR(k);return i;}
        HW(0,s_mid[0]);HW(1,s_mid[1]);HW(2,s_mid[2]);HW(3,s_mid[3]);HW(4,s_mid[4]);HW(5,s_mid[5]);HW(6,s_mid[6]);HW(7,s_mid[7]);
        if(!ovA){MW(0,t0);MW(1,t1);MW(2,t2);MW(3,nonce+i+1);MW(4,0x00000080);MW(5,0);MW(6,0);MW(7,0);MW(8,0);MW(15,0x80020000);}
    }
    return n;
}
// 1.0.3: the same steps as overlap+, with the circuit's address and the midstate kept in the chip's registers.
// rf: read all 8 words of the first hash before writing any of them back (tight2), or one at a time (tight).
#define TWAIT(k) do{int c_=0;if((k)>0){swf_run(&s_sj,(k));while(TR(SHA_BUSY_REG))if(++c_>WAIT_MAX){s_stuck=true;break;}} \
    else if((k)<0){while(TR(SHA_BUSY_REG)){swf_run(&s_sj,1);if(++c_>WAIT_MAX){s_stuck=true;break;}}} \
    else while(TR(SHA_BUSY_REG))if(++c_>WAIT_MAX){s_stuck=true;break;}}while(0)
static inline __attribute__((always_inline)) int tight_core(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,const int rf,int k1,int k2){
    TBASE_DECL
    const uint32_t m0=s_mid[0],m1=s_mid[1],m2=s_mid[2],m3=s_mid[3],m4=s_mid[4],m5=s_mid[5],m6=s_mid[6],m7=s_mid[7];
    const uint32_t t0=s_b2[0],t1=s_b2[1],t2=s_b2[2];
    TW(SHA_H_MEM+0,m0);TW(SHA_H_MEM+4,m1);TW(SHA_H_MEM+8,m2);TW(SHA_H_MEM+12,m3);TW(SHA_H_MEM+16,m4);TW(SHA_H_MEM+20,m5);TW(SHA_H_MEM+24,m6);TW(SHA_H_MEM+28,m7);
    TW(SHA_M_MEM+0,t0);TW(SHA_M_MEM+4,t1);TW(SHA_M_MEM+8,t2);TW(SHA_M_MEM+12,nonce);TW(SHA_M_MEM+16,0x00000080);
    TW(SHA_M_MEM+20,0);TW(SHA_M_MEM+24,0);TW(SHA_M_MEM+28,0);TW(SHA_M_MEM+32,0);TW(SHA_M_MEM+36,0);TW(SHA_M_MEM+40,0);
    TW(SHA_M_MEM+44,0);TW(SHA_M_MEM+48,0);TW(SHA_M_MEM+52,0);TW(SHA_M_MEM+56,0);TW(SHA_M_MEM+60,0x80020000);
    int i=0;
    for(;;){
        TW(SHA_CONTINUE_REG,1);
        TW(SHA_M_MEM+32,0x00000080);TW(SHA_M_MEM+60,0x00010000);   // the second hash's padding, while the first one runs
        TWAIT(k1);if(s_stuck)return i;   // the circuit stayed busy: stop now, nothing it says is trusted
        if(rf){uint32_t h0=TR(SHA_H_MEM+0),h1=TR(SHA_H_MEM+4),h2=TR(SHA_H_MEM+8),h3=TR(SHA_H_MEM+12),h4=TR(SHA_H_MEM+16),h5=TR(SHA_H_MEM+20),h6=TR(SHA_H_MEM+24),h7=TR(SHA_H_MEM+28);
            TW(SHA_M_MEM+0,h0);TW(SHA_M_MEM+4,h1);TW(SHA_M_MEM+8,h2);TW(SHA_M_MEM+12,h3);TW(SHA_M_MEM+16,h4);TW(SHA_M_MEM+20,h5);TW(SHA_M_MEM+24,h6);TW(SHA_M_MEM+28,h7);}
        else{TW(SHA_M_MEM+0,TR(SHA_H_MEM+0));TW(SHA_M_MEM+4,TR(SHA_H_MEM+4));TW(SHA_M_MEM+8,TR(SHA_H_MEM+8));TW(SHA_M_MEM+12,TR(SHA_H_MEM+12));
            TW(SHA_M_MEM+16,TR(SHA_H_MEM+16));TW(SHA_M_MEM+20,TR(SHA_H_MEM+20));TW(SHA_M_MEM+24,TR(SHA_H_MEM+24));TW(SHA_M_MEM+28,TR(SHA_H_MEM+28));}
        TW(SHA_START_REG,1);
        // the next guess's words, while this one runs (the next call writes them all again if this was the last one)
        TW(SHA_M_MEM+0,t0);TW(SHA_M_MEM+4,t1);TW(SHA_M_MEM+8,t2);TW(SHA_M_MEM+12,nonce+i+1);TW(SHA_M_MEM+16,0x00000080);
        TW(SHA_M_MEM+20,0);TW(SHA_M_MEM+24,0);TW(SHA_M_MEM+28,0);TW(SHA_M_MEM+32,0);TW(SHA_M_MEM+60,0x80020000);
        TWAIT(k2);if(s_stuck)return i;
        uint32_t top=TR(SHA_H_MEM+28);
        if(tops)tops[i]=top;
        if(top<=lim){if(out){out[0]=TR(SHA_H_MEM+0);out[1]=TR(SHA_H_MEM+4);out[2]=TR(SHA_H_MEM+8);out[3]=TR(SHA_H_MEM+12);
            out[4]=TR(SHA_H_MEM+16);out[5]=TR(SHA_H_MEM+20);out[6]=TR(SHA_H_MEM+24);out[7]=top;}return i;}
        if(++i>=n)return n;
        TW(SHA_H_MEM+0,m0);TW(SHA_H_MEM+4,m1);TW(SHA_H_MEM+8,m2);TW(SHA_H_MEM+12,m3);TW(SHA_H_MEM+16,m4);TW(SHA_H_MEM+20,m5);TW(SHA_H_MEM+24,m6);TW(SHA_H_MEM+28,m7);
    }
}
// the hot loops, kept in the chip's fast internal memory
static int __attribute__((noinline)) IRAM_ATTR scan_fast(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return scan_core(nonce,n,lim,out,tops,0,0,k1,k2);}
static int __attribute__((noinline)) IRAM_ATTR scan_ova (uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return scan_core(nonce,n,lim,out,tops,1,0,k1,k2);}
static int __attribute__((noinline)) IRAM_ATTR scan_ovab(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return scan_core(nonce,n,lim,out,tops,1,1,k1,k2);}
static int __attribute__((noinline)) IRAM_ATTR scan_tight(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return tight_core(nonce,n,lim,out,tops,0,k1,k2);}
static int __attribute__((noinline)) IRAM_ATTR scan_tight2(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return tight_core(nonce,n,lim,out,tops,1,k1,k2);}
static int scan(meth_t m,uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops){
    switch(m.pipe){case P_OVA:return scan_ova(nonce,n,lim,out,tops,m.k1,m.k2);case P_OVAB:return scan_ovab(nonce,n,lim,out,tops,m.k1,m.k2);
        case P_TIGHT:return scan_tight(nonce,n,lim,out,tops,m.k1,m.k2);case P_TIGHT2:return scan_tight2(nonce,n,lim,out,tops,m.k1,m.k2);
        default:return scan_fast(nonce,n,lim,out,tops,m.k1,m.k2);}
}

// ---------------- speed test
static const char *GENESIS="0100000000000000000000000000000000000000000000000000000000000000000000003ba3edfd7a7b12b27ac72c3e67768f617fc81bc3888a51323a9fb8aa4b1e5e4a29ab5f49ffff001d1dac2b7c";
static uint32_t sw_top(const sha_state *mid,const uint8_t hdr[80],uint32_t nonce,uint8_t s[32]){
    sw_hash_nonce(mid,hdr+64,nonce,s);return s[28]|s[29]<<8|s[30]<<16|(uint32_t)s[31]<<24;}
// does a quick way give the same answers as software? Every top word of 4 runs of 64 guesses (one has the real genesis
// nonce, one has software pieces in the waits), plus whole results at the start and in the middle of a run.
static bool check_pipe(int pipe,const uint8_t h[80],const sha_state *mid){
    uint32_t tops[64],o[8];uint8_t s[32];s_stuck=false;
    for(int rep=0;rep<4;rep++){
        meth_t m={pipe,rep==3?3:0,rep==3?-1:0};uint32_t base=0x7c2bac1d-32+rep*977;
        sw_init(&s_sj,mid->h,h+64,0xffffffff);
        hw_take(h);for(int i=0;i<64&&!s_stuck;){i+=scan(m,base+i,64-i,0,NULL,tops+i);if(i<64)i++;}esp_sha_release_hardware();   // lim 0: only a top word of 0 stops it (the genesis nonce's does)
        if(s_stuck){s_stuck=false;return false;}
        for(int i=0;i<64;i++)if(tops[i]!=sw_top(mid,h,base+i,s))return false;
        int j=1;while(j<63&&tops[j]>=tops[0])j++;   // the first guess that beats the first one: the run stops there
        if(j<63){hw_take(h);int at=scan(m,base,64,tops[j],o,NULL);esp_sha_release_hardware();sw_top(mid,h,base+j,s);
            if(at!=j||memcmp(o,s,32)){s_stuck=false;return false;}}
        hw_take(h);int at=scan(m,base+64,8,0xffffffff,o,NULL);esp_sha_release_hardware();sw_top(mid,h,base+64,s);
        if(at!=0||memcmp(o,s,32)||s_stuck){s_stuck=false;return false;}
    }
    return true;
}
// the software guesser: 96 guesses in a row, run in pieces of every size it's used with, against plain software
static bool check_sw(const uint8_t h[80],const sha_state *mid){
    uint32_t tops[96];uint8_t s[32];const uint32_t top0=0x7c2bac1d+40;
    sw_init(&s_sj,mid->h,h+64,top0);s_sj.rec=tops;s_sj.nrec=0;s_sj.maxrec=96;s_sj.lim=0;
    for(int g=0;g<20000&&s_sj.nrec<96;g++)swf_run(&s_sj,1+g%7);
    s_sj.rec=NULL;if(s_sj.nrec<96)return false;
    for(int i=0;i<96;i++)if(tops[i]!=sw_top(mid,h,top0-i,s))return false;
    if(s_sj.nfound<1||s_sj.found[0]!=0x7c2bac1d)return false;   // the genesis nonce's top word is 0: it must be found
    return true;
}
static double time_meth(meth_t m,const uint8_t h[80],const sha_state *mid,int ms){
    int64_t t0=esp_timer_get_time(),end=t0+ms*1000LL;uint64_t n=0;uint32_t o[8];uint8_t s[32];uint32_t nonce=0;s_stuck=false;
    sw_init(&s_sj,mid->h,h+64,0xffffffff);s_sj.lim=0;
    while(esp_timer_get_time()<end){
        if(m.pipe==P_SW){for(int i=0;i<256;i++)sw_hash_nonce(mid,h+64,nonce+i,s);n+=256;nonce+=256;}
        else if(m.pipe==P_FULL){hw_take(h);for(int i=0;i<2048&&!s_stuck;i++)hw_one(nonce+i,o);esp_sha_release_hardware();n+=2048;nonce+=2048;}
        else{uint32_t d0=s_sj.done;hw_take(h);int r=scan(m,nonce,2048,0,o,NULL);esp_sha_release_hardware();r=r<2048?r+1:r;n+=r+(s_sj.done-d0);nonce+=r;}
        s_sj.nfound=0;esp_task_wdt_reset();vTaskDelay(1);
        if(s_stuck){s_stuck=false;return 0;}   // the circuit stayed busy: never pick this one
    }
    return n*1e6/(double)(esp_timer_get_time()-t0);
}
// how long one block takes in the circuit (for the Speed page): CPU cycles from the start until it's no longer busy
static void measure_block(const uint8_t h[80]){
    uint32_t best=0xffffffff;
    hw_take(h);
    for(int i=0;i<32;i++){for(int k=0;k<8;k++)HW(k,s_mid[k]);
        uint32_t c0=cycles();REG_WRITE(SHA_CONTINUE_REG,1);while(BUSY());uint32_t c=cycles()-c0;if(c<best)best=c;}
    esp_sha_release_hardware();
    s_block_us=best/240.0;
}
typedef struct{meth_t m;double r;}cand_t;
double miner_speed_test(int ms){
    uint8_t h[80];hex2bin(GENESIS,h,80);
    sha_state mid;sha256_init(&mid);sha256_block(&mid,h);
    // 1) does the circuit give the same answers as software? (64 guesses, including the real genesis nonce)
    bool same=true;uint32_t base=0x7c2bac1d-32;
    hw_take(h);
    s_stuck=false;
    for(int i=0;i<64&&same;i++){uint32_t o[8];uint8_t s[32];hw_one(base+i,o);sw_hash_nonce(&mid,h+64,base+i,s);same=!memcmp(o,s,32)&&!s_stuck;}
    esp_sha_release_hardware();s_stuck=false;
    // 2) which quick ways pass, and does the software second guesser give the right answers?
    bool ok[P_N]={true,same};
    bool swok=check_sw(h,&mid);
    if(same){ok[P_FAST]=check_pipe(P_FAST,h,&mid);
        if(ok[P_FAST]&&swok)for(int p=P_OVA;p<P_N;p++)ok[p]=check_pipe(p,h,&mid);}
    for(int i=0;i<P_N;i++)LOGW("check %s: %s",PNAME[i],ok[i]?"same as software":"different, not used");
    LOGW("check software guesser: %s",swok?"same as software":"different, not used");
    s_safe=(meth_t){ok[P_FAST]?P_FAST:same?P_FULL:P_SW,0,0};
    if(ok[P_FAST])measure_block(h);
    // 3) how fast? Round one: every way that passed, plain. Round two: the software guesser in the waits, on the two
    //    fastest ways, first in steps of 2 rounds and then one round at a time around the best, so the chip's work
    //    ends about when the circuit's does. Round three: the three fastest of all, timed again for longer.
    static const int8_t GAPS[8][2]={{2,2},{4,4},{6,6},{8,8},{10,10},{12,12},{14,14},{-1,-1}};
    static const int8_t FINE[8][2]={{-2,0},{2,0},{0,-2},{0,2},{-1,-1},{1,1},{-1,1},{1,-1}};
    int nc=0;cand_t c[2+P_N+32];
    int r1=0;for(int p=P_FAST;p<P_N;p++)if(ok[p])r1++;
    int slots=(r1?r1:1)+(swok&&ok[P_FAST]?16+8:0);int per=ms*7/10/slots;if(per<100)per=100;
    if(!r1){c[nc].m=s_safe;c[nc].r=time_meth(s_safe,h,&mid,per);nc++;}
    for(int p=P_FAST;p<P_N;p++)if(ok[p]){c[nc].m=(meth_t){p,0,0};c[nc].r=time_meth(c[nc].m,h,&mid,per);LOGW("%s: %.0f H/s",PNAME[p],c[nc].r);nc++;}
    if(swok&&ok[P_FAST]&&nc>0){
        int a=0,b=-1;for(int i=1;i<nc;i++)if(c[i].r>c[a].r)a=i;for(int i=0;i<nc;i++)if(i!=a&&(b<0||c[i].r>c[b].r))b=i;
        int two[2]={a,b};int n0=nc;
        for(int q=0;q<2;q++){if(two[q]<0||two[q]>=n0)continue;uint8_t p=c[two[q]].m.pipe;
            for(int g=0;g<8;g++){c[nc].m=(meth_t){p,GAPS[g][0],GAPS[g][1]};c[nc].r=time_meth(c[nc].m,h,&mid,per);
                LOGW("%s with %d/%d rounds in the waits: %.0f H/s",PNAME[p],GAPS[g][0],GAPS[g][1],c[nc].r);nc++;}}
        // one round at a time around the best one with set amounts
        int bi=-1;for(int i=n0;i<nc;i++)if(c[i].m.k1>0&&(bi<0||c[i].r>c[bi].r))bi=i;
        if(bi>=0){meth_t m0=c[bi].m;
            for(int g=0;g<8;g++){int k1=m0.k1+FINE[g][0],k2=m0.k2+FINE[g][1];if(k1<1||k2<1)continue;
                c[nc].m=(meth_t){m0.pipe,k1,k2};c[nc].r=time_meth(c[nc].m,h,&mid,per);
                LOGW("%s with %d/%d rounds in the waits: %.0f H/s",PNAME[m0.pipe],k1,k2,c[nc].r);nc++;}}
    }
    // round three
    int top3[3]={-1,-1,-1};
    for(int t=0;t<3;t++)for(int i=0;i<nc;i++){if(i==top3[0]||i==top3[1])continue;if(c[i].r<=0)continue;if(top3[t]<0||c[i].r>c[top3[t]].r)top3[t]=i;}
    meth_t best=s_safe;double br=0;int longer=ms*3/10/3;if(longer<150)longer=150;
    for(int t=0;t<3;t++){if(top3[t]<0)continue;double r=time_meth(c[top3[t]].m,h,&mid,longer);r=(r*2+c[top3[t]].r)/3;   // the longer timing counts twice
        LOGW("again: %s %d/%d: %.0f H/s",PNAME[c[top3[t]].m.pipe],c[top3[t]].m.k1,c[top3[t]].m.k2,r);
        if(r>br){br=r;best=c[top3[t]].m;}}
    if(br<=0){best=s_safe;br=time_meth(best,h,&mid,200);}
    s_m=best;s_bad=0;s_test_rate=br;
    LOGW("using %s: %.0f H/s",miner_method(),br);
    g_rate=br;return br;
}

// ---------------- the mining loop
static void check(const work_t *w,uint32_t nonce,const uint8_t hash[32]){
    double d=hash_diff(hash);
    if(d>g_best)g_best=d;
    if(d>g_life_best){g_life_best=d;ev_best=true;}
    if(d>=w->share_diff){
        uint32_t ntime=w->hdr[68]|w->hdr[69]<<8|w->hdr[70]<<16|(uint32_t)w->hdr[71]<<24;
        net_submit(w->job_id,w->en2hex,ntime,nonce);g_shares++;   // found and sent. It only counts once the pool says yes (app.c)
    }
    if(w->net_diff>0&&d>=w->net_diff)ev_block=true;
}
// the circuit gave an answer software doesn't agree with: it's never used, and after 3 the miner steps back to a plainer way
static void hw_wrong(void){
    if(++s_bad<3){return;}s_bad=0;
    if(s_m.pipe!=s_safe.pipe||s_m.k1||s_m.k2)s_m=s_safe;
    else if(s_m.pipe==P_FAST){s_m.pipe=P_FULL;s_safe=s_m;}
    else if(s_m.pipe==P_FULL){s_m.pipe=P_SW;s_safe=s_m;}
    LOGW("wrong answers from the circuit: now using %s",miner_method());
}
// a guess from the circuit that could matter: work it out again in software, and only count it if the two agree
static void hw_candidate(const work_t *w,const sha_state *mid,uint32_t nonce,const uint32_t got[8]){
    uint8_t s[32];sw_hash_nonce(mid,w->hdr+64,nonce,s);
    if(memcmp(s,got,32)){hw_wrong();return;}
    check(w,nonce,s);
}
// only work out the full difficulty for guesses that could matter: top 32 bits small enough
static uint32_t top_limit(double share,double best){
    double d=share<best||best<=0?share:best;if(best<=0)return 0xffffffff;
    double lim=65535.0/(d*65536.0);   // (0xFFFF * 2^208 / d) / 2^224
    lim=lim*1.0001+1;return lim>=4294967295.0?0xffffffff:(uint32_t)lim;
}
static void miner_task(void *arg){
    esp_task_wdt_add(NULL);
    work_t w;memset(&w,0,sizeof w);bool have=false;uint32_t nonce=0;sha_state mid;
    int64_t win_t=esp_timer_get_time();uint64_t win_n=0;int64_t last_yield=win_t;
    for(;;){
        esp_task_wdt_reset();
        if(!g_mine_on||g_duty<=0.01f){vTaskDelay(pdMS_TO_TICKS(50));win_t=esp_timer_get_time();win_n=0;g_rate=0;continue;}   // stopped or cooling: shows 0
        meth_t m=s_m;
        int batch=m.pipe>=P_FAST?16384:m.pipe==P_FULL?4096:512;   // about 1/8 s of guessing between checks
        // new work when the pool sends it, or before the circuit (counting up) gets near the software guesser (counting down)
        if(!have||w.gen!=net_work_gen()||(uint64_t)nonce+4u*(uint64_t)batch>=s_sj.nonce){
            if(!net_get_work(&w)){have=false;vTaskDelay(pdMS_TO_TICKS(100));continue;}
            have=true;nonce=0;sha256_init(&mid);sha256_block(&mid,w.hdr);sw_init(&s_sj,mid.h,w.hdr+64,0xffffffff);
        }
        int64_t t0=esp_timer_get_time();
        uint32_t lim=top_limit(w.share_diff,g_best);
        uint32_t extra=0;
        if(m.pipe>=P_FAST){
            s_sj.lim=lim;uint32_t d0=s_sj.done;uint32_t keep[8];uint8_t s[32];
            hw_take(w.hdr);
            for(int i=0;i<batch&&!s_stuck;){i+=scan(m,nonce+i,batch-i,lim,keep,NULL);if(i>=batch||s_stuck)break;
                esp_sha_release_hardware();hw_candidate(&w,&mid,nonce+i,keep);hw_take(w.hdr);i++;}
            // spot check: two more guesses the same way, compared with software (they're guessed again next time round)
            uint32_t tp[2]={0,0};int got=s_stuck?0:scan(m,nonce+batch,2,0,NULL,tp);
            esp_sha_release_hardware();
            for(int i=0;i<got&&i<2;i++)if(tp[i]!=sw_top(&mid,w.hdr,nonce+batch+i,s)){hw_wrong();break;}
            if(s_stuck){s_stuck=false;s_bad=2;hw_wrong();}   // the circuit stayed busy: step back at once
            // what the software guesser found is worked out in full (it's software already) and counted
            for(int i=0;i<s_sj.nfound;i++){sw_hash_nonce(&mid,w.hdr+64,s_sj.found[i],s);check(&w,s_sj.found[i],s);}
            s_sj.nfound=0;
            if(s_sj.done!=d0&&s_sj.last_top!=sw_top(&mid,w.hdr,s_sj.last_nonce,s)){s_m.k1=s_m.k2=0;LOGW("software guesser disagrees: off");}   // never expected
            extra=s_sj.done-d0;
        }else if(m.pipe==P_FULL){
            uint32_t o[8];hw_take(w.hdr);
            for(int i=0;i<batch&&!s_stuck;i++){hw_one(nonce+i,o);if(s_stuck)break;if(o[7]<=lim){uint32_t keep[8];memcpy(keep,o,32);
                esp_sha_release_hardware();hw_candidate(&w,&mid,nonce+i,keep);hw_take(w.hdr);}}
            esp_sha_release_hardware();
            if(s_stuck){s_stuck=false;s_bad=2;hw_wrong();}   // the circuit stayed busy: software from now on
        }else{
            uint8_t s[32];
            for(int i=0;i<batch;i++){sw_hash_nonce(&mid,w.hdr+64,nonce+i,s);uint32_t top=s[28]|s[29]<<8|s[30]<<16|(uint32_t)s[31]<<24;if(top<=lim)check(&w,nonce+i,s);}
        }
        nonce+=batch;g_guesses+=batch+extra;win_n+=batch+extra;
        int64_t now=esp_timer_get_time(),took=now-t0;
        // heat guard: rest in proportion, so the chip does less work the warmer it is
        float d=g_duty;int rest_ms=d<0.99f?(int)(took*(1.0f-d)/d/1000):0;
        // 1.0.3: at full speed it pauses for a tick every half second instead of after every batch. Wi-Fi, the screen
        // and the pool have a higher priority and run whenever they need to anyway; the pause lets the idle task run,
        // which the watchdog checks every 5 seconds.
        if(rest_ms>0){vTaskDelay(pdMS_TO_TICKS(rest_ms));last_yield=esp_timer_get_time();}
        else if(now-last_yield>=500000){vTaskDelay(1);last_yield=esp_timer_get_time();}
        else taskYIELD();   // the app's main loop has the same priority: it gets its turn if it's waiting
        now=esp_timer_get_time();
        if(now-win_t>=1000000){double r=win_n*1e6/(double)(now-win_t);g_rate=g_rate<=0?r:g_rate*0.6+r*0.4;win_t=now;win_n=0;}
    }
}
void miner_start(void){xTaskCreate(miner_task,"miner",6144,NULL,1,NULL);}

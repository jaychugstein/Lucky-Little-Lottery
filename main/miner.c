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
// Nothing here changes a clock, a voltage or any safety setting. It only changes the order of the same steps.
#include "miner.h"
#include "mine.h"
#include <string.h>
#ifndef MINER_HOST
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_task_wdt.h"
#include "esp_log.h"
#include "sha/sha_core.h"
#include "hal/sha_ll.h"
#define LOGW(...) ESP_LOGW("miner",__VA_ARGS__)
#else
#include "miner_host.h"   // a pretend SHA circuit, for testing on a computer
#endif

volatile bool g_mine_on;volatile float g_duty=1;volatile double g_rate,g_best,g_life_best;volatile uint32_t g_shares;volatile uint64_t g_guesses;
volatile bool ev_best,ev_share,ev_block;

// ---------------- the ways of hashing
enum{P_SW=0,P_FULL=1,P_FAST=2,P_OVA=3,P_OVAB=4};
static const char *PNAME[5]={"software","full","fast","overlap","overlap+"};
typedef struct{uint8_t pipe;int8_t k1,k2;}meth_t;   // k1, k2: software rounds done in the two waits (0 none, -1 until the circuit is done)
static meth_t s_m={P_SW,0,0};   // the one in use
static meth_t s_safe={P_SW,0,0};// the plainest one that passed, used if the one in use ever gives a wrong answer
static int s_bad;               // wrong answers seen from the circuit
bool miner_uses_hw(void){return s_m.pipe!=P_SW;}
const char *miner_method(void){static char b[24];if(s_m.k1||s_m.k2)snprintf(b,sizeof b,"%s %d/%d",PNAME[s_m.pipe],s_m.k1,s_m.k2);else snprintf(b,sizeof b,"%s",PNAME[s_m.pipe]);return b;}

#define MW(i,v) REG_WRITE(SHA_M_MEM+(i)*4,(v))
#define HW(i,v) REG_WRITE(SHA_H_MEM+(i)*4,(v))
#define HR(i)   REG_READ(SHA_H_MEM+(i)*4)
#define BUSY()  REG_READ(SHA_BUSY_REG)

// ---------------- the second guesser: plain software SHA-256, a few rounds at a time, run while the circuit is busy.
// It takes nonces from the top down while the circuit goes from the bottom up, so the two never meet.
static const DRAM_ATTR uint32_t KK[64]={
 0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
 0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
 0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
 0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static const DRAM_ATTR uint32_t IV[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
typedef struct{
    uint32_t mid[8],s3[8];          // midstate, and the state after the 3 rounds that are the same for every nonce
    uint32_t w0,w1,w2;              // the first three message words of the second block
    uint32_t nonce;                 // the guess being worked on (counts down)
    uint32_t st[8],w[16];int r,ph;
    uint32_t lim,done;              // tops at or under lim are kept for checking; done counts finished guesses
    uint32_t found[8];int nfound;   // nonces that could matter
    uint32_t last_nonce,last_top;   // the latest finished guess, for spot checks
    uint32_t *rec;int nrec,maxrec;  // speed test only: every top word, in order
}swj_t;
static swj_t s_sj;
#define ROR(x,n) (((x)>>(n))|((x)<<(32-(n))))
static inline uint32_t be32p(const uint8_t *p){return (uint32_t)p[0]<<24|(uint32_t)p[1]<<16|(uint32_t)p[2]<<8|p[3];}
static void sw_next(swj_t *j){   // start the next guess: the second block of the header, 3 rounds already done
    uint32_t *w=j->w;w[0]=j->w0;w[1]=j->w1;w[2]=j->w2;w[3]=__builtin_bswap32(j->nonce);w[4]=0x80000000;
    for(int i=5;i<15;i++){w[i]=0;}w[15]=640;memcpy(j->st,j->s3,32);j->r=3;j->ph=0;
}
static void sw_init(swj_t *j,const uint32_t mid[8],const uint8_t tail[12],uint32_t top_nonce){
    memcpy(j->mid,mid,32);j->w0=be32p(tail);j->w1=be32p(tail+4);j->w2=be32p(tail+8);j->nonce=top_nonce;
    uint32_t a=mid[0],b=mid[1],c=mid[2],d=mid[3],e=mid[4],f=mid[5],g=mid[6],h=mid[7];const uint32_t W[3]={j->w0,j->w1,j->w2};
    for(int r=0;r<3;r++){uint32_t t1=h+(ROR(e,6)^ROR(e,11)^ROR(e,25))+(g^(e&(f^g)))+KK[r]+W[r];uint32_t t2=(ROR(a,2)^ROR(a,13)^ROR(a,22))+((a&b)|(c&(a|b)));
        h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}
    j->s3[0]=a;j->s3[1]=b;j->s3[2]=c;j->s3[3]=d;j->s3[4]=e;j->s3[5]=f;j->s3[6]=g;j->s3[7]=h;
    j->nfound=0;j->done=0;j->last_nonce=0;j->last_top=0;sw_next(j);
}
// k rounds. Kept small so it fits inside one wait of the circuit.
static void IRAM_ATTR __attribute__((noinline)) sw_step(swj_t *j,int k){
    uint32_t a=j->st[0],b=j->st[1],c=j->st[2],d=j->st[3],e=j->st[4],f=j->st[5],g=j->st[6],h=j->st[7];
    uint32_t *w=j->w;int r=j->r;
    while(k-->0){
        uint32_t W;
        if(r<16)W=w[r];
        else{uint32_t x=w[(r-15)&15],y=w[(r-2)&15];W=w[r&15]+=(ROR(y,17)^ROR(y,19)^(y>>10))+w[(r-7)&15]+(ROR(x,7)^ROR(x,18)^(x>>3));}
        uint32_t t1=h+(ROR(e,6)^ROR(e,11)^ROR(e,25))+(g^(e&(f^g)))+KK[r]+W;
        uint32_t t2=(ROR(a,2)^ROR(a,13)^ROR(a,22))+((a&b)|(c&(a|b)));
        h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;r++;
        if(j->ph==0){
            if(r==64){   // first hash done: hash the result again
                w[0]=j->mid[0]+a;w[1]=j->mid[1]+b;w[2]=j->mid[2]+c;w[3]=j->mid[3]+d;
                w[4]=j->mid[4]+e;w[5]=j->mid[5]+f;w[6]=j->mid[6]+g;w[7]=j->mid[7]+h;
                w[8]=0x80000000;for(int i=9;i<15;i++)w[i]=0;w[15]=256;
                a=IV[0];b=IV[1];c=IV[2];d=IV[3];e=IV[4];f=IV[5];g=IV[6];h=IV[7];r=0;j->ph=1;
            }
        }else if(r==61){   // the top word is ready after 61 rounds: the last three only move it along
            uint32_t top=__builtin_bswap32(IV[7]+e);
            if(j->rec&&j->nrec<j->maxrec)j->rec[j->nrec++]=top;
            if(top<=j->lim&&j->nfound<8)j->found[j->nfound++]=j->nonce;
            j->last_nonce=j->nonce;j->last_top=top;j->done++;j->nonce--;
            sw_next(j);a=j->st[0];b=j->st[1];c=j->st[2];d=j->st[3];e=j->st[4];f=j->st[5];g=j->st[6];h=j->st[7];r=j->r;
        }
    }
    j->st[0]=a;j->st[1]=b;j->st[2]=c;j->st[3]=d;j->st[4]=e;j->st[5]=f;j->st[6]=g;j->st[7]=h;j->r=r;
}

// ---------------- hardware: the plain way, two hardware blocks per guess
static uint32_t s_mid[8];       // midstate, in the circuit's byte order (plain memory order)
static uint32_t s_b2[16];       // second header block: 12 tail bytes, nonce, padding for 640 bits
static uint32_t s_b3[16]={0,0,0,0,0,0,0,0,0x00000080,0,0,0,0,0,0,0x00010000}; // 32-byte hash + padding for 256 bits

static void hw_mid(const uint8_t hdr[80]){
    sha_ll_set_mode(SHA2_256);
    sha_ll_fill_text_block(hdr,16);sha_ll_start_block(SHA2_256);while(sha_ll_busy());
    sha_ll_read_digest(SHA2_256,s_mid,8);
    memcpy(s_b2,hdr+64,12);s_b2[4]=0x00000080;for(int i=5;i<15;i++)s_b2[i]=0;s_b2[15]=0x80020000;
}
static inline void IRAM_ATTR hw_one(uint32_t nonce,uint32_t out[8]){
    s_b2[3]=nonce;
    sha_ll_write_digest(SHA2_256,s_mid,8);
    sha_ll_fill_text_block(s_b2,16);sha_ll_continue_block(SHA2_256);while(sha_ll_busy());
    sha_ll_read_digest(SHA2_256,s_b3,8);
    sha_ll_fill_text_block(s_b3,16);sha_ll_start_block(SHA2_256);while(sha_ll_busy());
    sha_ll_read_digest(SHA2_256,out,8);
}
static void hw_take(const uint8_t hdr[80]){esp_sha_acquire_hardware();hw_mid(hdr);}   // also puts the circuit in SHA-256 mode

// ---------------- hardware: the quick ways. The circuit keeps its message words between blocks, so only the words
// that change are written, and only the top word of the result is read unless it could matter.
// A wait never runs forever: if the circuit ever stayed busy, the run is marked as stuck, its answers aren't trusted,
// and the miner steps back to a plainer way, instead of hanging until the watchdog restarts the POOM.
static volatile bool s_stuck;
#define WAIT_MAX 200000
static inline __attribute__((always_inline)) void wait_gap(int k){
    int n=0;
    if(k>0){sw_step(&s_sj,k);while(BUSY())if(++n>WAIT_MAX){s_stuck=true;break;}}
    else if(k<0){while(BUSY()){sw_step(&s_sj,2);if(++n>WAIT_MAX){s_stuck=true;break;}}}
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
        wait_gap(k1);
        MW(0,HR(0));MW(1,HR(1));MW(2,HR(2));MW(3,HR(3));MW(4,HR(4));MW(5,HR(5));MW(6,HR(6));MW(7,HR(7));
        if(!ovB){MW(8,0x00000080);MW(15,0x00010000);}
        REG_WRITE(SHA_START_REG,1);
        if(ovA&&i+1<n){MW(0,t0);MW(1,t1);MW(2,t2);MW(3,nonce+i+1);MW(4,0x00000080);MW(5,0);MW(6,0);MW(7,0);MW(8,0);MW(15,0x80020000);}   // the next guess, written while this one runs
        wait_gap(k2);
        uint32_t top=HR(7);
        if(tops)tops[i]=top;
        if(top<=lim){if(out)for(int k=0;k<8;k++)out[k]=HR(k);return i;}
        HW(0,s_mid[0]);HW(1,s_mid[1]);HW(2,s_mid[2]);HW(3,s_mid[3]);HW(4,s_mid[4]);HW(5,s_mid[5]);HW(6,s_mid[6]);HW(7,s_mid[7]);
        if(!ovA){MW(0,t0);MW(1,t1);MW(2,t2);MW(3,nonce+i+1);MW(4,0x00000080);MW(5,0);MW(6,0);MW(7,0);MW(8,0);MW(15,0x80020000);}
    }
    return n;
}
// the hot loops, kept in the chip's fast internal memory
static int __attribute__((noinline)) IRAM_ATTR scan_fast(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return scan_core(nonce,n,lim,out,tops,0,0,k1,k2);}
static int __attribute__((noinline)) IRAM_ATTR scan_ova (uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return scan_core(nonce,n,lim,out,tops,1,0,k1,k2);}
static int __attribute__((noinline)) IRAM_ATTR scan_ovab(uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops,int k1,int k2){return scan_core(nonce,n,lim,out,tops,1,1,k1,k2);}
static int scan(meth_t m,uint32_t nonce,int n,uint32_t lim,uint32_t out[8],uint32_t *tops){
    switch(m.pipe){case P_OVA:return scan_ova(nonce,n,lim,out,tops,m.k1,m.k2);case P_OVAB:return scan_ovab(nonce,n,lim,out,tops,m.k1,m.k2);
        default:return scan_fast(nonce,n,lim,out,tops,m.k1,m.k2);}
}

// ---------------- speed test
static const char *GENESIS="0100000000000000000000000000000000000000000000000000000000000000000000003ba3edfd7a7b12b27ac72c3e67768f617fc81bc3888a51323a9fb8aa4b1e5e4a29ab5f49ffff001d1dac2b7c";
static uint32_t sw_top(const sha_state *mid,const uint8_t hdr[80],uint32_t nonce,uint8_t s[32]){
    sw_hash_nonce(mid,hdr+64,nonce,s);return s[28]|s[29]<<8|s[30]<<16|(uint32_t)s[31]<<24;}
// does a quick way give the same answers as software? Every top word of 4 runs of 64 guesses (one has the real genesis
// nonce, one has software rounds in the waits), plus whole results at the start and in the middle of a run.
static bool check_pipe(int pipe,const uint8_t h[80],const sha_state *mid){
    uint32_t tops[64],o[8];uint8_t s[32];
    for(int rep=0;rep<4;rep++){
        meth_t m={pipe,rep==3?3:0,rep==3?-1:0};uint32_t base=0x7c2bac1d-32+rep*977;
        sw_init(&s_sj,mid->h,h+64,0xffffffff);
        hw_take(h);for(int i=0;i<64;){i+=scan(m,base+i,64-i,0,NULL,tops+i);if(i<64)i++;}esp_sha_release_hardware();   // lim 0: only a top word of 0 stops it (the genesis nonce's does)
        if(s_stuck){s_stuck=false;return false;}
        for(int i=0;i<64;i++)if(tops[i]!=sw_top(mid,h,base+i,s))return false;
        int j=1;while(j<63&&tops[j]>=tops[0])j++;   // the first guess that beats the first one: the run stops there
        if(j<63){hw_take(h);int at=scan(m,base,64,tops[j],o,NULL);esp_sha_release_hardware();sw_top(mid,h,base+j,s);
            if(at!=j||memcmp(o,s,32))return false;}
        hw_take(h);int at=scan(m,base+64,8,0xffffffff,o,NULL);esp_sha_release_hardware();sw_top(mid,h,base+64,s);
        if(at!=0||memcmp(o,s,32)||s_stuck){s_stuck=false;return false;}
    }
    return true;
}
static bool check_sw(const uint8_t h[80],const sha_state *mid){
    uint32_t tops[64];uint8_t s[32];sw_init(&s_sj,mid->h,h+64,0x7c2bac1d+20);s_sj.rec=tops;s_sj.nrec=0;s_sj.maxrec=64;s_sj.lim=0;
    for(int g=0;g<10000&&s_sj.nrec<64;g++)sw_step(&s_sj,7);
    s_sj.rec=NULL;if(s_sj.nrec<64)return false;
    for(int i=0;i<64;i++)if(tops[i]!=sw_top(mid,h,0x7c2bac1d+20-i,s))return false;
    return true;
}
static double time_meth(meth_t m,const uint8_t h[80],const sha_state *mid,int ms){
    int64_t t0=esp_timer_get_time(),end=t0+ms*1000LL;uint64_t n=0;uint32_t o[8];uint8_t s[32];uint32_t nonce=0;
    sw_init(&s_sj,mid->h,h+64,0xffffffff);s_sj.lim=0;
    while(esp_timer_get_time()<end){
        if(m.pipe==P_SW){for(int i=0;i<256;i++)sw_hash_nonce(mid,h+64,nonce+i,s);n+=256;nonce+=256;}
        else if(m.pipe==P_FULL){hw_take(h);for(int i=0;i<2048;i++)hw_one(nonce+i,o);esp_sha_release_hardware();n+=2048;nonce+=2048;}
        else{uint32_t d0=s_sj.done;hw_take(h);int r=scan(m,nonce,2048,0,o,NULL);esp_sha_release_hardware();r=r<2048?r+1:r;n+=r+(s_sj.done-d0);nonce+=r;}
        s_sj.nfound=0;esp_task_wdt_reset();vTaskDelay(1);
        if(s_stuck){s_stuck=false;return 0;}   // the circuit stayed busy: never pick this one
    }
    return n*1e6/(double)(esp_timer_get_time()-t0);
}
double miner_speed_test(int ms){
    uint8_t h[80];hex2bin(GENESIS,h,80);
    sha_state mid;sha256_init(&mid);sha256_block(&mid,h);
    // 1) does the circuit give the same answers as software? (64 guesses, including the real genesis nonce)
    bool same=true;uint32_t base=0x7c2bac1d-32;
    hw_take(h);
    for(int i=0;i<64&&same;i++){uint32_t o[8];uint8_t s[32];hw_one(base+i,o);sw_hash_nonce(&mid,h+64,base+i,s);same=!memcmp(o,s,32);}
    esp_sha_release_hardware();
    // 2) which quick ways pass, and does the software second guesser give the right answers?
    bool ok[5]={true,same,false,false,false};
    bool swok=check_sw(h,&mid);
    if(same){ok[P_FAST]=check_pipe(P_FAST,h,&mid);if(ok[P_FAST]&&swok){ok[P_OVA]=check_pipe(P_OVA,h,&mid);ok[P_OVAB]=check_pipe(P_OVAB,h,&mid);}}
    for(int i=0;i<5;i++)LOGW("check %s: %s",PNAME[i],ok[i]?"same as software":"different, not used");
    LOGW("check software guesser: %s",swok?"same as software":"different, not used");
    s_safe=(meth_t){ok[P_FAST]?P_FAST:same?P_FULL:P_SW,0,0};
    // 3) how fast? Time each way that passed, then try software rounds in the waits on the fastest. Keep the fastest of all.
    static const int8_t GAPS[5][2]={{2,1},{4,2},{6,4},{9,6},{-1,-1}};
    int slots=1+(ok[P_OVA]?1:0)+(ok[P_OVAB]?1:0)+(swok&&ok[P_FAST]?5:0);int per=ms/slots;if(per<120)per=120;
    meth_t best=s_safe;double br=time_meth(best,h,&mid,per);LOGW("%s: %.0f H/s",PNAME[best.pipe],br);
    for(int p=P_OVA;p<=P_OVAB;p++)if(ok[p]){meth_t m={p,0,0};double r=time_meth(m,h,&mid,per);LOGW("%s: %.0f H/s",PNAME[p],r);if(r>br){br=r;best=m;}}
    if(swok&&ok[P_FAST]){meth_t on=best;
        for(int g=0;g<5;g++){meth_t m={on.pipe,GAPS[g][0],GAPS[g][1]};double r=time_meth(m,h,&mid,per);
            LOGW("%s with %d/%d rounds in the waits: %.0f H/s",PNAME[m.pipe],m.k1,m.k2,r);if(r>br){br=r;best=m;}}}
    s_m=best;s_bad=0;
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
        net_submit(w->job_id,w->en2hex,ntime,nonce);g_shares++;ev_share=true;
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
    int64_t win_t=esp_timer_get_time();uint64_t win_n=0;
    for(;;){
        esp_task_wdt_reset();
        if(!g_mine_on||g_duty<=0.01f){vTaskDelay(pdMS_TO_TICKS(50));win_t=esp_timer_get_time();win_n=0;g_rate=0;continue;}   // stopped or cooling: shows 0
        meth_t m=s_m;
        int batch=m.pipe>=P_FAST?16384:m.pipe==P_FULL?4096:512;   // about 1/8 s of guessing between pauses for Wi-Fi, the screen and the watchdog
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
            for(int i=0;i<batch;){i+=scan(m,nonce+i,batch-i,lim,keep,NULL);if(i>=batch)break;
                esp_sha_release_hardware();hw_candidate(&w,&mid,nonce+i,keep);hw_take(w.hdr);i++;}
            // spot check: two more guesses the same way, compared with software (they're guessed again next time round)
            uint32_t tp[2]={0,0};int got=scan(m,nonce+batch,2,0,NULL,tp);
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
            for(int i=0;i<batch;i++){hw_one(nonce+i,o);if(o[7]<=lim){uint32_t keep[8];memcpy(keep,o,32);
                esp_sha_release_hardware();hw_candidate(&w,&mid,nonce+i,keep);hw_take(w.hdr);}}
            esp_sha_release_hardware();
        }else{
            uint8_t s[32];
            for(int i=0;i<batch;i++){sw_hash_nonce(&mid,w.hdr+64,nonce+i,s);uint32_t top=s[28]|s[29]<<8|s[30]<<16|(uint32_t)s[31]<<24;if(top<=lim)check(&w,nonce+i,s);}
        }
        nonce+=batch;g_guesses+=batch+extra;win_n+=batch+extra;
        int64_t now=esp_timer_get_time(),took=now-t0;
        // heat guard: rest in proportion, so the chip does less work the warmer it is
        float d=g_duty;int rest_ms=d<0.99f?(int)(took*(1.0f-d)/d/1000):0;
        vTaskDelay(rest_ms>0?pdMS_TO_TICKS(rest_ms):1);   // always yield a tick: Wi-Fi, screen and the watchdog keep running
        now=esp_timer_get_time();
        if(now-win_t>=1000000){double r=win_n*1e6/(double)(now-win_t);g_rate=g_rate<=0?r:g_rate*0.6+r*0.4;win_t=now;win_n=0;}
    }
}
void miner_start(void){xTaskCreate(miner_task,"miner",6144,NULL,1,NULL);}

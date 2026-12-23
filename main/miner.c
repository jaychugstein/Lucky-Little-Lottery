// Lucky Little Lottery: the hashing task.
// Uses the ESP32-C5's built-in SHA-256 circuit with a saved midstate (it can resume from one),
// and checks it against plain software before trusting it. Software is the fallback.
#include "miner.h"
#include "mine.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_task_wdt.h"
#include "sha/sha_core.h"
#include "hal/sha_ll.h"

volatile bool g_mine_on;volatile float g_duty=1;volatile double g_rate,g_best,g_life_best;volatile uint32_t g_shares;volatile uint64_t g_guesses;
volatile bool ev_best,ev_share,ev_block;
static bool s_hw;
bool miner_uses_hw(void){return s_hw;}
static bool s_fast;

// ---------------- hardware path: two hardware blocks per guess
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

// ---------------- faster hardware path. The circuit keeps its message words between blocks, so only the words that
// change are written, and only the top word of the result is read unless it could be a share. The speed test checks
// this against software before it's used; if the circuit doesn't keep the words, the full path above is used instead.
#define MW(i,v) REG_WRITE(SHA_M_MEM+(i)*4,(v))
#define HW(i,v) REG_WRITE(SHA_H_MEM+(i)*4,(v))
#define HR(i)   REG_READ(SHA_H_MEM+(i)*4)
static void hw_fast_prep(void){sha_ll_fill_text_block(s_b2,16);}   // words 9 to 14 are zero in both blocks: set them once
static inline uint32_t IRAM_ATTR hw_fast(uint32_t nonce){
    HW(0,s_mid[0]);HW(1,s_mid[1]);HW(2,s_mid[2]);HW(3,s_mid[3]);HW(4,s_mid[4]);HW(5,s_mid[5]);HW(6,s_mid[6]);HW(7,s_mid[7]);
    MW(0,s_b2[0]);MW(1,s_b2[1]);MW(2,s_b2[2]);MW(3,nonce);MW(4,0x00000080);MW(5,0);MW(6,0);MW(7,0);MW(8,0);MW(15,0x80020000);
    REG_WRITE(SHA_CONTINUE_REG,1);while(REG_READ(SHA_BUSY_REG));
    MW(0,HR(0));MW(1,HR(1));MW(2,HR(2));MW(3,HR(3));MW(4,HR(4));MW(5,HR(5));MW(6,HR(6));MW(7,HR(7));MW(8,0x00000080);MW(15,0x00010000);
    REG_WRITE(SHA_START_REG,1);while(REG_READ(SHA_BUSY_REG));
    return HR(7);
}
static inline void hw_fast_full(uint32_t out[8]){for(int i=0;i<8;i++)out[i]=HR(i);}
// the hot loop, kept in the chip's fast internal memory so nothing else can slow it: n guesses from nonce,
// stopping at the first one that could be a share (or a new best). Returns how many it got through.
static int __attribute__((noinline)) IRAM_ATTR scan_fast(uint32_t nonce,int n,uint32_t lim){for(int i=0;i<n;i++)if(hw_fast(nonce+i)<=lim)return i;return n;}

// ---------------- speed test
static const char *GENESIS="0100000000000000000000000000000000000000000000000000000000000000000000003ba3edfd7a7b12b27ac72c3e67768f617fc81bc3888a51323a9fb8aa4b1e5e4a29ab5f49ffff001d1dac2b7c";
double miner_speed_test(int ms){
    uint8_t h[80];hex2bin(GENESIS,h,80);
    sha_state mid;sha256_init(&mid);sha256_block(&mid,h);
    // 1) does the circuit give the same answers as software? (64 guesses, including the real genesis nonce)
    bool same=true;uint32_t base=0x7c2bac1d-32;
    esp_sha_acquire_hardware();hw_mid(h);
    for(int i=0;i<64&&same;i++){uint32_t o[8];uint8_t s[32];hw_one(base+i,o);sw_hash_nonce(&mid,h+64,base+i,s);same=!memcmp(o,s,32);}
    // 1b) and the faster path?
    bool quick=same;
    for(int i=0;i<64&&quick;i++){uint32_t o[8];uint8_t s[32];hw_fast_prep();
        for(int k=0;k<3&&quick;k++){uint32_t top=hw_fast(base+i*3+k);hw_fast_full(o);sw_hash_nonce(&mid,h+64,base+i*3+k,s);quick=!memcmp(o,s,32)&&top==o[7];}}
    esp_sha_release_hardware();
    s_hw=same;s_fast=quick;
    // 2) how fast?
    int64_t t0=esp_timer_get_time(),end=t0+ms*1000LL;uint64_t n=0;uint32_t o[8];uint8_t s[32];
    while(esp_timer_get_time()<end){
        if(s_fast){esp_sha_acquire_hardware();hw_mid(h);hw_fast_prep();for(int i=0;i<2048;i++)hw_fast((uint32_t)n+i);esp_sha_release_hardware();n+=2048;}
        else if(s_hw){esp_sha_acquire_hardware();hw_mid(h);for(int i=0;i<2048;i++)hw_one((uint32_t)n+i,o);esp_sha_release_hardware();n+=2048;}
        else{for(int i=0;i<256;i++)sw_hash_nonce(&mid,h+64,(uint32_t)n+i,s);n+=256;}
        esp_task_wdt_reset();vTaskDelay(1);
    }
    double r=n*1e6/(double)(esp_timer_get_time()-t0);g_rate=r;return r;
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
        if(!have||w.gen!=net_work_gen()||nonce>0xfffff000u){
            if(!net_get_work(&w)){have=false;vTaskDelay(pdMS_TO_TICKS(100));continue;}
            have=true;nonce=0;sha256_init(&mid);sha256_block(&mid,w.hdr);
        }
        int64_t t0=esp_timer_get_time();
        uint32_t lim=top_limit(w.share_diff,g_best);
        int batch=s_fast?16384:s_hw?4096:512;   // about 1/8 s of guessing between pauses for Wi-Fi, the screen and the watchdog
        if(s_fast){
            esp_sha_acquire_hardware();hw_mid(w.hdr);hw_fast_prep();
            for(int i=0;i<batch;){i+=scan_fast(nonce+i,batch-i,lim);if(i>=batch)break;
                uint32_t keep[8];hw_fast_full(keep);esp_sha_release_hardware();check(&w,nonce+i,(uint8_t*)keep);
                esp_sha_acquire_hardware();hw_mid(w.hdr);hw_fast_prep();i++;}
            esp_sha_release_hardware();
        }else if(s_hw){
            uint32_t o[8];esp_sha_acquire_hardware();hw_mid(w.hdr);
            for(int i=0;i<batch;i++){hw_one(nonce+i,o);if(o[7]<=lim){uint32_t keep[8];memcpy(keep,o,32);
                esp_sha_release_hardware();check(&w,nonce+i,(uint8_t*)keep);esp_sha_acquire_hardware();hw_mid(w.hdr);}}
            esp_sha_release_hardware();
        }else{
            uint8_t s[32];
            for(int i=0;i<batch;i++){sw_hash_nonce(&mid,w.hdr+64,nonce+i,s);uint32_t top=s[28]|s[29]<<8|s[30]<<16|(uint32_t)s[31]<<24;if(top<=lim)check(&w,nonce+i,s);}
        }
        nonce+=batch;g_guesses+=batch;win_n+=batch;
        int64_t now=esp_timer_get_time(),took=now-t0;
        // heat guard: rest in proportion, so the chip does less work the warmer it is
        float d=g_duty;int rest_ms=d<0.99f?(int)(took*(1.0f-d)/d/1000):0;
        vTaskDelay(rest_ms>0?pdMS_TO_TICKS(rest_ms):1);   // always yield a tick: Wi-Fi, screen and the watchdog keep running
        now=esp_timer_get_time();
        if(now-win_t>=1000000){double r=win_n*1e6/(double)(now-win_t);g_rate=g_rate<=0?r:g_rate*0.6+r*0.4;win_t=now;win_n=0;}
    }
}
void miner_start(void){xTaskCreate(miner_task,"miner",6144,NULL,1,NULL);}

// stand-in hardware for running the POOM app's screens on a computer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <setjmp.h>
#include "../../main/hw.h"
#include "../../main/net.h"
#include "../../main/miner.h"
#include "../../main/gfx.h"
volatile bool g_mine_on;volatile float g_duty=1;volatile double g_rate,g_best,g_life_best;volatile uint32_t g_shares;volatile uint64_t g_guesses;volatile bool ev_best,ev_share,ev_block;
const char *POOL_NAME[NPOOLS]={"NMMiner Solo","NMMiner AU","NerdMiner.io","FindMyBlock"};
const char *POOL_HOST[NPOOLS]={"solobtc.nmminer.com:3333","au.solobtc.nmminer.com:3333","pool.nerdminer.io:3333","eu.findmyblock.xyz:3335"};
const double POOL_FLOOR[NPOOLS]={0.001,0.01,1,0};
static int64_t now_us;static uint8_t held;static int pstate=POOL_OFF;static float tmp=47;static bool saved_wifi;
int64_t esp_timer_get_time(void){return now_us;}
static jmp_buf out;static int frames_left;
void esp_restart(void){printf("  (restart: back to the POOM menu)\n");longjmp(out,2);}
void vTaskDelay(uint32_t t){now_us+=t*1000;}
void vTaskDelayUntil(uint32_t*w,uint32_t t){now_us+=16667;if(--frames_left<=0)longjmp(out,1);}
// nvs in memory
static char store[4096];static size_t store_n;static int have_store;
int nvs_open(const char*ns,int m,int*h){return 0;}
int nvs_get_blob(int h,const char*k,void*o,size_t*n){if(!have_store)return 1;memcpy(o,store,store_n);*n=store_n;return 0;}
int nvs_set_blob(int h,const char*k,const void*v,size_t n){memcpy(store,v,n);store_n=n;have_store=1;return 0;}
int nvs_erase_key(int h,const char*k){have_store=0;return 0;}
// hardware
void hw_init(void){}void oled_flush(const uint8_t f[1024]){}void oled_contrast(uint8_t c){}int sim_screen=1;void oled_power(bool on){sim_screen=on;}uint8_t buttons(void){return held;}
uint8_t sim_led[9][3];int sim_hz;void leds_show(const uint8_t r[9][3]){memcpy(sim_led,r,27);}void tone(int hz,int ms){sim_hz=hz;}void tone_hold(int ms){}bool oled_fast(void){return true;}void buzzer_tick(void){}float chip_temp(void){return tmp;}bool heat_alarm(void){return false;}
// network
void net_init(void){}
const char*sim_nets[3]={"Home WiFi","Home WiFi 5G","Guest"};int wifi_scan(ap_t*o,int m){const char**n=sim_nets;int r[3]={-52,-63,-71};for(int i=0;i<3;i++){strcpy(o[i].ssid,n[i]);o[i].rssi=r[i];o[i].open=i==2;}return 3;}
bool wifi_join(const char*s,const char*p,int t){return true;}bool wifi_up(void){return pstate!=POOL_OFF;}int sim_rssi=-58;int wifi_rssi(void){return sim_rssi;}
bool shared_wifi_get(char s[33],char p[65]){if(!saved_wifi)return false;strcpy(s,"Home WiFi");strcpy(p,"secret123");return true;}
void shared_wifi_set(const char*s,const char*p){saved_wifi=true;}
void pool_start(int i,const char*c,const char*a){pstate=POOL_LIVE;}void pool_stop(void){pstate=POOL_OFF;}int pool_state(void){return pstate;}
const char*sim_pool="NMMiner Solo";double sim_sdiff=0.001,sim_ndiff=134.68e12;const char*pool_name_now(void){return sim_pool;}double pool_share_diff(void){return sim_sdiff;}double pool_net_diff(void){return sim_ndiff;}uint32_t sim_acc,sim_rej;bool sim_backup;uint32_t pool_accepted(void){return sim_acc;}uint32_t pool_rejected(void){return sim_rej;}bool pool_on_backup(void){return sim_backup;}
double miner_speed_test(int ms){g_rate=150000;return 150000;}const char*sim_meth="tight2 3/2";double sim_tr=151234,sim_bu=1.62;double miner_test_rate(void){return sim_tr;}double miner_block_us(void){return sim_bu;}const char*miner_method(void){return sim_meth;}bool miner_uses_hw(void){return true;}void miner_start(void){}
uint32_t net_work_gen(void){return 0;}bool net_get_work(work_t*w){return false;}void net_submit(const char*a,const char*b,uint32_t c,uint32_t d){}
// a pretend SD card for the backup (1.0.3): sim_card 0 means no card in the POOM
int sim_card=1;static unsigned char sd_file[4096];static int sd_n=-1;
bool sd_backup_write(const void*d,size_t n){if(!sim_card)return false;memcpy(sd_file,d,n);sd_n=(int)n;return true;}
int sd_backup_read(void*d,size_t m){if(!sim_card||sd_n<0||(size_t)sd_n>m)return -1;memcpy(d,sd_file,sd_n);return sd_n;}
void sd_backup_erase(void){if(sim_card)sd_n=-1;}
void app_main(void);
static void png(const char *name){ if(name[0]=='.'){char p2[128];snprintf(p2,sizeof p2,"shots/%s.pgm",name);FILE*f=fopen(p2,"wb");fprintf(f,"P5 128 64 255\n");for(int y=0;y<64;y++)for(int x=0;x<128;x++)fputc(fb[(y>>3)*128+x]>>(y&7)&1?255:0,f);fclose(f);return;} // 128x64 PGM, white on black like the screen
    char p[128];snprintf(p,sizeof p,"shots/%s.pgm",name);FILE*f=fopen(p,"wb");fprintf(f,"P5 128 64 255\n");
    for(int y=0;y<64;y++)for(int x=0;x<128;x++)fputc(fb[(y>>3)*128+x]>>(y&7)&1?255:0,f);fclose(f);}

void app_setup(void);void app_frame(void);
static void step(int n){for(int i=0;i<n;i++){now_us+=16667;app_frame();}}
static void tap(uint8_t m){held=m;step(2);held=0;step(3);}
static void shot(const char*n){step(4);png(n);printf("  shot %s\n",n);}
// move the keyboard highlight from index cur to index t (grid with cols columns, n keys) the same way a person would
static int kcur;
static int kn=32;
static void kgo(int t,int cols){int y0=kcur/cols,x0=kcur%cols,y1=t/cols,x1=t%cols;
    bool rowhas=y0*cols+x1<kn;   // can this row reach the target column? then go sideways first
    if(rowhas){for(;x0<x1;x0++)tap(K_R);for(;x0>x1;x0--)tap(K_L);}
    for(;y0<y1;y0++)tap(K_D);for(;y0>y1;y0--)tap(K_U);
    if(!rowhas){for(;x0<x1;x0++)tap(K_R);for(;x0>x1;x0--)tap(K_L);}
    kcur=t;tap(K_A);}
static const char CH32[]="023456789acdefghjklmnpqrstuvwxyz";
static jmp_buf rj;

static void type32(const char*a){kn=32;for(;*a;a++)kgo(strchr(CH32,*a)-CH32,11);}
static const char CH58[]="123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
static void type58(const char*a){kn=60;for(;*a;a++)kgo(strchr(CH58,*a)-CH58,15);}
int dbg(void);
int main2(void){
    if(setjmp(out)==2){printf("  restarted: back to the POOM menu\n");return 0;}
    saved_wifi=true;pstate=POOL_LIVE;     // the POOM already has Wi-Fi saved
    app_setup();step(350);
    tap(K_A);tap(K_A);step(4);png("../shots2/kind_skipwifi");printf("  saved Wi-Fi: straight to the address step\n");
    tap(K_D);tap(K_A);kcur=0;type32("0xlxvlhemja6c4dqv22uapctqupfhlxm9h8z3k2e72q4k9hcz7vqzk5jj0");step(4);png("../shots2/taproot_ok");
    tap(K_A);step(4);png("../shots2/pool_2of2");                 // looks right -> pool, step 2 of 2
    for(int i=0;i<4;i++)tap(K_D);tap(K_A);kcur=0;                  // Type my own
    const char*CHP="abcdefghijklmnopqrstuvwxyz0123456789.-:";const char*cp="my.pool.io:3333";
    kn=41;for(const char*p=cp;*p;p++)kgo(strchr(CHP,*p)-CHP,11);step(4);png("../shots2/custom");
    kgo(40,11);step(600);png("../shots2/stats_custom");           // done key -> tune-up -> stats
    tap(K_A);for(int i=0;i<5;i++)tap(K_D);tap(K_A);step(4);png("../shots2/kind_from_menu"); // Settings > Address
    tap(K_D);tap(K_A);kcur=0;type58("1A1zP1eP5QGefi2DMPTfTL5SLmv7DivfNa");kn=60;kgo(59,15);step(4);png("../shots2/b58_ok");
    tap(K_A);step(4);png("../shots2/back_to_stats");
    tap(K_A);for(int i=0;i<4;i++)tap(K_D);tap(K_A);step(4);png("../shots2/pool_from_menu");
    return 0;
}

extern int dbg_scr(void);
static void printscr(const char*w){printf("  %-46s screen=%d\n",w,dbg_scr());}
int main3(void){
    if(setjmp(out)==2){printf("  restarted: back to the POOM menu\n");return 0;}
    // 1) a damaged save must not crash, and must not skip setup
    have_store=1;store_n=0;{struct{uint32_t magic;uint8_t kind;char addr[64];uint8_t pool;char custom[48];uint8_t lights,bright,snd,dim;double lb;uint32_t ls;uint64_t g;double nd;double sp;}t;
      memset(&t,0x7f,sizeof t);t.magic=0x4c4f5432;t.kind=9;t.lights=200;t.bright=50;t.pool=99;memcpy(store,&t,sizeof t);store_n=sizeof t;}
    saved_wifi=true;pstate=POOL_LIVE;app_setup();step(350);printscr("damaged save, no crash, setup again (0=welcome)");
    // 2) good setup with a symbols password
    have_store=0;
    tap(K_A);tap(K_A);step(4);  // welcome -> need -> (saved wifi) address kind
    // go back to the Wi-Fi list from the address step to try the password keyboard
    printscr("after continue (5=address type)");
    // 3) settings: change the address, back out, the old one must come back
    tap(K_A);kcur=0;type32("ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq");tap(K_A);tap(K_A);step(560);printscr("set up and mining (11=stats)");
    tap(K_A);for(int i=0;i<5;i++)tap(K_D);tap(K_A);tap(K_D);tap(K_A);   // Settings > Address > bc1p
    kcur=0;type32("qqqq");tap(K_B);tap(K_B);tap(K_B);tap(K_B);tap(K_B);tap(K_B);   // erase what was typed, back out to Settings
    step(4);png("../shots3/menu_after_backout");printscr("backed out to Settings (8=settings)");
    tap(K_B);step(4);png("../shots3/stats_after_backout");
    // 4) Left + A + B on the Start over screen must not erase
    tap(K_A);for(int i=0;i<7;i++)tap(K_D);tap(K_A);printscr("on Start over? (9=erase)");
    held=K_L;step(2);held=K_L|K_A;step(2);held=K_L|K_A|K_B;step(30);held=0;step(4);printscr("pressed Left, then A, then B (not erased)");
    tap(K_B);printscr("back on stats (11)");
    // 5) shares accepted while in Settings still count
    tap(K_A);sim_acc+=3;step(10);tap(K_B);step(4);png("../shots3/shares_after_menu");
    // 6) cold room: 5 C must not count as hot
    tmp=5;step(140);printf("  duty at 5 C: %.2f (1.00 = full speed)\n",g_duty);tmp=47;
    // 7) no Wi-Fi shows as such
    pstate=POOL_OFF;step(8);png("../shots3/no_wifi");pstate=POOL_LIVE;
    // 8) hold Left + A + B: saves at 1.5 s, leaves by itself at 3 s on older POOM firmware
    held=K_L|K_A|K_B;step(200);held=0;printf("  still here after 3 s of Left+A+B: not good\n");return 1;
}
int main3wrap(void){system("mkdir -p shots3");return main3();}

int main4(void){
    system("mkdir -p shots3");if(setjmp(out)==2){printf("  restarted\n");return 0;}
    saved_wifi=false;pstate=POOL_OFF;app_setup();step(350);
    tap(K_A);tap(K_A);tap(K_A);   // welcome, need, pick Home WiFi -> password keyboard
    kcur=0;kn=52;kgo(49,13);step(4);png("../shots3/pw_upper");printscr("tapped Shift once (4=keyboard)");
    kcur=49;kn=52;kgo(49,13);step(4);png("../shots3/pw_symbols");printscr("tapped Shift twice");
    return 0;
}

int main5(void){   // the title, every frame: screen, note and lights, for checking against the preview
    FILE*f=fopen("/tmp/csim.bin","wb");app_setup();
    for(int t=1;t<=345;t++){now_us+=16667;app_frame();uint8_t px[8192];for(int y=0;y<64;y++)for(int x=0;x<128;x++)px[y*128+x]=fb[(y>>3)*128+x]>>(y&7)&1;
        fwrite(&t,4,1,f);fwrite(px,1,8192,f);fwrite(&sim_hz,4,1,f);fwrite(sim_led,1,27,f);}
    fclose(f);return 0;
}

int main6(void){
    if(setjmp(out)==2){printf("  restarted\n");return 0;}
    // already set up: build a good save, then open the app
    {struct{uint32_t magic;uint8_t kind;char addr[64];uint8_t pool;char custom[48];uint8_t lights,bright,snd,dim;double lb;uint32_t ls;uint64_t g;double nd;double sp;}t;
     memset(&t,0,sizeof t);t.magic=0x4c4f5432;t.kind=0;strcpy(t.addr,"ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq");t.bright=1;t.snd=1;t.dim=1;memcpy(store,&t,sizeof t);store_n=sizeof t;have_store=1;}
    saved_wifi=true;pstate=POOL_LIVE;app_setup();
    step(100);printscr("1.7 s after opening: title playing (0)");
    step(260);printscr("6 s: rolled on by itself into the tune-up (11)");
    step(600);printscr("then stats (11)");png("../shots4/reopen_stats");
    return 0;
}
int main(int argc,char**argv){
    if(argc>1&&argv[1][0]=='6')return main6();
    if(argc>1&&argv[1][0]=='5')return main5();
    if(argc>1&&argv[1][0]=='4')return main4();
    if(argc>1&&argv[1][0]=='3')return main3wrap();
    if(argc>1)return main2();
    system("mkdir -p shots");
    if(setjmp(out)==2){printf("  restarted\n");return 0;}
    app_setup();step(350);
    shot("title");
    tap(K_A);shot("need");
    tap(K_A);shot("wifi");
    tap(K_A);shot("pw");
    kcur=0;for(int i=0;i<8;i++)kgo(0,13);          // type eight letters
    kgo(51,13);shot("kind");                          // done key: joins and moves on
    tap(K_A);kcur=0;
    const char*a="ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq";
    for(int i=0;i<20;i++)kgo(strchr(CH32,a[i])-CH32,11);shot("addr");
    for(int i=20;i<38;i++)kgo(strchr(CH32,a[i])-CH32,11);shot("review");
    tap(K_A);shot("pool");
    tap(K_A);step(150);shot("tune");step(600);shot("stats");
    tap(K_R);shot("odds");tap(K_R);shot("poolpage");tap(K_R);shot("speedpage");tap(K_R);
    tap(K_A);shot("menu");
    for(int i=0;i<7;i++)tap(K_D);tap(K_A);shot("erase");tap(K_B);tap(K_B);
    tap(K_B);shot("stop");
    // hot room: the heat guard should ease off, then stop at 75
    tap(K_B);tmp=69;step(140);shot("warm");printf("  duty at 69 C: %.2f\n",g_duty);tmp=76;step(140);shot("cooling");printf("  duty at 76 C: %.2f\n",g_duty);
    tmp=56;step(140);printf("  duty at 56 C (still cooling until 55): %.2f\n",g_duty);tmp=54;step(140);printf("  duty at 54 C: %.2f\n",g_duty);tmp=47;
    // new best and a share
    g_life_best=1e-3;ev_best=true;step(4);shot("newbest");
    tap(K_B);tap(K_A);
    printf("  script ended without restart\n");return 1;
}

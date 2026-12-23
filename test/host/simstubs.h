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

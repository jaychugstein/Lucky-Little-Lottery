#include "simstubs.h"
#include "../../main/app.c"
static void png(const char*n){FILE*f=fopen(n,"wb");fprintf(f,"P5 128 64 255\n");for(int y=0;y<64;y++)for(int x=0;x<128;x++)fputc(fb[(y>>3)*128+x]>>(y&7)&1?255:0,f);fclose(f);}
int main(void){if(setjmp(out))return 1;app_setup();strcpy(SV.addr,"0xlxvlhemja6c4dqv22uapctqupfhlxm9h8z3k2e72q4k9hcz7vqzk5jj0");SV.kind=2;pstate=POOL_LIVE;scr=S_MINE;tune=0;
 now_us=100000000000LL;
 // biggest
 g_rate=999e3;SV.life_shares=4200000000u;g_life_best=1.3e14;up0=now_us-(int64_t)(3650*86400.*1e6);temp=80;sim_rssi=-100;
 page=0;draw();png("x_stats_big.pgm");
 sim_ndiff=1e16;g_rate=500;SV.ndiff=1e16;page=1;draw();png("x_odds_big.pgm");
 sim_pool="a.very.long.custom.pool.example.com:3333";sim_sdiff=0.0001234;last_share_us=now_us-(int64_t)(500*86400.*1e6);page=2;draw();png("x_pool_big.pgm");
 // everyday
 g_rate=130e3;SV.life_shares=33;g_life_best=0.078;up0=now_us-(int64_t)(5*3600e6+42*60e6);temp=26;sim_rssi=-58;sim_ndiff=134.68e12;SV.ndiff=134.68e12;sim_pool="FindMyBlock";sim_sdiff=0.001;last_share_us=now_us-12000000;
 page=0;draw();png("x_stats.pgm");page=1;draw();png("x_odds.pgm");page=2;draw();png("x_pool.pgm");
 const char*ln[3]={"Free Public WiFi At Tim Hortons!","Home WiFi","Guest"};memcpy(sim_nets,ln,sizeof ln);scan();sel=0;draw();png("x_wifi.pgm");
 strcpy(wifi,"Free Public WiFi At Tim Hortons!");scr=S_MENU;sel=6;draw();png("x_menu.pgm");sel=0;draw();png("x_menu0.pgm");
 return 0;}

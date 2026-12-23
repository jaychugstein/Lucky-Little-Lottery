// 1.0.3: the mining screens are only drawn when something on them changes. This checks that what's on the screen at
// every moment 1.0.2 would have drawn (15 times a second) is exactly what 1.0.2 would have shown, on every page,
// with numbers changing, shares, new bests, Wi-Fi coming and going and the heat guard. It also counts the draws.
//   gcc -O1 -w -I. -I../../main -o viewtest viewtest.c ../../main/gfx.c ../../main/mine.c -lm && ./viewtest
#include "simstubs.h"
#include "../../main/app.c"
int main(void){
    if(setjmp(out))return 1;
    app_setup();strcpy(SV.addr,"ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq");SV.kind=0;pstate=POOL_LIVE;scr=S_MINE;tune=0;won=0;page=0;up0=1;now_us=5000000;
    int bad=0,draws=0,checks=0;uint8_t want[1024];unsigned seed=3;
    for(int f=0;f<60*600;f++){   // ten minutes of frames
        now_us+=16667;
        if(f%60==0){g_rate=140000+(seed=seed*1103515245+12345)%15000;}             // the rate updates once a second
        if(f%1800==900)sim_acc++;                                                    // a share accepted now and then
        if(f%2600==1300)sim_rej++;                                                   // and one turned down
        if(f%8000==5000)sim_backup=!sim_backup;                                      // a backup pool takes over, then hands back
        if(f%5000==2500){g_life_best*=1.5;g_life_best+=1;ev_best=true;}             // a new best
        if(f%3000==1500)sim_rssi=-50-(seed%40);                                      // Wi-Fi signal moves
        if(f%9000==4000)pstate=POOL_CONNECTING;if(f%9000==4300)pstate=POOL_LIVE;     // the pool drops and comes back
        if(f%7000==6000)page=(page+1)%4;                                             // pages change by a press
        if(f%7000==6000)redraw=true;
        static uint8_t before[1024];memcpy(before,s_front,1024);
        app_frame();
        if(memcmp(before,s_front,1024))draws++;
        if(tick%4==0&&rest!=2){checks++;memcpy(want,fb,1024);draw();if(memcmp(fb,s_front,1024))bad++;}   // what 1.0.2 would show now
    }
    printf("%s: %d of %d moments differ from 1.0.2; the screen was drawn %d times in 10 minutes (1.0.2: about %d)\n",bad?"FAIL":"ok",bad,checks,draws,checks);
    return bad!=0;
}

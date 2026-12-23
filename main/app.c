// Lucky Little Lottery: a solo Bitcoin lottery miner for the POOM (game slot app)
// Screens, wording and timings follow the preview at claude.ai (app.js), button for button.
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_private/esp_clk.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "hw.h"
#include "gfx.h"
#include "net.h"
#include "mine.h"
#include "miner.h"

#define FPS 60
static const double DIFF_FALLBACK=134.68e12;   // used only until the pool sends its first job
static const double RATE_GUESS=150000;         // used only before the speed test has run

// ---------------------------------------------------------------- saved setup (asked once)
typedef struct {
    uint32_t magic;uint8_t kind;char addr[64];uint8_t pool;char custom[48];
    uint8_t lights,bright,snd,dim;double life_best;uint32_t life_shares;uint64_t guesses;double ndiff;double speed;
} save_t;
#define MAGIC 0x4c4f5432
static save_t SV={.magic=MAGIC,.lights=0,.bright=1,.snd=1,.dim=1};
static void full_addr(char *out);
// a saved setup is only used if it checks out: settings in range and an address that passes its own check
static bool fix_setup(save_t *t){
    t->addr[63]=0;t->custom[47]=0;if(t->kind>2)t->kind=0;if(t->lights>2)t->lights=0;if(t->bright>2)t->bright=1;t->snd=!!t->snd;t->dim=!!t->dim;
    if(t->pool>NPOOLS)t->pool=0;if(t->pool==NPOOLS&&!t->custom[0])t->pool=0;if(!(t->life_best>=0&&t->life_best<1e30))t->life_best=0;if(!(t->ndiff>=0&&t->ndiff<1e30))t->ndiff=0;if(!(t->speed>=0&&t->speed<1e9))t->speed=0;
    char a[80];snprintf(a,sizeof a,"%s%s",t->kind==0?"bc1q":t->kind==2?"bc1p":"",t->addr);
    return t->addr[0]&&(t->kind==1?addr_ok_base58(a):addr_ok_bech32(a));}
// 1.0.3: the setup and records live in the POOM's own memory, with a copy on the SD card (jaychugstein/saves).
// If the POOM's memory has none (after a fresh install, say), the copy on the card brings them back.
// If both are there, the POOM's memory wins, but the records never go backwards: the higher of each is kept.
static bool load(void){
    save_t n,b;bool hn=false,hb=false;nvs_handle_t h;
    if(nvs_open("playlotto",NVS_READONLY,&h)==ESP_OK){size_t sz=sizeof n;hn=nvs_get_blob(h,"setup",&n,&sz)==ESP_OK&&sz==sizeof n&&n.magic==MAGIC;nvs_close(h);}
    if(hn)hn=fix_setup(&n);
    hb=sd_backup_read(&b,sizeof b)==(int)sizeof b&&b.magic==MAGIC&&fix_setup(&b);
    if(!hn&&!hb){memset(&SV,0,sizeof SV);SV.magic=MAGIC;SV.bright=1;SV.snd=1;SV.dim=1;return false;}   // nothing good: setup from the start
    if(hn){SV=n;if(hb){if(b.life_best>SV.life_best)SV.life_best=b.life_best;if(b.life_shares>SV.life_shares)SV.life_shares=b.life_shares;if(b.guesses>SV.guesses)SV.guesses=b.guesses;}}
    else SV=b;
    return true;}   // only a good address skips setup
static bool ed_addr,ed_pool;static uint8_t bk_kind;static char bk_addr[64],bk_custom[48];   // the working address/pool while a new one is typed
static void save(void){nvs_handle_t h;SV.life_best=g_life_best;SV.guesses=g_guesses;save_t w=SV;
    if(ed_addr){w.kind=bk_kind;strcpy(w.addr,bk_addr);}if(ed_pool)strcpy(w.custom,bk_custom);   // never store a half-typed one
    if(nvs_open("playlotto",NVS_READWRITE,&h)==ESP_OK){nvs_set_blob(h,"setup",&w,sizeof w);nvs_commit(h);nvs_close(h);}
    if(w.addr[0])sd_backup_write(&w,sizeof w);}   // and the copy on the SD card (nothing happens if there's no card)
static void erase_setup(void){nvs_handle_t h;if(nvs_open("playlotto",NVS_READWRITE,&h)==ESP_OK){nvs_erase_key(h,"setup");nvs_commit(h);nvs_close(h);}
    sd_backup_erase();}   // Start over erases the SD card copy too, so it can't come back

// ---------------------------------------------------------------- state
enum {S_TITLE,S_NEED,S_NOWIFI,S_WIFI,S_KEYS,S_KIND,S_REVIEW,S_POOL,S_MENU,S_ERASE,S_STOP,S_MINE};
static int scr=S_TITLE,sel,tick,page;static bool from_menu,skipW;static int idle,rest;   // rest: 0 screen on, 1 dimmed, 2 off
static int bestT=-999,shareT=-999;static int64_t up0;static int64_t last_share_us=-1;
static int tune;static volatile bool speed_done;static int hot;static float temp=45;static int won;
static char wifi[33];static ap_t nets[16];static int nnets;
int dbg_scr(void){return scr;}
static void go(int s,int i){bestT-=tick;shareT-=tick;scr=s;sel=i;tick=0;}
static const char *pre(void){return SV.kind==0?"bc1q":SV.kind==2?"bc1p":"";}
static int alen(void){return SV.kind==2?58:SV.kind==1?35:38;}
static const int KMAP[3]={0,2,1};static int ki(void){for(int i=0;i<3;i++)if(KMAP[i]==SV.kind)return i;return 0;}
static void full_addr(char *out){snprintf(out,80,"%s%s",SV.kind==0?"bc1q":SV.kind==2?"bc1p":"",SV.addr);}
static double rate_now(void){return g_rate>0?g_rate:SV.speed>0?SV.speed:RATE_GUESS;}
static double ndiff(void){double d=pool_net_diff();return d>0?d:SV.ndiff>0?SV.ndiff:DIFF_FALLBACK;}

// ---------------------------------------------------------------- sound (original two-note bell, only for a new best)
static int bell_t=-1;
static void click(void){if(SV.snd)tone(1800,15);}
static void bell(void){if(SV.snd){tone(1175,180);bell_t=7;}}

// ---------------------------------------------------------------- text helpers
// numbers in three digits or fewer: 950, 1.2K, 34M, 999Q, then 5E23 for anything bigger
static void short_num(double n,char *o){static const double V[5]={1e3,1e6,1e9,1e12,1e15};static const char U[5]={'K','M','B','T','Q'};
    if(n<999.5){snprintf(o,16,"%.0f",n<0?0:n);return;}
    for(int i=0;i<5;i++){double q=n/V[i];if(q>=999.5)continue;
        if(q<9.95){snprintf(o,16,"%.1f",q);int l=strlen(o);if(l>2&&!strcmp(o+l-2,".0"))o[l-2]=0;}else snprintf(o,16,"%.0f",q);int l=strlen(o);o[l]=U[i];o[l+1]=0;return;}
    int e=(int)floor(log10(n));double m=n/pow(10,e);if(m>=9.5){m=1;e++;}snprintf(o,16,"%.0fE%d",m,e);}
static void years(double y,char *o){char t[16];short_num(y,t);snprintf(o,24,"%s years",t);}
static void clockstr(char *o){int s=up0?(int)((esp_timer_get_time()-up0)/1000000):0,h=s/3600;
    if(s<60)snprintf(o,12,"%ds",s);else if(s<3600)snprintf(o,12,"%dm",s/60);else if(h<100)snprintf(o,12,"%d:%02d",h,(s/60)%60);
    else if(h/24<1000)snprintf(o,12,"%dd",h/24);else snprintf(o,12,"%dy",h/24/365>999?999:h/24/365);}   // never wider than 99:59
static void ago(char *o){if(last_share_us<0){strcpy(o,"none yet");return;}int s=(esp_timer_get_time()-last_share_us)/1000000;
    if(s<60)snprintf(o,16,"%ds ago",s);else if(s<3600)snprintf(o,16,"%dm ago",s/60);else if(s<86400)snprintf(o,16,"%dh ago",s/3600);
    else if(s/86400<1000)snprintf(o,16,"%dd ago",s/86400);else strcpy(o,"years ago");}
static void every(double sd,char *o){double s=sd*4294967296.0/rate_now();
    if(s<90)snprintf(o,20,"%.0fs",s);else if(s<5400)snprintf(o,20,"%.0f min",s/60);else snprintf(o,20,"%.0f hr",s/3600);}
static void diffstr(double d,char *o){if(d<=0)strcpy(o,"--");else if(d<1)snprintf(o,16,"%g",d);else{char t[16];short_num(d,t);strcpy(o,t);}}
static int bars(int v){return v>=-60?4:v>=-67?3:v>=-75?2:1;}

// cut text to fit a width, ending in "...". J font if big, else Tiny5
static const char *fit(const char *s,int maxw,bool big){static char b[4][72];static int r;char *o=b[r++&3];
    if((big?Jw(s,1):Sw(s))<=maxw)return s;int n=strlen(s);if(n>64)n=64;
    while(n>0){memcpy(o,s,n);strcpy(o+n,"...");if((big?Jw(o,1):Sw(o))<=maxw)return o;n--;}return "...";}

// ---------------------------------------------------------------- lists
static int list_n,list_room;static const char *list_items[20];static const char *list_vals[20];   // list_room: space kept free on the right (signal bars)
static void list(int y0,int n,bool vals){
    int len=list_n,o=sel-(n>>1);if(o>len-n)o=len-n;if(o<0)o=0;
    for(int i=0;i<n&&o+i<len;i++){int y=y0+i*13;bool on=o+i==sel;if(on)sel1(2,y-1,len>n?119:124,13);
        int right=(len>n?117:121)-(list_room?list_room:0),vw=0;const char *v=vals&&list_vals[o+i]&&*list_vals[o+i]?list_vals[o+i]:NULL;
        if(v){int nw=Jw(list_items[o+i],1);v=fit(v,right-(7+nw+6),false);vw=Sw(v);Sr(v,right,y+3,on?0:1);}
        J(fit(list_items[o+i],right-7-(v?vw+6:0),true),7,y,on?0:1,1);}
    if(len>n){int h=n*13,t=(int)lround((double)h*n/len);if(t<4)t=4;box(124,y0-1+(int)lround((double)(h-t)*o/(len-n)),2,t,1);}
}
static const char *MENU_N[8]={"Lights","Brightness","Sound","Screen","Pool","Address","Wi-Fi","Start over"};
// 1.0.3: a line under the list says what the picked setting does
static const char *MENU_H[8]={"Party only: for shares and bests","How bright the lights are","Beeps for shares and new bests","Sleeps: dims at 1 min, off at 10","Where your guesses are sent","Where a prize would be paid","Pick another network","Erase it all and set up again"};
static char menu_v[8][24];
static void build_menu(void){
    static const char *L[3]={"On","Party only","Off"},*B[3]={"Low","Medium","High"};
    strcpy(menu_v[0],L[SV.lights]);strcpy(menu_v[1],B[SV.bright]);strcpy(menu_v[2],SV.snd?"On":"Off");strcpy(menu_v[3],SV.dim?"Sleeps":"Always on");
    strcpy(menu_v[4],SV.pool<NPOOLS?POOL_NAME[SV.pool]:"Your pool");
    char a[80];full_addr(a);if(SV.addr[0]){a[8]=0;snprintf(menu_v[5],24,"%s...",a);}else strcpy(menu_v[5],"-");
    snprintf(menu_v[6],24,"%s",wifi[0]?wifi:"-");menu_v[7][0]=0;
    list_n=8;for(int i=0;i<8;i++){list_items[i]=MENU_N[i];list_vals[i]=menu_v[i];}
}
static void set_list(void){
    if(scr==S_WIFI){list_n=0;for(int i=0;i<nnets&&i<12;i++)list_items[list_n++]=nets[i].ssid;list_items[list_n++]="Scan again";}
    else if(scr==S_KIND){static const char *K[3]={"Starts with bc1q","Starts with bc1p","Starts with 1 or 3"};list_n=3;for(int i=0;i<3;i++)list_items[i]=K[i];}
    else if(scr==S_POOL){list_n=0;for(int i=0;i<NPOOLS;i++)list_items[list_n++]=POOL_NAME[i];list_items[list_n++]="Type my own";}
    else if(scr==S_MENU)build_menu();
}
static bool is_list(void){return scr==S_WIFI||scr==S_KIND||scr==S_POOL||scr==S_MENU;}

// ---------------------------------------------------------------- keyboard
enum {KB_PW,KB_POOL,KB_ADDR};
static struct {int k,i,at,bad;const char *msg;} kb;
static char pw[64];static int caps;   // 0 lower, 1 upper, 2 symbols
static const char CH32[]="023456789acdefghjklmnpqrstuvwxyz";
static const char CH58[]="123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz\b\n";
static const char LOW[]="abcdefghijklmnopqrstuvwxyz0123456789-_.@!#$%&*+=?";
static const char SYM[]=" ,;:'\"/\\|()[]{}<>^~`0123456789-_.@!#$%&*+=?";
static const char CHP[]="abcdefghijklmnopqrstuvwxyz0123456789.-:\b\n";
static char pwset[64];
static const char *kchars(int *cols,int *ch,int *big){
    if(kb.k==KB_PW){int n=0;for(const char*p=caps==2?SYM:LOW;*p;p++)pwset[n++]=caps==1&&*p>='a'&&*p<='z'?*p-32:*p;pwset[n++]=1;pwset[n++]='\b';pwset[n++]='\n';pwset[n]=0;*cols=13;*ch=8;*big=0;return pwset;}
    if(kb.k==KB_POOL){*cols=11;*ch=10;*big=0;return CHP;}
    if(SV.kind==1){*cols=15;*ch=10;*big=0;return CH58;}
    *cols=11;*ch=13;*big=1;return CH32;
}
static void keys(int k,int at){kb.k=k;kb.i=0;kb.at=at;kb.bad=0;caps=0;go(S_KEYS,0);}
static bool check_addr(void){char a[80];full_addr(a);return SV.kind==1?addr_ok_base58(a):addr_ok_bech32(a);}
static struct {bool ok,fix,typo;int i;} rv;
// A typed address failed its check. Try every one-letter change and every swap of two neighbours:
// if exactly one of those makes it valid, that's almost surely the typo (the address's own checksum says so).
static int typo_at=-1;static bool typo_swap;
static void find_typo(void){int n=strlen(SV.addr),found=0,at=-1;bool sw=false;const char *set=SV.kind==1?CH58:CH32;int ns=SV.kind==1?58:32;
    for(int i=0;i<n&&found<2;i++){char keep=SV.addr[i];for(int c=0;c<ns&&found<2;c++){if(set[c]==keep)continue;SV.addr[i]=set[c];if(check_addr()){found++;at=i;sw=false;}}SV.addr[i]=keep;}
    for(int i=0;i+1<n&&found<2;i++){char x=SV.addr[i],y=SV.addr[i+1];if(x==y)continue;SV.addr[i]=y;SV.addr[i+1]=x;if(check_addr()){found++;at=i;sw=true;}SV.addr[i]=x;SV.addr[i+1]=y;}
    typo_at=found==1?at:-1;typo_swap=found==1&&sw;}
static void review(void){rv.ok=check_addr();rv.fix=!rv.ok;rv.typo=!rv.ok;rv.i=0;if(!rv.ok){find_typo();if(typo_at>=0)rv.i=typo_at;}go(S_REVIEW,0);}
static bool ok_pool(const char *s){const char*c=strrchr(s,':');if(!c||c==s||!c[1]||strlen(c+1)>5)return false;int port=atoi(c+1);if(port<=0||port>65535)return false;
    for(const char*p=c+1;*p;p++)if(*p<'0'||*p>'9')return false;if(!strchr(s,'.')||strchr(s,'.')>c)return false;
    for(const char*p=s;p<c;p++)if(!((*p>='a'&&*p<='z')||(*p>='0'&&*p<='9')||*p=='.'||*p=='-'))return false;if(s[0]=='.'||s[0]=='-'||c[-1]=='.'||c[-1]=='-')return false;return true;}

// ---------------------------------------------------------------- flow
static void show_now(void);
static void exit_to_poom(void){save();tone(0,0);esp_restart();}   // the POOM's bootloader goes back to its own menu after a game slot run
static void start_tune(void){tune=1;speed_done=false;page=0;go(S_MINE,0);}
static void finish(void){save();start_tune();}
static void back_to_mine_reconnect(void){from_menu=false;ed_addr=ed_pool=false;save();char a[80];full_addr(a);pool_start(SV.pool,SV.custom,a);go(S_MINE,0);}
static void message(const char *l1,const char *l2){cls();title("Wi-Fi",NULL);Sm(l1,24,1);if(l2)Sm(l2,33,1);show_now();}
static void scan(void){message("Looking for networks...",NULL);g_mine_on=false;nnets=wifi_scan(nets,16);go(S_WIFI,0);}
static void joined(void){   // network and password work: keep them in the POOM's shared settings
    shared_wifi_set(wifi,pw);memset(pw,0,sizeof pw);
    if(from_menu)back_to_mine_reconnect();else go(S_KIND,ki());
}
static bool try_join(const char *ssid,const char *pass){char l[48];snprintf(l,sizeof l,"Joining %.24s...",ssid);message(l,NULL);return wifi_join(ssid,pass,15000);}

static void type_key(void){int cols,ch,big;const char *chars=kchars(&cols,&ch,&big);char c=chars[kb.i];click();
    if(kb.k==KB_PW){if(c==1){caps=(caps+1)%3;int c2,h2,b2;kb.i=strlen(kchars(&c2,&h2,&b2))-3;return;}   /* stay on the Shift key */
        if(c=='\b'){int l=strlen(pw);if(l)pw[l-1]=0;return;}
        if(c=='\n'){if(strlen(pw)<8){kb.bad=80;kb.msg="At least 8 characters";}else if(try_join(wifi,pw))joined();else{go(S_KEYS,0);kb.bad=150;kb.msg="Couldn't join. Check password";}return;}
        int l=strlen(pw);if(l<63){pw[l]=c;pw[l+1]=0;}return;}
    if(kb.k==KB_POOL){int l=strlen(SV.custom);if(c=='\b'){if(l)SV.custom[l-1]=0;return;}
        if(c=='\n'){if(ok_pool(SV.custom)){SV.pool=NPOOLS;if(from_menu)back_to_mine_reconnect();else finish();}else{kb.bad=80;kb.msg="Needs name:port";}return;}
        if(l<40){SV.custom[l]=c;SV.custom[l+1]=0;}return;}
    int l=strlen(SV.addr);
    if(kb.at>=0&&(c=='\b'||c=='\n')){review();return;}
    if(c=='\n'){if(l>25&&l<36)review();else{kb.bad=80;kb.msg="Too short so far";}return;}
    if(c=='\b'){if(l)SV.addr[l-1]=0;return;}
    if(kb.at>=0){SV.addr[kb.at]=c;review();return;}
    if(l<alen()){SV.addr[l]=c;SV.addr[l+1]=0;}if(SV.kind!=1&&(int)strlen(SV.addr)==alen())review();
}
static void choose(void){click();int i=sel;
    if(scr==S_WIFI){if(i>=nnets){scan();return;}strcpy(wifi,nets[i].ssid);
        if(nets[i].open){pw[0]=0;if(try_join(wifi,""))joined();else{scan();}}else{pw[0]=0;keys(KB_PW,-1);}}
    else if(scr==S_KIND){int nk=KMAP[i];if(SV.kind!=nk||(int)strlen(SV.addr)>(nk==2?58:nk==1?35:38))SV.addr[0]=0;SV.kind=nk;keys(KB_ADDR,-1);}
    else if(scr==S_POOL){if(i==NPOOLS)keys(KB_POOL,-1);else{SV.pool=i;if(ed_pool)strcpy(SV.custom,bk_custom);if(from_menu)back_to_mine_reconnect();else finish();}}
    else if(scr==S_MENU){
        switch(i){case 0:SV.lights=(SV.lights+1)%3;break;case 1:SV.bright=(SV.bright+1)%3;break;case 2:SV.snd^=1;break;case 3:SV.dim^=1;break;
            case 4:from_menu=true;ed_pool=true;strcpy(bk_custom,SV.custom);go(S_POOL,SV.pool);break;case 5:from_menu=true;ed_addr=true;bk_kind=SV.kind;strcpy(bk_addr,SV.addr);go(S_KIND,ki());break;case 6:from_menu=true;scan();break;case 7:go(S_ERASE,0);break;}
        save();
    }
}

// ---------------------------------------------------------------- title: a scratch ticket
// The letters drop in one at a time, a silver panel slides open and is scratched off to show PRESS A TO PLAY.
// Line for line the same as the preview's drawTitle(). Lights left to right across the POOM: 0,1,2,5,3,4 by the d-pad, 6,7,8 by A and B.
#define TITLE_END 345
enum{T_F=18,T_PX=16,T_PY=42,T_PW=96,T_PH=12,T_SC0=184};
#define T_SPD 1.05
static int T_WIN;
static bool titleNext;   // already set up: roll on into the tune-up after the title
static int R(double v){return (int)floor(v+0.5);}   // rounds like the preview
typedef struct{char ch;int x,y,k,b0,b1,t0;}TLet;
static TLet TL[20];static int TLn;
static const int LR9[9]={0,1,2,5,3,4,6,7,8};
static int led_x(int x){int i=x*9/128;return LR9[i<0?0:i>8?8:i];}
static void tl_word(const char *w,int x,int y,int k,int b0,int b1,int t0,int gap){int n0=TLn;
    for(;*w;w++){char c[2]={*w,0};if(*w!=' '){TL[TLn]=(TLet){*w,x,y,k,b0,b1,t0+(TLn-n0)*gap};TLn++;}x+=Jw(c,k)+k;}}
static void title_layout(void){if(TLn)return;
    tl_word("LUCKY LITTLE",R((128-Jw("LUCKY LITTLE",1))/2.0),8,1,7,19,4,6);
    tl_word("LOTTERY",R((128-Jw("LOTTERY",2))/2.0),19,2,19,40,78,10);
    T_WIN=T_SC0+(int)ceil((T_PW+4)/T_SPD)+4;}
static int scratch_x(int t){if(t<T_SC0)return -1;int v=R((t-T_SC0)*T_SPD);return v>T_PW+4?T_PW+4:v;}
static void notch(int cx,int cy,int r,bool fill,int c){for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){int d=x*x+y*y;if(fill?d<=r*r+r:(d<=r*r+r&&d>=r*r-r))dot(cx+x,cy+y,c);}}
static void draw_title(int t){title_layout();
    card(2,2,124,60,0,1);
    for(int s=0;s<2;s++){int cx=s?125:2;notch(cx,31,4,true,0);notch(cx,31,4,false,1);box(s?126:0,26,2,11,0);}   // the ticket's notched sides
    for(int n=0;n<TLn;n++){TLet *l=&TL[n];int d=t-l->t0;if(d<0)continue;int off=0;static const int SET[6]={1,1,1,0,0,0};
        if(d<T_F){double p=1-(double)d/T_F;off=-R(16*p*p*p);}else if(d<T_F+6)off=SET[d-T_F];   // eases in, dips a pixel, settles
        char c[2]={l->ch,0};clip_on(0,l->b0,128,l->b1-l->b0);J(c,l->x,l->y+off,1,l->k);clip_off();}
    if(t>=88){static const int TW[2][3]={{13,12,0},{114,12,24}};for(int q=0;q<2;q++){int x=TW[q][0],y=TW[q][1],p=(t+TW[q][2])%48;   // twinkles
        if(p<14){int r=p<7?(p>>1):((14-p)>>1);line(x-r,y,x+r,y,1);line(x,y-r,x,y+r,1);}else dot(x,y,1);}}
    if(t>=168){double q=(t-168)/16.0;if(q>1)q=1;int open=R(T_PW*(1-(1-q)*(1-q)));if(open>T_PW)open=T_PW;int ox=T_PX+((T_PW-open)>>1),sx=scratch_x(t);
        for(int y=0;y<T_PH;y++)for(int x=0;x<T_PW;x++){if(T_PX+x<ox||T_PX+x>=ox+open)continue;if(x<sx+((y*5)%7)-3)continue;if((x+y)&1)dot(T_PX+x,T_PY+y,1);}
        if(open>0)card(ox-1,T_PY-1,open+2,T_PH+2,0,1);
        if(t>=T_WIN&&t<T_WIN+24&&((t-T_WIN)>>2)%2==0){box(T_PX,T_PY,T_PW,T_PH,1);clip_on(T_PX,T_PY,T_PW,T_PH);Sm(titleNext?"GOOD LUCK!":"PRESS A TO PLAY",T_PY+4,0);clip_off();}   // flashes like a winner
        else{clip_on(T_PX,T_PY,sx>0?sx:0,T_PH);Sm(titleNext?"GOOD LUCK!":"PRESS A TO PLAY",T_PY+4,1);clip_off();}
        if(t>=T_SC0&&sx<T_PW){int ex=T_PX+sx;for(int k=0;k<3;k++){int a=(t*7+k*13)%9;dot(ex+(k-1)*3,T_PY+T_PH+1+(a%3),1);}}}   // shavings falling off
}
// one note at a time on the buzzer; 0 = quiet
static int title_snd(int t){title_layout();
    for(int n=0;n<TLn;n++){int d=t-TL[n].t0-T_F;if(d<0||d>5)continue;
        if(TL[n].k==1)return d<1?2093:0;                                  // top row: a light tick per letter
        static const int BUMP[6]={988,784,659,587,523,0};return BUMP[d];}  // LOTTERY: a bump per letter
    int sx=scratch_x(t);
    if(t>=T_SC0&&sx<T_PW){double p=(t-T_SC0)/(T_PW/T_SPD);if(p>1)p=1;double e=p*p*(3-2*p);return R(330+520*e);}   // one slide whistle across the scratch
    int w=t-T_WIN;if(w>=0&&w<22)return 2093;                           // PRESS A: one ring
    return 0;}
static int snd_now;
static void title_sound(int t){int f=SV.snd&&scr==S_TITLE&&t<=TITLE_END?title_snd(t):0;
    if(f!=snd_now){if(f)tone(f,60);else tone(0,0);snd_now=f;}else if(f)tone_hold(60);}

// ---------------------------------------------------------------- input
static bool combo_held;   // Left or B already down when A went down: probably the Left + A + B exit
static bool redraw;   // a button was pressed: draw at once, even on the screens that only redraw a few times a second
static void press(int k){   // k: 'u','d','l','r','a' (select),'b' (back)
    redraw=true;idle=0;if(rest){if(rest==2)oled_power(true);rest=0;oled_contrast(0xFF);return;}   // the first press only wakes the screen
    int mv=k=='u'?-1:k=='d'?1:0;
    if(is_list()){set_list();int n=list_n;if(mv){sel=(sel+mv+n)%n;click();}else if(k=='a')choose();
        else if(k=='b'){
            if(scr==S_WIFI){if(from_menu){from_menu=false;go(S_MENU,6);}else go(S_NEED,0);}
            else if(scr==S_KIND){if(from_menu){from_menu=false;if(ed_addr){SV.kind=bk_kind;strcpy(SV.addr,bk_addr);ed_addr=false;}go(S_MENU,5);}else if(skipW)go(S_NEED,0);else scan();}
            else if(scr==S_POOL){if(from_menu){from_menu=false;if(ed_pool){strcpy(SV.custom,bk_custom);ed_pool=false;}go(S_MENU,4);}else review();}
            else if(scr==S_MENU)go(S_MINE,0);
        }
        return;}
    switch(scr){
    case S_NOWIFI:if(k=='a'){click();scan();}else if(k=='b'){click();go(S_NEED,0);}break;
    case S_STOP:if(k=='a'){click();exit_to_poom();}else if(k=='b'){click();go(S_MINE,0);}break;
    case S_TITLE:if(titleNext){titleNext=false;start_tune();break;}if(tick<TITLE_END){tick=TITLE_END;break;}   // any button skips the animation
        if(k=='a'){click();go(S_NEED,0);}else if(k=='b'){click();exit_to_poom();}break;
    case S_NEED:if(k=='a'){char ss[33],pp[65];   // no click here: joining saved Wi-Fi comes straight after
            if(shared_wifi_get(ss,pp)){strcpy(wifi,ss);if(wifi_up()||try_join(ss,pp)){skipW=true;go(S_KIND,ki());}else{skipW=false;go(S_NOWIFI,0);}}
            else{skipW=false;scan();}}
        else if(k=='b'){click();exit_to_poom();}break;
    case S_KEYS:{int cols,ch,big;const char *chars=kchars(&cols,&ch,&big);int n=strlen(chars),c=cols;
        if(k=='a')type_key();
        else if(k=='b'){if(kb.at>=0){review();break;}
            if(kb.k==KB_PW){int l=strlen(pw);if(l)pw[l-1]=0;else scan();}
            else if(kb.k==KB_POOL){int l=strlen(SV.custom);if(l)SV.custom[l-1]=0;else go(S_POOL,NPOOLS);}
            else{int l=strlen(SV.addr);if(l)SV.addr[l-1]=0;else go(S_KIND,ki());}}
        else if(k=='l')kb.i=kb.i%c?kb.i-1:(kb.i+c-1<n-1?kb.i+c-1:n-1);
        else if(k=='r')kb.i=(kb.i%c==c-1||kb.i==n-1)?kb.i-kb.i%c:kb.i+1;
        else{int R=(n+c-1)/c,y=kb.i/c,x=kb.i%c;do y=(y+mv+R)%R;while(y*c+x>=n);kb.i=y*c+x;}
        break;}
    case S_REVIEW:{int n=strlen(SV.addr);
        if(rv.typo){click();rv.typo=false;break;}   // the "Typo in address" note: any button goes on to fixing it
        if(!rv.fix){if(k=='a'){click();if(from_menu)back_to_mine_reconnect();else go(S_POOL,SV.pool);}else if(k=='b')rv.fix=true;break;}
        if(k=='l')rv.i=(rv.i+n-1)%n;else if(k=='r')rv.i=(rv.i+1)%n;
        else if(mv){rv.i+=mv*16;if(rv.i<0)rv.i=0;if(rv.i>n-1)rv.i=n-1;}
        else if(k=='a'){keys(KB_ADDR,rv.i);if(SV.kind!=1){const char*p=strchr(CH32,SV.addr[rv.i]);kb.i=p?p-CH32:0;}}
        else{if(check_addr()){rv.fix=false;rv.ok=true;}else{if(n)SV.addr[n-1]=0;keys(KB_ADDR,-1);}}
        break;}
    case S_MINE:if(tune)break;if(won){won=0;break;}
        if(k=='a'){go(S_MENU,0);break;}if(k=='b'){click();go(S_STOP,0);break;}
        if(k=='l'||k=='r'){page=(page+(k=='r'?1:3))%4;click();}break;
    case S_ERASE:if(k=='a'&&!combo_held){erase_setup();memset(&SV,0,sizeof SV);SV.magic=MAGIC;SV.bright=1;SV.snd=1;SV.dim=1;g_life_best=0;g_best=0;g_shares=0;
            pool_stop();g_mine_on=false;from_menu=false;go(S_TITLE,0);}else if(k=='b')go(S_MENU,7);break;
    }
}

// ---------------------------------------------------------------- the tune-up checklist
static const char *TUNE[6]={"Bluetooth off","Thread and Zigbee off","Chip held at 240 MHz","Unused parts off","Hashing speed test","Connecting to pool"};
static const int TT[6]={55,50,60,55,120,85};
static int tend(int i){int s=0;for(int k=0;k<=i;k++)s+=TT[k];return s;}
static int tune_step(void){int i=0;while(i<6&&tune>tend(i))i++;return i;}
static void speed_task(void *a){double r=miner_speed_test(3500);SV.speed=r;speed_done=true;vTaskDelete(NULL);}
static void step_tune(void){
    int before=tune_step();
    if(before==4&&tune==tend(3)+1)xTaskCreate(speed_task,"speed",6144,NULL,2,NULL);
    if(before==4&&tune>=tend(4)&&!speed_done)return;             // hold the step until the test is really done
    if(before==5&&tune==tend(4)+1){char a[80];full_addr(a);pool_start(SV.pool,SV.custom,a);}
    tune++;
    if(tune>tend(5)+40){tune=0;g_mine_on=true;up0=esp_timer_get_time();last_share_us=-1;g_best=0;g_shares=0;}
}

// ---------------------------------------------------------------- heat guard
static const float TARGET=65,STOP=75,RESUME=55;
static void heat_check(void){   // once a second
    temp=chip_temp();bool alarm=heat_alarm()||isnan(temp);   // a sensor that can't be read counts as too hot
    if(hot==2){g_duty=0;if(!isnan(temp)&&temp<=RESUME){hot=0;g_duty=1;}return;}
    if(alarm||temp>=STOP){hot=2;g_duty=0;return;}
    float d=temp<=TARGET?1:(STOP-temp)/(STOP-TARGET);if(d<0)d=0;g_duty=d;hot=d<0.98f?1:0;
}


// ---------------------------------------------------------------- lights
static uint8_t LED[NUM_LEDS][3];
static void hue(float h,float o[3]){for(int k=0;k<3;k++){int kk=k==0?5:k==1?3:1;float x=fmodf(kk+h*6,6);float v=fabsf(x-3)-1;o[k]=255*(v<0?0:v>1?1:v);}}
static void lights(void){
    float b=SV.bright==0?.35f:SV.bright==1?.7f:1;int m=SV.lights;memset(LED,0,sizeof LED);
    #define PUT(i,r,g,bl,k) do{float kk=(k)*b;int v;v=LED[i][0]+(r)*kk;LED[i][0]=v>255?255:v;v=LED[i][1]+(g)*kk;LED[i][1]=v>255?255:v;v=LED[i][2]+(bl)*kk;LED[i][2]=v>255?255:v;}while(0)
    if(m==2)return;
    if(scr==S_TITLE){int t=tick;title_layout();
        for(int n=0;n<TLn;n++){int d=t-TL[n].t0-T_F;if(d<0)continue;int i=led_x(TL[n].x+4);
            if(d<12){float k=1-d/14.0f;PUT(i,255,240,210,k<.3f?.3f:k);}else PUT(i,255,150,20,.3f);}   // each letter lights the light under it
        int sx=scratch_x(t);if(t>=T_SC0&&sx<T_PW)PUT(led_x(T_PX+sx),220,230,255,.9f);              // a glint follows the scratch
        if(t>=T_WIN&&t<T_WIN+24&&((t-T_WIN)>>2)%2==0)for(int i=0;i<9;i++)PUT(i,255,200,60,1);         // all nine flash gold
        if(t>=T_WIN+24){float k=.06f+.16f*(.5f+.5f*sinf((t-T_WIN-24)*2*M_PI/300));for(int i=0;i<9;i++)PUT(i,255,150,20,k);}
        return;}
    bool conn=pool_state()!=POOL_LIVE;
    if(scr==S_MINE&&(tune||conn)){float k=.3f+.25f*sinf(tick*.12f);for(int i=6;i<9;i++)PUT(i,60,120,255,k);return;}
    if(scr==S_MINE&&hot==2){float k=.35f+.3f*sinf(tick*.1f);for(int i=0;i<9;i++)PUT(i,255,30,10,k);return;}
    if(scr==S_MINE&&won){float k=(tick>>2)&1?1:.15f;for(int i=0;i<9;i++)PUT(i,255,190,40,k);return;}
    if(scr!=S_MINE&&scr!=S_STOP)return;
    int bt=tick-bestT,st=tick-shareT;int t=-1,len=0;float pk=0;
    if(bt>=0&&bt<240){t=bt;len=240;pk=1;}else if(st>=0&&st<70){t=st;len=70;pk=.8f;}
    if(t>=0){float fade=(len-t)/20.0f;if(fade>1)fade=1;for(int i=0;i<9;i++){bool on=((i+(tick>>2))%3)!=0;float c[3];hue(fmodf(i/9.0f+tick/30.0f,1),c);PUT(i,c[0],c[1],c[2],(on?1:.15f)*pk*fade);}return;}
    if(m==1)return;
    float k=.08f+.18f*(.5f-.5f*cosf(tick*2*M_PI/300));for(int i=0;i<9;i++)PUT(i,30,255,80,k);   // mining: a slow, soft green breath
}

// ---------------------------------------------------------------- drawing
static void dots(int n){for(int i=0;i<4;i++){if(i==n)box(102+i*6,7,4,3,1);else box(103+i*6,8,2,1,1);}}
static void rows(const char *a[],const char *b[],int n){int g2=n>3?11:15;for(int i=0;i<n;i++){int y=16+i*g2;S(a[i],4,y+3,1);Jr(b[i],123,y,1,1);if(i<n-1&&n<4)box(4,y+g2-2,120,1,1);}}
static void rows4(const char *a[],const char *b[]){for(int i=0;i<4;i++){int y=19+i*11;S(a[i],4,y,1);Sr(b[i],123,y,1);if(i<3)box(4,y+8,120,1,1);}}   // four lines: Pool and Speed
static void draw_stats(void){
    bool conn=pool_state()!=POOL_LIVE,live=!conn&&hot!=2;char v[24],tail[24],tt[12],a[80];
    card(2,2,124,30,0,1);if(conn)strcpy(v,"--");else snprintf(v,sizeof v,"%.0f",g_rate/1e3);int e=J(v,7,7,1,2);S("KH/s",e+3,22,1);
    const char *st=!wifi_up()?"no Wi-Fi":conn?"connecting":hot==2?"cooling":hot?"warm":pool_on_backup()?"on backup":"mining";
    full_addr(a);int l=strlen(a);snprintf(tail,sizeof tail,"%.4s...%s",a,l>4?a+l-4:"");if(isnan(temp))strcpy(tt,"-- C");else snprintf(tt,sizeof tt,"%d C",temp<0?0:(int)lroundf(temp));
    int dx=121-Sw(st)-8;if(live&&tick%60<40)box(dx+1,7,3,3,1);else if(!live)card(dx,6,5,5,0,1);
    Sr(st,121,6,1);Sr(tail,121,14,1);
    Sr(tt,121,22,1);sig(121-Sw(tt)-15,22,bars(wifi_rssi()?wifi_rssi():-90),1);
    char tn[8];if(isnan(temp))strcpy(tn,"--");else snprintf(tn,sizeof tn,"%d",temp<0?0:(int)lroundf(temp));int x=121-Sw(tt)+Sw(tn);box(x+1,22,2,2,1);dot(x+1,22,0);
    bool nb=tick-bestT<120&&tick-bestT>=0,ns=tick-shareT<30&&tick-shareT>=0;
    // three equal boxes; every value is three digits or fewer, so it always fits (the box flashes white for a new best or a share)
    card(2,34,40,28,nb,1);S(g_life_best>0?"BEST 1 in":"BEST",6,38,nb?0:1);
    if(g_life_best>0){char s[16];short_num(g_life_best*4294967296.0,s);J(s,6,46,nb?0:1,1);}else J("-",6,46,1,1);
    char sh[16];short_num(SV.life_shares,sh);card(44,34,40,28,ns,1);S("SHARES",48,38,ns?0:1);J(sh,48,46,ns?0:1,1);
    char ck[12];clockstr(ck);card(86,34,40,28,0,1);S("UPTIME",90,38,1);J(ck,90,46,1,1);
}
static void draw_odds(void){double need=ndiff()*4294967296.0,R=rate_now();char d[16],o[24],w[24],t[16];
    short_num(ndiff(),d);short_num(need/(R*86400),t);snprintf(o,sizeof o,"1 in %s",t);years(need/R/31557600,w);
    title("Odds",NULL);dots(1);const char *A[3]={"Network difficulty","Odds today","Average wait"},*B[3]={d,o,w};rows(A,B,3);}
static void draw_pool(void){char sd[16],ag[16],rs[16];diffstr(pool_share_diff(),sd);ago(ag);snprintf(rs,sizeof rs,"%d dBm",wifi_rssi()<-99?-99:wifi_rssi());
    title("Pool",NULL);dots(2);Sr(rs,95,5,1);sig(95-Sw(rs)-15,4,bars(wifi_rssi()),1);
    // 1.0.4: how many shares the pool turned down since the app opened, and a label that says when this is a backup
    char rj[28],r1[16],r2[16];uint32_t no=pool_rejected(),all=no+pool_accepted();short_num(no,r1);short_num(all,r2);snprintf(rj,sizeof rj,"%s of %s",r1,r2);
    const char *nm=pool_on_backup()?"Backup pool":"Name";
    const char *A[4]={nm,"Share difficulty","Last share","Rejected"},*B[4]={fit(pool_name_now(),123-(4+Sw(nm)+6),false),sd,ag,rj};rows4(A,B);}
// 1.0.3 speed test: what the speed test picked, and how much of the chip the screen and lights use
static float ui_share=-1;   // share of the chip's time the app's main loop and the screen task used over the last 5 seconds
static void cpu_share(void){
    static TaskStatus_t ts[24];static uint32_t p_tot,p_ui;
    uint32_t tot=0;UBaseType_t n=uxTaskGetSystemState(ts,24,&tot);uint32_t ui=0;
    for(UBaseType_t i=0;i<n;i++)if(!strcmp(ts[i].pcTaskName,"main")||!strcmp(ts[i].pcTaskName,"disp"))ui+=ts[i].ulRunTimeCounter;
    if(p_tot&&tot!=p_tot)ui_share=(float)(uint32_t)(ui-p_ui)/(float)(uint32_t)(tot-p_tot);
    p_tot=tot;p_ui=ui;}
static void draw_speed(void){char a[24],b[16],c[16],d[16];
    snprintf(a,sizeof a,"%s",miner_method());
    if(miner_test_rate()>0)snprintf(b,sizeof b,"%.0f KH/s",miner_test_rate()/1e3);else strcpy(b,"--");
    if(miner_block_us()>0)snprintf(c,sizeof c,"%.2f us",miner_block_us());else strcpy(c,"--");
    if(ui_share<0)strcpy(d,"--");else snprintf(d,sizeof d,"%.1f%%",ui_share*100);
    title("Speed",NULL);dots(3);const char *A[4]={"Way picked","Startup test","One SHA block","Screen, lights"},*B[4]={a,b,c,d};
    rows4(A,B);}
// what the mining screens show, boiled down to one number: when it changes, the screen needs drawing
static uint32_t view_key(void){
    uint32_t k=2166136261u;
    #define MIX(v) do{uint64_t x_=(uint64_t)(v);k=(k^(uint32_t)x_)*16777619u;k=(k^(uint32_t)(x_>>32))*16777619u;}while(0)
    #define MIXD(d) do{double d_=(d);uint64_t b_;memcpy(&b_,&d_,8);MIX(b_);}while(0)
    int64_t now=esp_timer_get_time();
    MIX(scr);MIX(page);MIX(pool_state());MIX(wifi_up());MIX(hot);MIX(isnan(temp)?999:lroundf(temp));MIX(wifi_rssi());
    MIX(llround(g_rate/1e3));MIX(llround(rate_now()/1e3));MIXD(g_life_best);MIX(SV.life_shares);MIXD(ndiff());MIXD(pool_share_diff());
    MIX(up0?(now-up0)/1000000:-1);MIX(last_share_us>=0?(now-last_share_us)/1000000:-1);   // the uptime and "last share" clocks, to the second
    MIX(tick%60<40);MIX(tick-bestT<120&&tick-bestT>=0);MIX(tick-shareT<30&&tick-shareT>=0);   // the live dot's blink and the boxes that flash
    MIXD(ui_share);MIXD(miner_test_rate());MIXD(miner_block_us());MIX((uintptr_t)pool_name_now());MIX(pool_rejected());MIX(pool_accepted());MIX(pool_on_backup());
    #undef MIXD
    #undef MIX
    return k;}
static void draw_win(void){card(2,2,124,60,1,1);Jm("BLOCK",8,0,2);Jm("FOUND",30,0,1);Sm("You win 3.125 BTC",48,0);}
static void key_draw(char q,int x,int y,int w,int h,bool on,int bigk){int c=on?0:1;if(on)sel1(x,y,w,h);int cx=x+(w>>1),cy=y+(h>>1);
    if(q=='\n'){line(cx-3,cy,cx-1,cy+2,c);line(cx-1,cy+2,cx+3,cy-2,c);}
    else if(q=='\b'){line(cx-3,cy,cx+3,cy,c);line(cx-3,cy,cx-1,cy-2,c);line(cx-3,cy,cx-1,cy+2,c);}
    else if(q==1){if(caps==2)S("ab",cx-3,cy-2,c);else{line(cx,cy-3,cx-3,cy,c);line(cx,cy-3,cx+3,cy,c);box(cx-1,cy,3,3,c);if(caps==1)box(cx-2,cy-1,5,1,c);}}
    else if(q==' '){box(cx-3,cy+1,7,1,c);box(cx-3,cy,1,1,c);box(cx+3,cy,1,1,c);}
    else{char s[2]={q,0};if(bigk)J(s,cx-(Jw(s,1)>>1),y+2,c,1);else S(s,cx-(Sw(s)>>1),cy-2,c);}}
static char stepbuf[8];
static const char *stepn(int i){if(from_menu)return "";snprintf(stepbuf,sizeof stepbuf,"%d of %d",skipW?i-1:i,skipW?2:3);return stepbuf;}
static void draw(void){
    cls();
    switch(scr){
    case S_TITLE:draw_title(tick);break;
    case S_NEED:title("Before you start",NULL);Sm("You need a Bitcoin address to play.",18,1);Sm("Any wallet app can make one.",27,1);Sm("If you win, the prize goes there.",36,1);Sm("A  continue      B  back to menu",55,1);break;
    case S_NOWIFI:{char l[48];title("Wi-Fi",NULL);snprintf(l,sizeof l,"Can't reach %s,",fit(wifi,120-Sw("Can't reach ,"),false));Sm(l,18,1);Sm("the network saved on this POOM.",27,1);Sm("Pick another one to use.",36,1);Sm("A  pick one      B  back",55,1);break;}
    case S_STOP:title("Stop mining?",NULL);Sm("Your best and shares stay saved.",20,1);Sm("Next time it opens straight to stats.",29,1);Sm("A  stop          B  keep mining",55,1);break;
    case S_WIFI:{set_list();title("Wi-Fi",stepn(1));list_room=17;list(16,3,false);list_room=0;int o=sel-1;if(o>list_n-3)o=list_n-3;if(o<0)o=0;
        for(int i=0;i<3&&o+i<nnets;i++)sig(105,16+i*13+2,bars(nets[o+i].rssi),o+i==sel?0:1);
        Sm(sel<nnets&&nets[sel].open?"Open network, no password":nnets?"2.4 and 5 GHz both work":"No networks found",55,1);break;}
    case S_KIND:set_list();title("Address",stepn(2));list(16,3,false);Sm("Public address only, no seed words",55,1);break;
    case S_POOL:{set_list();title("Pool",stepn(3));list(16,3,false);char h[48],e[20];
        if(sel<NPOOLS){static const char *ABOUT[NPOOLS]={"Free, made for tiny miners like this","NMMiner's server in Australia","Community run, 0% fee","Jay's pick: 0% fee, live leaderboards"};
            strcpy(h,ABOUT[sel]);(void)e;}   // one line about each pool (no share times)
        else strcpy(h,"Any pool, as name:port");Sm(h,55,1);break;}
    case S_MENU:set_list();title("Settings",NULL);list(16,3,true);Sm(MENU_H[sel<8?sel:0],55,1);break;
    case S_ERASE:title("Start over?",NULL);Sm("This erases your address, pool,",24,1);Sm("best guess and shares.",32,1);Sm("A erase   B keep",52,1);break;
    case S_KEYS:{int cols,ch,big;const char *chars=kchars(&cols,&ch,&big);char label[48],val[80];int n=strlen(chars);
        if(kb.k==KB_PW){snprintf(label,sizeof label,"Password for %.18s",wifi);int l=strlen(pw);memset(val,'*',l);val[l]=0;}
        else if(kb.k==KB_POOL){strcpy(label,"Pool, then : and port");strcpy(val,SV.custom);}
        else{if(kb.at>=0)snprintf(label,sizeof label,"Change letter %d",kb.at+1);else strcpy(label,"Bitcoin address");strcpy(val,SV.addr);}
        if(kb.bad){kb.bad--;card(2,2,124,18,1,1);Sm(kb.msg,8,0);}
        else{S(label,4,2,1);if(kb.k==KB_ADDR&&kb.at<0){char c[12];if(SV.kind==1)snprintf(c,sizeof c,"%d",(int)strlen(SV.addr));else snprintf(c,sizeof c,"%d of %d",(int)strlen(SV.addr),alen());Sr(c,123,2,1);}
            card(2,9,124,11,0,1);
            if(kb.k==KB_ADDR){char all[80];full_addr(all);int pl=strlen(pre()),L=strlen(all);
                int st=kb.at>=0?((pl+kb.at)/4-1)*4:((L-1)/4-3)*4;if(st<0)st=0;char win[17];strncpy(win,all+st,16);win[16]=0;
                int e=mono(win,5,12,1,kb.at>=0?pl+kb.at-st:-1);if(kb.at<0&&(tick&16)&&L-st<16)box(e+1,17,5,1,1);}
            else{int l=strlen(val);const char *t=l>19?val+l-19:val;int e=kb.k==KB_PW?mono(t,5,12,1,-1):S(t,5,12,1);if(tick&16)box(e+1,17,5,1,1);}}
        int cw=124/cols,x0=2+((124-cw*cols)>>1);for(int i=0;i<n;i++)key_draw(chars[i],x0+(i%cols)*cw,22+(i/cols)*ch,cw,ch,i==kb.i,big);
        break;}
    case S_REVIEW:{
        if(rv.typo){char l[40];title("Typo in address",NULL);
            if(typo_at>=0&&typo_swap)snprintf(l,sizeof l,"Letters %d and %d look swapped.",typo_at+1,typo_at+2);
            else if(typo_at>=0)snprintf(l,sizeof l,"Letter %d looks wrong.",typo_at+1);else strcpy(l,"One or more letters are wrong.");
            Sm(l,20,1);Sm("Check it against your wallet app,",29,1);Sm(typo_at>=0?(typo_swap?"then swap them back.":"then fix that letter."):"then fix the ones that differ.",38,1);Sm("A  fix it",55,1);break;}
        char tt[24];if(rv.fix&&!rv.ok&&typo_at>=0)snprintf(tt,sizeof tt,"Fix letter %d",typo_at+1);else strcpy(tt,rv.fix?(rv.ok?"Pick a letter":"Find the typo"):"Address OK");
        title(tt,NULL);const char *p=pre();int pl=strlen(p);
        if(SV.kind==2){char F[80];full_addr(F);int ci=rv.i+pl;for(int j=0;j<4;j++){int s=j*16;if(s>=(int)strlen(F))break;char t[17];strncpy(t,F+s,16);t[16]=0;mono(t,7,17+j*9,1,rv.fix&&ci>=s&&ci<s+16?ci-s:-1);}}
        else{if(pl){char l[16];snprintf(l,sizeof l,"After %s:",p);S(l,4,16,1);}for(int j=0;j<3;j++){int s=j*16;if(s>=(int)strlen(SV.addr))break;char t[17];strncpy(t,SV.addr+s,16);t[16]=0;mono(t,7,(pl?25:19)+j*9,1,rv.fix&&rv.i>=s&&rv.i<s+16?rv.i-s:-1);}}
        Sm(rv.fix?(rv.ok?"A change   B done":"A change letter   B erase end"):"A looks right   B fix it",55,1);break;}
    case S_MINE:
        if(tune){title("Tuning up",NULL);int n=tune_step();for(int i=0;i<6&&i<=n;i++){int y=16+i*8;int e=S(TUNE[i],4,y,1);
            if(i<n){line(116,y+2,118,y+4,1);line(118,y+4,122,y,1);}
            else{for(int d=0;d<3;d++)if(((tick>>3)%4)>d)box(e+2+d*3,y+4,1,1,1);
                if(i==4){float p=(tune-tend(3))/(float)TT[4];if(p>1)p=1;box(84,y+1,28,3,1);box(85,y+2,26,1,0);box(85,y+2,(int)(26*p),1,1);}}}
            break;}
        if(won){draw_win();break;}
        if(page==0)draw_stats();else if(page==1)draw_odds();else if(page==2)draw_pool();else draw_speed();break;
    }
}

// ---------------------------------------------------------------- screen task (the I2C screen is slow, so it gets its own task)
static uint8_t s_front[1024];static SemaphoreHandle_t s_fmx;static TaskHandle_t s_disp;
static void disp_task(void *a){static uint8_t buf[1024];for(;;){ulTaskNotifyTake(pdTRUE,portMAX_DELAY);xSemaphoreTake(s_fmx,portMAX_DELAY);memcpy(buf,s_front,1024);xSemaphoreGive(s_fmx);oled_flush(buf);}}
static void present(void){xSemaphoreTake(s_fmx,portMAX_DELAY);memcpy(s_front,fb,1024);xSemaphoreGive(s_fmx);xTaskNotifyGive(s_disp);}
static void show_now(void){present();vTaskDelay(pdMS_TO_TICKS(120));}

// ---------------------------------------------------------------- background Wi-Fi keeper: rejoins the POOM's saved network if it drops
static void wifi_keeper(void *a){for(;;){vTaskDelay(pdMS_TO_TICKS(1000));if((scr==S_MINE||scr==S_STOP||scr==S_MENU)&&SV.addr[0]&&!wifi_up()){char s[33],p[65];if(shared_wifi_get(s,p)){strcpy(wifi,s);if(!wifi_join(s,p,15000))vTaskDelay(pdMS_TO_TICKS(15000));}}}}

static uint8_t prev;static int hT,chord;static int64_t last_heat,last_save,last_share_calc;static bool dirty;
void app_setup(void){
    esp_err_t e=nvs_flash_init();if(e==ESP_ERR_NVS_NO_FREE_PAGES||e==ESP_ERR_NVS_NEW_VERSION_FOUND){nvs_flash_erase();nvs_flash_init();}
    hw_init();
    s_fmx=xSemaphoreCreateMutex();xTaskCreate(disp_task,"disp",3072,NULL,3,&s_disp);
    net_init();miner_start();
    bool have=load();g_life_best=SV.life_best;g_guesses=SV.guesses;
    if(have)save();   // puts the setup back in the POOM's memory if it came from the card, and makes sure the card has a copy
    char s[33],p[65];if(shared_wifi_get(s,p))strcpy(wifi,s);
    if(have)titleNext=true;   // set up already: the title rolls straight on into the tune-up and stats; the Wi-Fi keeper joins meanwhile
    xTaskCreate(wifi_keeper,"wifikeep",4096,NULL,2,NULL);
    last_save=esp_timer_get_time();
}
void app_frame(void){
    {
        tick++;
        title_sound(tick);if(scr==S_TITLE&&titleNext&&tick>=TITLE_END){titleNext=false;start_tune();}
        // buttons
        uint8_t b=buttons(),edge=b&~prev;prev=b;
        static const char KC[6]={'u','d','l','r','a','b'};
        combo_held=(b&(K_L|K_B))!=0;
        for(int i=0;i<6;i++)if(edge&(1<<i)){hT=0;press(KC[i]);}
        int held=-1;for(int i=0;i<4;i++)if(b&(1<<i))held=i;
        if(held>=0&&++hT>18&&hT%5==0&&(scr==S_KEYS||scr==S_REVIEW))press(KC[held]);
        if((b&(K_L|K_A|K_B))==(K_L|K_A|K_B)){++chord;if(chord==90)save();if(chord==180)exit_to_poom();}else chord=0;   // POOM 1.0.20+ leaves at 2 s; save at 1.5 s; older firmware: we leave at 3 s
        // mining events
        // 1.0.4: a share counts when the pool says yes to it, not when it's found
        {static uint32_t seen;uint32_t sh=pool_accepted();if(sh!=seen){SV.life_shares+=sh-seen;seen=sh;last_share_us=esp_timer_get_time();dirty=true;ev_share=true;}}
        if(ev_share){ev_share=false;if(scr==S_MINE||scr==S_STOP)shareT=tick;}
        if(ev_best){ev_best=false;dirty=true;if((scr==S_MINE||scr==S_STOP)&&!tune&&esp_timer_get_time()-up0>5000000){bestT=tick;bell();}}
        if(ev_block){ev_block=false;won=1;save();if(SV.snd)tone(1568,600);}
        if(won&&scr==S_MINE&&++won>3600)won=0;   // the win screen stays a minute, or until a button
        g_mine_on=(scr==S_MINE&&!tune)||scr==S_STOP||(scr==S_MENU&&SV.addr[0]&&!tune&&pool_state()!=POOL_OFF);
        if(tune)step_tune();
        if(pool_net_diff()>0)SV.ndiff=pool_net_diff();
        int64_t now=esp_timer_get_time();
        if(now-last_heat>1000000){last_heat=now;heat_check();}
        if(now-last_share_calc>5000000){last_share_calc=now;cpu_share();}
        if(dirty&&now-last_save>600000000LL){save();last_save=now;dirty=false;}   // every 10 minutes at most, so storage doesn't wear
        if(bell_t>0&&--bell_t==0&&SV.snd)tone(1568,260);
        buzzer_tick();
        // the screen is an OLED: a picture left on it for days can burn in. Dim after a minute, off after ten; the lights keep breathing
        if(SV.dim&&scr==S_MINE&&!won){++idle;if(rest==0&&idle>FPS*60){rest=1;oled_contrast(0x01);}else if(rest==1&&idle>FPS*600){rest=2;oled_power(false);}}
        if(won&&rest){if(rest==2)oled_power(true);rest=0;oled_contrast(0xFF);idle=0;}   // a block wakes it
        // 1.0.3: the mining screens are only drawn when something on them has changed. They're checked 15 times a second,
        // at the same moments 1.0.2 drew them, so every change shows exactly when it did before; when nothing has
        // changed (most of the time) nothing is drawn. The lights run as in 1.0.2, 30 times a second, but colours that
        // haven't changed aren't sent again.
        bool calm=(scr==S_MINE&&!tune&&!won)||scr==S_STOP;
        if(tick%2==0){lights();leds_show(LED);}
        static uint32_t last_key;static int64_t last_draw;
        if(rest!=2&&(redraw||tick%((scr==S_TITLE&&oled_fast())?2:4)==0)){   // nothing to draw while the screen is off; the title at 30 a second when the screen bus allows
            uint32_t k=calm?view_key():0;
            if(redraw||!calm||k!=last_key||now-last_draw>=1000000){redraw=false;last_key=k;last_draw=now;draw();present();}}
    }
}
void app_main(void){app_setup();TickType_t wake=xTaskGetTickCount();for(;;){app_frame();vTaskDelayUntil(&wake,pdMS_TO_TICKS(16));}}

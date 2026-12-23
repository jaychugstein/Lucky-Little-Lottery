// Draws every screen with extreme values and checks that no text touches a box edge, the screen edge, or other text.
#include "simstubs.h"
#include "../../main/app.c"
static int fails;static char seen[400][120];static int nseen;
static void report(const char *what){for(int i=0;i<nseen;i++)if(!strcmp(seen[i],what))return;if(nseen<400)strcpy(seen[nseen++],what);printf("  %s\n",what);fails++;}
static void check(const char *where){
  for(int i=0;i<gfx_n;i++){gfx_item_t *t=&gfx_log[i];if(t->k!='t'&&t->k!='g')continue;char m[120];
    if(t->x0<2||t->x1>125||t->y0<2||t->y1>61){snprintf(m,sizeof m,"%s: \"%s\" too close to the screen edge (x %d-%d, y %d-%d)",where,t->s,t->x0,t->x1,t->y0,t->y1);report(m);}
    int best=-1,area=1<<30;for(int j=0;j<gfx_n;j++){gfx_item_t *c=&gfx_log[j];if(c->k!='c'&&c->k!='f')continue;
      if(t->x0>=c->x0&&t->x0<=c->x1&&t->y0>=c->y0&&t->y0<=c->y1){int a=(c->x1-c->x0)*(c->y1-c->y0);if(a<area){area=a;best=j;}}}
    if(best>=0){gfx_item_t *c=&gfx_log[best];int g=c->k=='f'?1:2;if(t->x0<c->x0+g||t->x1>c->x1-g||t->y0<c->y0+g||t->y1>c->y1-(g-1)){snprintf(m,sizeof m,"%s: \"%s\" touches its box (x %d-%d in box %d-%d)",where,t->s,t->x0,t->x1,c->x0,c->x1);report(m);}}
    for(int j=i+1;j<gfx_n;j++){gfx_item_t *u=&gfx_log[j];if(u->k!='t'&&u->k!='g')continue;
      if(t->x0<=u->x1+1&&u->x0<=t->x1+1&&t->y0<=u->y1+1&&u->y0<=t->y1+1){snprintf(m,sizeof m,"%s: \"%s\" runs into \"%s\"",where,t->s,u->s);report(m);}}}
}
static void shot(const char *where){gfx_n=0;draw();check(where);}
int main(void){
  if(setjmp(out))return 1;
  app_setup();
  SV.addr[0]=0;strcpy(SV.addr,"ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq");SV.kind=0;
  pstate=POOL_LIVE;scr=S_MINE;tune=0;won=0;
  double R[]={0,1,999,9e3,150e3,999e3,1.5e6,9.9e6},SH[]={0,9,999,9999,99999,999999,4.2e9},B[]={0,1e-6,1e-3,1,999,1e6,1e9,1e12,1e15,1e20},
         UP[]={0,59,3599,35999,86399,99*3600,365*86400.,30*365*86400.},T[]={-5,0,9,47,80,99,0.0/0.0},RS[]={-20,-58,-100},SD[]={0,0.0001234,0.001,1,1234.5,1e6,1e12},
         ND[]={1,1e12,134.68e12,9.99e14,1e16,1e20},AG[]={-1,5,3599,86399,400*86400.};
  const char *PN[]={"NMMiner Solo","FindMyBlock","solobtc.nmminer.com:3333","a.very.long.custom.pool.example.com:3333"};
  int kinds[3]={0,1,2};const char *AD[3]={"ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq","1BvBMSEYstWetqTFn5Au4m4GFg7xJaNVN2","0xlxvlhemja6c4dqv22uapctqupfhlxm9h8z3k2e72q4k9hcz7vqzk5jj0"};
  unsigned seed=1;
  #define PICK(a) a[(seed=seed*1103515245+12345)%(sizeof a/sizeof a[0])]
  for(int it=0;it<6000;it++){
    double r=PICK(R),sh=PICK(SH),b=PICK(B),up=PICK(UP),te=PICK(T),rs=PICK(RS),sd=PICK(SD),nd=PICK(ND),ag=PICK(AG);
    if(it==0){r=R[7];sh=SH[6];b=B[9];up=UP[7];te=99;rs=-100;sd=SD[6];nd=ND[5];ag=AG[4];}
    int k=PICK(kinds);SV.kind=k;strcpy(SV.addr,AD[k]);
    g_rate=r;SV.speed=r;SV.life_shares=(uint32_t)sh;g_life_best=b;now_us=100000000000LL;up0=now_us-(int64_t)(up*1e6);if(up==0)up0=0;
    temp=te;sim_rssi=(int)rs;sim_sdiff=sd;sim_ndiff=nd;SV.ndiff=nd;last_share_us=ag<0?-1:now_us-(int64_t)(ag*1e6);sim_pool=PICK(PN);
    hot=PICK(kinds);pstate=PICK(kinds)==0?POOL_OFF:POOL_LIVE;
    bestT=(it%3==0)?tick:-999;shareT=(it%3==1)?tick:-999;
    sim_acc=(uint32_t)PICK(SH);sim_rej=(uint32_t)PICK(SH);if(sim_acc>2000000000u)sim_acc=2000000000u;if(sim_rej>2000000000u)sim_rej=2000000000u;sim_backup=PICK(kinds)==0;
    page=0;shot("Stats");page=1;shot("Odds");page=2;shot("Pool");
    {const char*MM[]={"software","full","overlap+ -1/-1","tight2 5/4","tight -1/-1","overlap+"};double TR[]={0,999,151234,999999,9999999},BU[]={0,1.62,99.99,999.99},US[]={-1,0,0.008,0.5,1};
     sim_meth=PICK(MM);sim_tr=PICK(TR);sim_bu=PICK(BU);ui_share=PICK(US);page=3;shot("Speed");}}
  // set-up screens with long names
  const char *longnets[3]={"Free Public WiFi At Tim Hortons!","ABCDEFGHIJKLMNOPQRSTUVWXYZ012345","WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW"};
  memcpy(sim_nets,longnets,sizeof longnets);scan();for(sel=0;sel<list_n;sel++)shot("Wi-Fi list");
  strcpy(wifi,"WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW");scr=S_NOWIFI;shot("Can't reach Wi-Fi");
  scr=S_MENU;for(sel=0;sel<8;sel++){for(int l=0;l<3;l++){SV.lights=l;SV.bright=l;SV.snd=l&1;SV.dim=l&1;shot("Settings");}}
  scr=S_POOL;for(sel=0;sel<NPOOLS+1;sel++){g_rate=1;shot("Pool list");g_rate=1e7;shot("Pool list");}
  scr=S_MINE;tune=1;for(int t=1;t<700;t+=7){tune=t;tick=t;shot("Tune-up");}tune=0;
  won=1;shot("Win");won=0;
  // typo screens and fix screens, every kind of address, typo anywhere
  scr=S_REVIEW;for(int k=0;k<3;k++){SV.kind=k;strcpy(SV.addr,AD[k]);int n=strlen(SV.addr);
    for(int at=0;at<n;at+=5){strcpy(SV.addr,AD[k]);SV.addr[at]=SV.addr[at]==(k==1?'2':'2')?'3':'2';review();shot("Typo note");rv.typo=false;shot("Fix screen");}
    strcpy(SV.addr,AD[k]);char t=SV.addr[3];SV.addr[3]=SV.addr[4];SV.addr[4]=t;review();shot("Swap note");}
  typo_at=-1;rv.typo=true;shot("Typo note, not found");
  // the typo finder itself
  {int bad=0,tries=0;for(int k=0;k<3;k++){int n=strlen(AD[k]);const char*set=k==1?CH58:CH32;int ns=k==1?58:32;
     for(int at=0;at<n;at++)for(int c=0;c<ns;c+=7){strcpy(SV.addr,AD[k]);SV.kind=k;if(set[c]==SV.addr[at])continue;SV.addr[at]=set[c];
       if(check_addr())continue;find_typo();tries++;if(typo_at!=at||typo_swap){bad++;if(bad<4)printf("  typo at %d in kind %d found as %d\n",at,k,typo_at);}}
     for(int at=0;at+1<n;at++){strcpy(SV.addr,AD[k]);if(SV.addr[at]==SV.addr[at+1])continue;char t=SV.addr[at];SV.addr[at]=SV.addr[at+1];SV.addr[at+1]=t;if(check_addr())continue;find_typo();tries++;if(typo_at!=at||!typo_swap){bad++;if(bad<8)printf("  swap at %d in kind %d found as %d\n",at,k,typo_at);}}}
   printf("typo finder: %d of %d typos pinned to the right letter\n",tries-bad,tries);}
  printf("%d problems\n",fails);return fails?1:0;}

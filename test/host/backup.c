// The SD card backup (1.0.3): what comes back after a fresh install, what wins when both are there, and Start over.
//   gcc -O1 -w -I. -I../../main -o backup backup.c ../../main/gfx.c ../../main/mine.c -lm && ./backup
#include "simstubs.h"
#include "../../main/app.c"
static int fails;
#define CHECK(c,...) do{if(c){printf("ok   ");}else{printf("FAIL ");fails++;}printf(__VA_ARGS__);printf("\n");}while(0)
static save_t good(void){save_t t;memset(&t,0,sizeof t);t.magic=MAGIC;t.kind=0;strcpy(t.addr,"ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq");t.bright=2;t.snd=1;t.dim=1;t.lights=1;
    t.life_best=5000;t.life_shares=42;t.guesses=123456789;return t;}
int main(void){
    save_t t=good();
    // 1) a fresh install: nothing in the POOM's memory, the backup on the card
    have_store=0;sd_n=-1;sim_card=1;sd_backup_write(&t,sizeof t);
    bool h=load();CHECK(h&&SV.life_shares==42&&SV.life_best==5000&&SV.guesses==123456789&&SV.bright==2&&SV.lights==1&&!strcmp(SV.addr,t.addr),"fresh install: setup, settings and records come back from the SD card");
    g_life_best=SV.life_best;g_guesses=SV.guesses;save();CHECK(have_store&&((save_t*)store)->life_shares==42,"and go back into the POOM's memory");
    // 2) both there: the POOM's memory wins, records never go backwards
    save_t n=good();n.life_shares=40;n.life_best=9000;n.guesses=5;n.bright=0;memcpy(store,&n,sizeof n);store_n=sizeof n;have_store=1;
    h=load();CHECK(h&&SV.bright==0&&SV.life_shares==42&&SV.life_best==9000&&SV.guesses==123456789,"both there: settings from the POOM's memory, the higher of each record");
    // 3) a damaged or foreign backup is ignored
    have_store=0;save_t bad=good();strcpy(bad.addr,"ar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdx");sd_backup_write(&bad,sizeof bad);
    h=load();CHECK(!h&&!SV.addr[0],"a backup whose address doesn't check out is ignored: setup starts fresh");
    sd_n=10;h=load();CHECK(!h,"a backup of the wrong size is ignored");
    // 4) no card at all: everything works from the POOM's memory as before
    sim_card=0;memcpy(store,&n,sizeof n);store_n=sizeof n;have_store=1;h=load();CHECK(h&&SV.life_shares==40,"no SD card: works from the POOM's memory as before");
    g_life_best=SV.life_best;g_guesses=SV.guesses;save();CHECK(1,"saving with no card doesn't stop anything");
    // 5) Start over erases the card's copy too
    sim_card=1;sd_backup_write(&t,sizeof t);erase_setup();have_store=0;h=load();CHECK(!h&&sd_n<0,"Start over erases the SD card copy, so it can't come back");
    // 6) a half-typed address is never saved to the card
    memset(&SV,0,sizeof SV);SV=good();ed_addr=true;bk_kind=0;strcpy(bk_addr,t.addr);strcpy(SV.addr,"ar0sr");g_life_best=SV.life_best;g_guesses=SV.guesses;save();ed_addr=false;
    CHECK(sd_n==(int)sizeof(save_t)&&!strcmp(((save_t*)sd_file)->addr,t.addr),"while a new address is being typed, the card keeps the old, whole one");
    printf(fails?"\n%d FAILED\n":"\nall passed\n",fails);return fails!=0;
}

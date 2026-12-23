// Tests main/miner.c's ways of hashing against plain software, on a pretend SHA circuit.
//   gcc -O2 -I. -I../../main -o turbo turbo.c ../../main/mine.c && ./turbo
#include <string.h>
#include <stdlib.h>
#define MINER_HOST 1
#include "miner_host.h"
#include "../../main/miner.c"
int LATCH=1,BUSYREADS=3,HANG=0;long n_writes,n_reads,n_spoiled;
// ---- the pretend circuit
static uint32_t H[8],M[16],Mlatched[16];static int busy;static int pending;   // 1 continue, 2 start
static uint32_t bs(uint32_t x){return __builtin_bswap32(x);}
static void compress(uint32_t st[8],const uint32_t m[16]){uint8_t blk[64];for(int i=0;i<16;i++)memcpy(blk+4*i,&m[i],4);
    sha_state s;for(int i=0;i<8;i++)s.h[i]=st[i];sha256_block(&s,blk);for(int i=0;i<8;i++)st[i]=s.h[i];}
static void finish(void){if(!pending)return;const uint32_t *m=LATCH?Mlatched:M;
    if(!LATCH&&memcmp(Mlatched,M,64))n_spoiled++;
    uint32_t st[8];if(pending==1)for(int i=0;i<8;i++)st[i]=bs(H[i]);else{static const uint32_t iv[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};memcpy(st,iv,32);}
    compress(st,m);for(int i=0;i<8;i++)H[i]=bs(st[i]);pending=0;busy=0;}
void REG_WRITE(uint32_t a,uint32_t v){n_writes++;
    if(a>=SHA_M_MEM&&a<SHA_M_MEM+64){M[(a-SHA_M_MEM)/4]=v;if(busy&&HANG)busy=1<<30;}   // HANG: a circuit that locks up if written while busy
    else if(a>=SHA_H_MEM&&a<SHA_H_MEM+32){if(busy&&!HANG){fprintf(stderr,"wrote H while busy\n");exit(2);}H[(a-SHA_H_MEM)/4]=v;}
    else if(a==SHA_CONTINUE_REG||a==SHA_START_REG){if(busy&&!HANG){fprintf(stderr,"started while busy\n");exit(2);}memcpy(Mlatched,M,64);pending=a==SHA_CONTINUE_REG?1:2;busy=BUSYREADS;if(!busy)finish();}}
uint32_t REG_READ(uint32_t a){n_reads++;
    if(a==SHA_BUSY_REG){if(busy&&--busy==0)finish();return busy?1:0;}
    if(a>=SHA_H_MEM&&a<SHA_H_MEM+32){if(busy&&!HANG){fprintf(stderr,"read H while busy\n");exit(2);}return H[(a-SHA_H_MEM)/4];}
    return 0;}
// ---- stubs the mining loop links against
bool net_get_work(work_t *w){(void)w;return false;}uint32_t net_work_gen(void){return 0;}
void net_submit(const char*j,const char*e,uint32_t t,uint32_t n){(void)j;(void)e;(void)t;(void)n;}
static int fails;
#define CHECK(c,...) do{if(c){printf("ok   ");printf(__VA_ARGS__);printf("\n");}else{printf("FAIL ");printf(__VA_ARGS__);printf("\n");fails++;}}while(0)
// find every guess with top word <= lim between nonces a..a+n with each way, and compare with software
static void hunt(meth_t m,const uint8_t h[80],const sha_state *mid,uint32_t a,int n,uint32_t lim,const char *name){
    uint8_t s[32];int want=0,got=0,bad=0;uint32_t keep[8];
    for(int i=0;i<n;i++)if(sw_top(mid,h,a+i,s)<=lim)want++;
    sw_init(&s_sj,mid->h,h+64,0xffffffff);s_sj.lim=lim;
    hw_take(h);for(int i=0;i<n;){i+=scan(m,a+i,n-i,lim,keep,NULL);if(i>=n)break;
        sw_hash_nonce(mid,h+64,a+i,s);if(memcmp(s,keep,32))bad++;else got++;hw_take(h);i++;}
    // and everything the software guesser found must really be at or under lim
    int swf=0,swbad=0;for(int i=0;i<s_sj.nfound;i++){if(sw_top(mid,h,s_sj.found[i],s)<=lim)swf++;else swbad++;}
    // count what the software guesser should have found over the nonces it did
    int swwant=0;for(uint32_t k=0;k<s_sj.done;k++)if(sw_top(mid,h,0xffffffffu-k,s)<=lim)swwant++;
    CHECK(got==want&&!bad&&swbad==0&&swf==(swwant>8?8:swwant),"%-24s circuit found %d of %d, software guesser did %u guesses and found %d of %d",name,got,want,s_sj.done,swf,swwant);
}
int main(void){
    uint8_t h[80];hex2bin(GENESIS,h,80);sha_state mid;sha256_init(&mid);sha256_block(&mid,h);
    CHECK(check_sw(h,&mid),"software guesser matches software on 96 guesses");
    {int bad=0,tot=0;srand(7);for(int job=0;job<40;job++){uint8_t hh[80];for(int i=0;i<80;i++)hh[i]=rand();sha_state md;sha256_init(&md);sha256_block(&md,hh);
        uint32_t top0=rand()*65536u+rand(),rec[300];sw_init(&s_sj,md.h,hh+64,top0);s_sj.rec=rec;s_sj.nrec=0;s_sj.maxrec=300;s_sj.lim=0x01000000;
        while(s_sj.nrec<300)swf_run(&s_sj,1+rand()%9);s_sj.rec=NULL;uint8_t s[32];
        for(int i=0;i<300;i++){tot++;if(rec[i]!=sw_top(&md,hh,top0-i,s))bad++;}
        int want=0;for(int i=0;i<300&&want<8;i++)if(rec[i]<=0x01000000)want++;if(s_sj.nfound<want)bad++;}
     CHECK(!bad,"software guesser matches software on %d guesses from 40 random jobs",tot);}
    for(LATCH=1;LATCH>=0;LATCH--)for(BUSYREADS=0;BUSYREADS<=6;BUSYREADS+=3){
        printf("-- pretend circuit: %s, busy for %d reads\n",LATCH?"copies its words when a block starts":"reads its words at the end",BUSYREADS);
        bool f=check_pipe(P_FAST,h,&mid),a=check_pipe(P_OVA,h,&mid),b=check_pipe(P_OVAB,h,&mid),t=check_pipe(P_TIGHT,h,&mid),t2=check_pipe(P_TIGHT2,h,&mid);
        CHECK(f,"fast passes");
        if(LATCH||BUSYREADS==0){CHECK(a,"overlap passes");CHECK(b,"overlap+ passes");CHECK(t,"tight passes");CHECK(t2,"tight2 passes");}
        else{CHECK(!a,"overlap is caught and not used");CHECK(!b,"overlap+ is caught and not used");CHECK(!t,"tight is caught and not used");CHECK(!t2,"tight2 is caught and not used");}
        uint32_t lim=0x00400000;   // about 1 in 1000
        meth_t ms[11]={{P_FAST,0,0},{P_FAST,4,2},{P_FAST,-1,-1},{P_OVA,6,4},{P_OVAB,2,1},{P_OVAB,-1,-1},{P_TIGHT,0,0},{P_TIGHT,9,7},{P_TIGHT,-1,-1},{P_TIGHT2,0,0},{P_TIGHT2,13,11}};
        const char*nm[11]={"fast","fast 4/2","fast -1/-1","overlap 6/4","overlap+ 2/1","overlap+ -1/-1","tight","tight 9/7","tight -1/-1","tight2","tight2 13/11"};
        for(int i=0;i<11;i++){if(!LATCH&&BUSYREADS&&ms[i].pipe!=P_FAST)continue;hunt(ms[i],h,&mid,1000,20000,lim,nm[i]);}
        double r=miner_speed_test(300);
        CHECK(r>0,"speed test picks %s (%.0f H/s on this computer, which means nothing for the POOM)",miner_method(),r);
        CHECK(LATCH||BUSYREADS==0||s_m.pipe<=P_FAST,"a way that failed its check is never picked");
    }
    // a circuit that locks up when written while busy: the checks catch it and nothing hangs
    LATCH=1;BUSYREADS=3;HANG=1;
    {bool f=check_pipe(P_FAST,h,&mid),a=check_pipe(P_OVA,h,&mid),b=check_pipe(P_OVAB,h,&mid),t=check_pipe(P_TIGHT,h,&mid),t2=check_pipe(P_TIGHT2,h,&mid);
     CHECK(f&&!a&&!b&&!t&&!t2,"a circuit that locks up when written while busy: fast passes, overlap ways are caught, nothing hangs");}
    HANG=0;
    // a circuit that goes wrong while mining: the spot checks step back to a plainer way
    LATCH=0;BUSYREADS=3;s_m=(meth_t){P_TIGHT2,4,2};s_safe=(meth_t){P_FAST,0,0};s_bad=0;
    for(int i=0;i<3;i++)hw_wrong();
    CHECK(s_m.pipe==P_FAST&&!s_m.k1,"after 3 wrong answers it goes back to %s",miner_method());
    printf(fails?"\n%d FAILED\n":"\nall passed\n",fails);return fails!=0;
}

// Lucky Little Lottery: mining core. Plain C so it can be tested on a computer.
// Header rules follow the Stratum v1 conventions used by Public Pool and ckpool.
#include "mine.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// ---------------------------------------------------------------- SHA-256
static const uint32_t K[64] = {
 0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
 0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
 0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
 0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
 0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
 0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
 0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
 0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
static const uint32_t H0[8] = {0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};

#define ROR(x,n) (((x)>>(n))|((x)<<(32-(n))))
static inline uint32_t be32(const uint8_t *p){return (uint32_t)p[0]<<24|(uint32_t)p[1]<<16|(uint32_t)p[2]<<8|p[3];}
static inline void put32(uint8_t *p,uint32_t v){p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;}

void sha256_init(sha_state *s){memcpy(s->h,H0,32);}
void sha256_block(sha_state *s,const uint8_t blk[64]){
    uint32_t w[64],a,b,c,d,e,f,g,h,t1,t2;
    for(int i=0;i<16;i++)w[i]=be32(blk+i*4);
    for(int i=16;i<64;i++){uint32_t s0=ROR(w[i-15],7)^ROR(w[i-15],18)^(w[i-15]>>3),s1=ROR(w[i-2],17)^ROR(w[i-2],19)^(w[i-2]>>10);w[i]=w[i-16]+s0+w[i-7]+s1;}
    a=s->h[0];b=s->h[1];c=s->h[2];d=s->h[3];e=s->h[4];f=s->h[5];g=s->h[6];h=s->h[7];
    for(int i=0;i<64;i++){
        t1=h+(ROR(e,6)^ROR(e,11)^ROR(e,25))+((e&f)^(~e&g))+K[i]+w[i];
        t2=(ROR(a,2)^ROR(a,13)^ROR(a,22))+((a&b)^(a&c)^(b&c));
        h=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
    }
    s->h[0]+=a;s->h[1]+=b;s->h[2]+=c;s->h[3]+=d;s->h[4]+=e;s->h[5]+=f;s->h[6]+=g;s->h[7]+=h;
}
void sha256_out(const sha_state *s,uint8_t out[32]){for(int i=0;i<8;i++)put32(out+i*4,s->h[i]);}
void sha256(const uint8_t *data,size_t len,uint8_t out[32]){
    sha_state s;uint8_t blk[64];size_t i=0;sha256_init(&s);
    for(;i+64<=len;i+=64)sha256_block(&s,data+i);
    size_t r=len-i;memset(blk,0,64);memcpy(blk,data+i,r);blk[r]=0x80;
    if(r>=56){sha256_block(&s,blk);memset(blk,0,64);}
    uint64_t bits=(uint64_t)len*8;for(int k=0;k<8;k++)blk[63-k]=bits>>(8*k);
    sha256_block(&s,blk);sha256_out(&s,out);
}
void sha256d(const uint8_t *data,size_t len,uint8_t out[32]){uint8_t t[32];sha256(data,len,t);sha256(t,32,out);}

void sw_hash_nonce(const sha_state *mid,const uint8_t tail[12],uint32_t nonce,uint8_t out[32]){
    uint8_t blk[64];sha_state s=*mid;
    memcpy(blk,tail,12);blk[12]=nonce;blk[13]=nonce>>8;blk[14]=nonce>>16;blk[15]=nonce>>24;
    memset(blk+16,0,48);blk[16]=0x80;blk[62]=0x02;blk[63]=0x80;     // 640 bits
    sha256_block(&s,blk);
    uint8_t b2[64];sha256_out(&s,b2);memset(b2+32,0,32);b2[32]=0x80;b2[62]=0x01;b2[63]=0x00; // 256 bits
    sha256_init(&s);sha256_block(&s,b2);sha256_out(&s,out);
}

// ---------------------------------------------------------------- difficulty
#define TRUE_DIFF_ONE 2.695953529101131e67
double hash_diff(const uint8_t hash[32]){
    double n=0;for(int i=31;i>=0;i--)n=n*256.0+hash[i];
    return n==0?1e300:TRUE_DIFF_ONE/n;
}
double nbits_diff(uint32_t nbits){
    int e=nbits>>24;double m=nbits&0xffffff;if(m==0)return 0;
    double t=m;for(int i=0;i<e-3;i++)t*=256.0;for(int i=0;i<3-e;i++)t/=256.0;
    return TRUE_DIFF_ONE/t;
}

// ---------------------------------------------------------------- hex and jobs
static int hv(char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;}
int hex2bin(const char *hex,uint8_t *out,int max){
    int n=strlen(hex);if(n%2)return -1;if(n/2>max)return -1;
    for(int i=0;i<n/2;i++){int a=hv(hex[2*i]),b=hv(hex[2*i+1]);if(a<0||b<0)return -1;out[i]=a<<4|b;}
    return n/2;
}
void bin2hex(const uint8_t *in,int n,char *out){static const char d[]="0123456789abcdef";for(int i=0;i<n;i++){out[2*i]=d[in[i]>>4];out[2*i+1]=d[in[i]&15];}out[2*n]=0;}
static bool hex32(const char *s,uint32_t *v){if(!s||!*s||strlen(s)>8)return false;uint32_t r=0;for(const char*p=s;*p;p++){int x=hv(*p);if(x<0)return false;r=r<<4|x;}*v=r;return true;}

bool job_from_notify(job_t *j,const char *id,const char *prevhash,const char *cb1,const char *cb2,
                     const char **branches,int nbr,const char *version,const char *nbits,const char *ntime,bool clean){
    memset(j,0,sizeof *j);
    if(!prevhash||!cb1||!cb2||!version||!nbits||!ntime||(nbr>0&&!branches))return false;
    if(!id||strlen(id)>=sizeof j->id)return false;strcpy(j->id,id);
    uint8_t p[32];if(hex2bin(prevhash,p,32)!=32)return false;
    for(int i=0;i<32;i+=4){j->prev[i]=p[i+3];j->prev[i+1]=p[i+2];j->prev[i+2]=p[i+1];j->prev[i+3]=p[i];} // notify sends it word-swapped
    if((j->cb1n=hex2bin(cb1,j->cb1,MAX_CB))<0)return false;
    if((j->cb2n=hex2bin(cb2,j->cb2,MAX_CB))<0)return false;
    if(nbr>MAX_BRANCH)return false;j->nbr=nbr;
    for(int i=0;i<nbr;i++)if(hex2bin(branches[i],j->br[i],32)!=32)return false;
    if(!hex32(version,&j->version)||!hex32(nbits,&j->nbits)||!hex32(ntime,&j->ntime))return false;
    j->clean=clean;return true;
}
static void le32(uint8_t *p,uint32_t v){p[0]=v;p[1]=v>>8;p[2]=v>>16;p[3]=v>>24;}
void job_header(const job_t *j,const uint8_t *en1,int en1n,const uint8_t *en2,int en2n,uint8_t hdr[80]){
    static uint8_t cb[MAX_CB*2+64];int n=0;
    memcpy(cb+n,j->cb1,j->cb1n);n+=j->cb1n;memcpy(cb+n,en1,en1n);n+=en1n;memcpy(cb+n,en2,en2n);n+=en2n;memcpy(cb+n,j->cb2,j->cb2n);n+=j->cb2n;
    uint8_t both[64];sha256d(cb,n,both);
    for(int i=0;i<j->nbr;i++){memcpy(both+32,j->br[i],32);sha256d(both,64,both);}
    le32(hdr,j->version);memcpy(hdr+4,j->prev,32);memcpy(hdr+36,both,32);
    le32(hdr+68,j->ntime);le32(hdr+72,j->nbits);le32(hdr+76,0);
}

// ---------------------------------------------------------------- addresses
static const char *B32="qpzry9x8gf2tvdw0s3jn54khce6mua7l";
static uint32_t polymod(const uint8_t *v,int n){
    static const uint32_t G[5]={0x3b6a57b2,0x26508e6d,0x1ea119fa,0x3d4233dd,0x2a1462b3};uint32_t c=1;
    for(int i=0;i<n;i++){uint32_t t=c>>25;c=((c&0x1ffffff)<<5)^v[i];for(int k=0;k<5;k++)if(t>>k&1)c^=G[k];}
    return c;
}
bool addr_ok_bech32(const char *a){
    int n=strlen(a);if(n<14||n>90||strncmp(a,"bc1",3))return false;
    uint8_t v[100];int m=0;v[m++]=3;v[m++]=3;v[m++]=0;v[m++]=2;v[m++]=3;   // "bc" expanded
    int dn=n-3;uint8_t d[90];
    for(int i=0;i<dn;i++){const char*p=strchr(B32,a[3+i]);if(!p||!a[3+i])return false;d[i]=p-B32;v[m++]=d[i];}
    int ver=d[0];uint32_t want=ver==0?1:0x2bc830a3;
    if(polymod(v,m)!=want)return false;
    // 5-bit groups to bytes, then check the program length
    int bits=0,acc=0,pl=0;for(int i=1;i<dn-6;i++){acc=acc<<5|d[i];bits+=5;while(bits>=8){bits-=8;pl++;}}
    if(bits>=5||(acc&((1<<bits)-1)))return false;
    if(ver==0)return pl==20||pl==32;
    if(ver==1)return pl==32;
    return false;
}
bool addr_ok_base58(const char *a){
    static const char *A="123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
    int n=strlen(a);if(n<26||n>35)return false;
    uint8_t b[25];memset(b,0,25);
    for(int i=0;i<n;i++){const char*p=strchr(A,a[i]);if(!p||!a[i])return false;int c=p-A;
        for(int k=24;k>=0;k--){c+=b[k]*58;b[k]=c&255;c>>=8;}if(c)return false;}
    if(!((a[0]=='1'&&b[0]==0x00)||(a[0]=='3'&&b[0]==0x05)))return false;
    uint8_t h[32];sha256d(b,21,h);return memcmp(h,b+21,4)==0;
}

#include "../main/mine.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int fails=0;
#define CHECK(c,msg) do{if(c)printf("ok   %s\n",msg);else{printf("FAIL %s\n",msg);fails++;}}while(0)
int main(int argc,char**argv){
  if(argc>1){ // job mode: read notify fields + extranonces + nonce from args, print header hex and diff
    // args: id prev cb1 cb2 nbr br... version nbits ntime en1 en2 nonce
    int k=1;const char*id=argv[k++],*prev=argv[k++],*cb1=argv[k++],*cb2=argv[k++];int nbr=atoi(argv[k++]);const char*br[24];for(int i=0;i<nbr;i++)br[i]=argv[k++];
    const char*ver=argv[k++],*bits=argv[k++],*nt=argv[k++],*e1=argv[k++],*e2=argv[k++];uint32_t nonce=strtoul(argv[k++],0,16);
    job_t j;if(!job_from_notify(&j,id,prev,cb1,cb2,br,nbr,ver,bits,nt,true)){printf("bad job\n");return 1;}
    uint8_t en1[16],en2[16];int n1=hex2bin(e1,en1,16),n2=hex2bin(e2,en2,16);uint8_t h[80];job_header(&j,en1,n1,en2,n2,h);
    h[76]=nonce;h[77]=nonce>>8;h[78]=nonce>>16;h[79]=nonce>>24;
    // hash it two ways: plain double SHA and the midstate path the miner uses
    uint8_t a[32],b[32];sha256d(h,80,a);sha_state m;sha256_init(&m);sha256_block(&m,h);sw_hash_nonce(&m,h+64,nonce,b);
    char hx[161];bin2hex(h,80,hx);printf("%s %.10g %s\n",hx,hash_diff(a),memcmp(a,b,32)?"MIDSTATE_MISMATCH":"same");return 0;}
  uint8_t o[32];char hx[65];
  sha256((const uint8_t*)"abc",3,o);bin2hex(o,32,hx);CHECK(!strcmp(hx,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"),"sha256 abc");
  const char*l="abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";sha256((const uint8_t*)l,strlen(l),o);bin2hex(o,32,hx);
  CHECK(!strcmp(hx,"248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"),"sha256 two blocks");
  // genesis block header
  const char*g="0100000000000000000000000000000000000000000000000000000000000000000000003ba3edfd7a7b12b27ac72c3e67768f617fc81bc3888a51323a9fb8aa4b1e5e4a29ab5f49ffff001d1dac2b7c";
  uint8_t h[80];hex2bin(g,h,80);sha256d(h,80,o);uint8_t r[32];for(int i=0;i<32;i++)r[i]=o[31-i];bin2hex(r,32,hx);
  CHECK(!strcmp(hx,"000000000019d6689c085ae165831e934ff763ae46a2a6c172b3f1b60a8ce26f"),"genesis block hash");
  sha_state m;sha256_init(&m);sha256_block(&m,h);uint32_t nonce=h[76]|h[77]<<8|h[78]<<16|(uint32_t)h[79]<<24;uint8_t o2[32];sw_hash_nonce(&m,h+64,nonce,o2);
  CHECK(!memcmp(o,o2,32),"midstate path matches on genesis");
  double d=hash_diff(o);printf("     genesis share difficulty %.2f\n",d);CHECK(d>2536&&d<2537,"genesis difficulty about 2536.4");
  CHECK(nbits_diff(0x1d00ffff)>0.9999&&nbits_diff(0x1d00ffff)<1.0001,"nbits 1d00ffff is difficulty 1");
  // addresses
  CHECK(addr_ok_bech32("bc1qar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdq"),"real bc1q accepted");
  CHECK(addr_ok_bech32("bc1q99n3pu025yyu0jlywpmwzalyhm36tg5u37w20d"),"real bc1q (pool donation) accepted");
  CHECK(!addr_ok_bech32("bc1qar0srrr7xfkvy5l643lydnw9re59gtzzwf5mdp"),"bc1q with one letter changed rejected");
  CHECK(addr_ok_bech32("bc1p0xlxvlhemja6c4dqv22uapctqupfhlxm9h8z3k2e72q4k9hcz7vqzk5jj0"),"BIP350 Taproot example accepted");
  CHECK(!addr_ok_bech32("bc1p0xlxvlhemja6c4dqv22uapctqupfhlxm9h8z3k2e72q4k9hcz7vqzk5jj1"),"Taproot with one letter changed rejected");
  CHECK(addr_ok_base58("1A1zP1eP5QGefi2DMPTfTL5SLmv7DivfNa"),"genesis 1... address accepted");
  CHECK(!addr_ok_base58("1A1zP1eP5QGefi2DMPTfTL5SLmv7DivfNb"),"1... with one letter changed rejected");
  CHECK(addr_ok_base58("3J98t1WpEZ73CNmQviecrnyiWrnqRhWNLy"),"BIP16 3... example accepted");
  CHECK(!addr_ok_base58("3J98t1WpEZ73CNmQviecrnyiWrnqRhWNLz"),"3... with one letter changed rejected");
  printf(fails?"%d FAILED\n":"all passed\n",fails);return fails;
}

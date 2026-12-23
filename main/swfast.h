// Made by gen_swfast.py. Do not edit by hand.
#define SWF_NSEG 120
#define S1(x) (ROR(x,6)^ROR(x,11)^ROR(x,25))
#define S0(x) (ROR(x,2)^ROR(x,13)^ROR(x,22))
#define S0x(x) (ROR(x,7)^ROR(x,18)^((x)>>3))
#define S1x(x) (ROR(x,17)^ROR(x,19)^((x)>>10))
#define CH(e,f,g) ((g)^((e)&((f)^(g))))
#define MAJ(a,b,c) (((a)&(b))|((c)&((a)|(b))))
static inline int swf_c1(int i){return i<=17&&i!=3;}
// runs n pieces (one round each; the last piece of a guess is 3 rounds) of the next guesses, carrying on where it stopped last time
static void IRAM_ATTR __attribute__((noinline)) swf_run(swj_t *restrict j,int n){
    uint32_t v0,v1,v2,v3,v4,v5,v6,v7,bc;   // bc: b xor c, carried from round to round (it is the last round's a xor b)
    static const void *const T[SWF_NSEG] DRAM_ATTR={&&e0,&&e1,&&e2,&&e3,&&e4,&&e5,&&e6,&&e7,&&e8,&&e9,&&e10,&&e11,&&e12,&&e13,&&e14,&&e15,&&e16,&&e17,&&e18,&&e19,&&e20,&&e21,&&e22,&&e23,&&e24,&&e25,&&e26,&&e27,&&e28,&&e29,&&e30,&&e31,&&e32,&&e33,&&e34,&&e35,&&e36,&&e37,&&e38,&&e39,&&e40,&&e41,&&e42,&&e43,&&e44,&&e45,&&e46,&&e47,&&e48,&&e49,&&e50,&&e51,&&e52,&&e53,&&e54,&&e55,&&e56,&&e57,&&e58,&&e59,&&e60,&&e61,&&e62,&&e63,&&e64,&&e65,&&e66,&&e67,&&e68,&&e69,&&e70,&&e71,&&e72,&&e73,&&e74,&&e75,&&e76,&&e77,&&e78,&&e79,&&e80,&&e81,&&e82,&&e83,&&e84,&&e85,&&e86,&&e87,&&e88,&&e89,&&e90,&&e91,&&e92,&&e93,&&e94,&&e95,&&e96,&&e97,&&e98,&&e99,&&e100,&&e101,&&e102,&&e103,&&e104,&&e105,&&e106,&&e107,&&e108,&&e109,&&e110,&&e111,&&e112,&&e113,&&e114,&&e115,&&e116,&&e117,&&e118,&&e119};
    goto *T[j->seg];
e0:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b0:
    {uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0xe9b5dba5u+j->w1[3]);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=1;return;}
    goto b1;
e1:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b1:
    {uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+j->kw1[4];uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=2;return;}
    goto b2;
e2:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b2:
    {uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+j->kw1[5];uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=3;return;}
    goto b3;
e3:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b3:
    {uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+j->kw1[6];uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=4;return;}
    goto b4;
e4:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b4:
    {uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+j->kw1[7];uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=5;return;}
    goto b5;
e5:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b5:
    {uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+j->kw1[8];uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=6;return;}
    goto b6;
e6:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b6:
    {uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+j->kw1[9];uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=7;return;}
    goto b7;
e7:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b7:
    {uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+j->kw1[10];uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=8;return;}
    goto b8;
e8:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b8:
    {uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+j->kw1[11];uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=9;return;}
    goto b9;
e9:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b9:
    {uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+j->kw1[12];uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=10;return;}
    goto b10;
e10:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b10:
    {uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+j->kw1[13];uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=11;return;}
    goto b11;
e11:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b11:
    {uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+j->kw1[14];uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=12;return;}
    goto b12;
e12:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b12:
    {uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+j->kw1[15];uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=13;return;}
    goto b13;
e13:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b13:
    {uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+j->kw1[16];uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=14;return;}
    goto b14;
e14:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b14:
    {uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+j->kw1[17];uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=15;return;}
    goto b15;
e15:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b15:
    {uint32_t x18=S0x(j->w1[3]);j->w1[18]=j->cp1[18]+x18;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(j->kcp1[18]+x18);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=16;return;}
    goto b16;
e16:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b16:
    {uint32_t x19=j->w1[3];j->w1[19]=j->cp1[19]+x19;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(j->kcp1[19]+x19);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=17;return;}
    goto b17;
e17:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b17:
    {uint32_t x20=S1x(j->w1[18]);j->w1[20]=j->cp1[20]+x20;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(j->kcp1[20]+x20);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=18;return;}
    goto b18;
e18:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b18:
    {uint32_t x21=S1x(j->w1[19]);j->w1[21]=j->cp1[21]+x21;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(j->kcp1[21]+x21);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=19;return;}
    goto b19;
e19:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b19:
    {uint32_t x22=S1x(j->w1[20]);j->w1[22]=j->cp1[22]+x22;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(j->kcp1[22]+x22);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=20;return;}
    goto b20;
e20:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b20:
    {uint32_t x23=S1x(j->w1[21]);j->w1[23]=j->cp1[23]+x23;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(j->kcp1[23]+x23);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=21;return;}
    goto b21;
e21:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b21:
    {uint32_t x24=S1x(j->w1[22]);j->w1[24]=j->cp1[24]+x24;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(j->kcp1[24]+x24);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=22;return;}
    goto b22;
e22:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b22:
    {uint32_t x25=S1x(j->w1[23])+j->w1[18];j->w1[25]=j->cp1[25]+x25;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(j->kcp1[25]+x25);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=23;return;}
    goto b23;
e23:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b23:
    {uint32_t x26=S1x(j->w1[24])+j->w1[19];j->w1[26]=j->cp1[26]+x26;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(j->kcp1[26]+x26);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=24;return;}
    goto b24;
e24:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b24:
    {uint32_t x27=S1x(j->w1[25])+j->w1[20];j->w1[27]=j->cp1[27]+x27;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(j->kcp1[27]+x27);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=25;return;}
    goto b25;
e25:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b25:
    {uint32_t x28=S1x(j->w1[26])+j->w1[21];j->w1[28]=j->cp1[28]+x28;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(j->kcp1[28]+x28);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=26;return;}
    goto b26;
e26:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b26:
    {uint32_t x29=S1x(j->w1[27])+j->w1[22];j->w1[29]=j->cp1[29]+x29;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(j->kcp1[29]+x29);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=27;return;}
    goto b27;
e27:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b27:
    {uint32_t x30=S1x(j->w1[28])+j->w1[23];j->w1[30]=j->cp1[30]+x30;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(j->kcp1[30]+x30);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=28;return;}
    goto b28;
e28:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b28:
    {uint32_t x31=S1x(j->w1[29])+j->w1[24];j->w1[31]=j->cp1[31]+x31;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(j->kcp1[31]+x31);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=29;return;}
    goto b29;
e29:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b29:
    {uint32_t x32=S1x(j->w1[30])+j->w1[25];j->w1[32]=j->cp1[32]+x32;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(j->kcp1[32]+x32);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=30;return;}
    goto b30;
e30:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b30:
    {uint32_t x33=S1x(j->w1[31])+j->w1[26]+S0x(j->w1[18]);j->w1[33]=j->cp1[33]+x33;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(j->kcp1[33]+x33);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=31;return;}
    goto b31;
e31:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b31:
    {uint32_t x34=S1x(j->w1[32])+j->w1[27]+S0x(j->w1[19])+j->w1[18];j->w1[34]=j->cp1[34]+x34;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(j->kcp1[34]+x34);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=32;return;}
    goto b32;
e32:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b32:
    {uint32_t x35=S1x(j->w1[33])+j->w1[28]+S0x(j->w1[20])+j->w1[19];j->w1[35]=j->cp1[35]+x35;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(j->kcp1[35]+x35);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=33;return;}
    goto b33;
e33:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b33:
    {uint32_t x36=S1x(j->w1[34])+j->w1[29]+S0x(j->w1[21])+j->w1[20];j->w1[36]=j->cp1[36]+x36;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(j->kcp1[36]+x36);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=34;return;}
    goto b34;
e34:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b34:
    {uint32_t x37=S1x(j->w1[35])+j->w1[30]+S0x(j->w1[22])+j->w1[21];j->w1[37]=j->cp1[37]+x37;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(j->kcp1[37]+x37);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=35;return;}
    goto b35;
e35:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b35:
    {uint32_t x38=S1x(j->w1[36])+j->w1[31]+S0x(j->w1[23])+j->w1[22];j->w1[38]=j->cp1[38]+x38;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(j->kcp1[38]+x38);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=36;return;}
    goto b36;
e36:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b36:
    {uint32_t x39=S1x(j->w1[37])+j->w1[32]+S0x(j->w1[24])+j->w1[23];j->w1[39]=j->cp1[39]+x39;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(j->kcp1[39]+x39);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=37;return;}
    goto b37;
e37:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b37:
    {uint32_t x40=S1x(j->w1[38])+j->w1[33]+S0x(j->w1[25])+j->w1[24];j->w1[40]=j->cp1[40]+x40;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(j->kcp1[40]+x40);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=38;return;}
    goto b38;
e38:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b38:
    {uint32_t x41=S1x(j->w1[39])+j->w1[34]+S0x(j->w1[26])+j->w1[25];j->w1[41]=j->cp1[41]+x41;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(j->kcp1[41]+x41);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=39;return;}
    goto b39;
e39:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b39:
    {uint32_t x42=S1x(j->w1[40])+j->w1[35]+S0x(j->w1[27])+j->w1[26];j->w1[42]=j->cp1[42]+x42;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(j->kcp1[42]+x42);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=40;return;}
    goto b40;
e40:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b40:
    {uint32_t x43=S1x(j->w1[41])+j->w1[36]+S0x(j->w1[28])+j->w1[27];j->w1[43]=j->cp1[43]+x43;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(j->kcp1[43]+x43);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=41;return;}
    goto b41;
e41:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b41:
    {uint32_t x44=S1x(j->w1[42])+j->w1[37]+S0x(j->w1[29])+j->w1[28];j->w1[44]=j->cp1[44]+x44;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(j->kcp1[44]+x44);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=42;return;}
    goto b42;
e42:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b42:
    {uint32_t x45=S1x(j->w1[43])+j->w1[38]+S0x(j->w1[30])+j->w1[29];j->w1[45]=j->cp1[45]+x45;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(j->kcp1[45]+x45);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=43;return;}
    goto b43;
e43:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b43:
    {uint32_t x46=S1x(j->w1[44])+j->w1[39]+S0x(j->w1[31])+j->w1[30];j->w1[46]=j->cp1[46]+x46;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(j->kcp1[46]+x46);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=44;return;}
    goto b44;
e44:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b44:
    {uint32_t x47=S1x(j->w1[45])+j->w1[40]+S0x(j->w1[32])+j->w1[31];j->w1[47]=j->cp1[47]+x47;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(j->kcp1[47]+x47);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=45;return;}
    goto b45;
e45:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b45:
    {uint32_t x48=S1x(j->w1[46])+j->w1[41]+S0x(j->w1[33])+j->w1[32];j->w1[48]=j->cp1[48]+x48;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(j->kcp1[48]+x48);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=46;return;}
    goto b46;
e46:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b46:
    {uint32_t x49=S1x(j->w1[47])+j->w1[42]+S0x(j->w1[34])+j->w1[33];j->w1[49]=j->cp1[49]+x49;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(j->kcp1[49]+x49);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=47;return;}
    goto b47;
e47:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b47:
    {uint32_t x50=S1x(j->w1[48])+j->w1[43]+S0x(j->w1[35])+j->w1[34];j->w1[50]=j->cp1[50]+x50;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(j->kcp1[50]+x50);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=48;return;}
    goto b48;
e48:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b48:
    {uint32_t x51=S1x(j->w1[49])+j->w1[44]+S0x(j->w1[36])+j->w1[35];j->w1[51]=j->cp1[51]+x51;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(j->kcp1[51]+x51);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=49;return;}
    goto b49;
e49:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b49:
    {uint32_t x52=S1x(j->w1[50])+j->w1[45]+S0x(j->w1[37])+j->w1[36];j->w1[52]=j->cp1[52]+x52;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(j->kcp1[52]+x52);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=50;return;}
    goto b50;
e50:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b50:
    {uint32_t x53=S1x(j->w1[51])+j->w1[46]+S0x(j->w1[38])+j->w1[37];j->w1[53]=j->cp1[53]+x53;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(j->kcp1[53]+x53);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=51;return;}
    goto b51;
e51:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b51:
    {uint32_t x54=S1x(j->w1[52])+j->w1[47]+S0x(j->w1[39])+j->w1[38];j->w1[54]=j->cp1[54]+x54;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(j->kcp1[54]+x54);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=52;return;}
    goto b52;
e52:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b52:
    {uint32_t x55=S1x(j->w1[53])+j->w1[48]+S0x(j->w1[40])+j->w1[39];j->w1[55]=j->cp1[55]+x55;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(j->kcp1[55]+x55);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=53;return;}
    goto b53;
e53:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b53:
    {uint32_t x56=S1x(j->w1[54])+j->w1[49]+S0x(j->w1[41])+j->w1[40];j->w1[56]=j->cp1[56]+x56;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(j->kcp1[56]+x56);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=54;return;}
    goto b54;
e54:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b54:
    {uint32_t x57=S1x(j->w1[55])+j->w1[50]+S0x(j->w1[42])+j->w1[41];j->w1[57]=j->cp1[57]+x57;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(j->kcp1[57]+x57);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=55;return;}
    goto b55;
e55:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b55:
    {uint32_t x58=S1x(j->w1[56])+j->w1[51]+S0x(j->w1[43])+j->w1[42];j->w1[58]=j->cp1[58]+x58;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(j->kcp1[58]+x58);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=56;return;}
    goto b56;
e56:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b56:
    {uint32_t x59=S1x(j->w1[57])+j->w1[52]+S0x(j->w1[44])+j->w1[43];j->w1[59]=j->cp1[59]+x59;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(j->kcp1[59]+x59);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=57;return;}
    goto b57;
e57:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b57:
    {uint32_t x60=S1x(j->w1[58])+j->w1[53]+S0x(j->w1[45])+j->w1[44];j->w1[60]=j->cp1[60]+x60;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(j->kcp1[60]+x60);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=58;return;}
    goto b58;
e58:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b58:
    {uint32_t x61=S1x(j->w1[59])+j->w1[54]+S0x(j->w1[46])+j->w1[45];j->w1[61]=j->cp1[61]+x61;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(j->kcp1[61]+x61);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=59;return;}
    goto b59;
e59:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b59:
    {uint32_t x62=S1x(j->w1[60])+j->w1[55]+S0x(j->w1[47])+j->w1[46];uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(j->kcp1[62]+x62);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=60;return;}
    goto b60;
e60:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b60:
    {uint32_t x63=S1x(j->w1[61])+j->w1[56]+S0x(j->w1[48])+j->w1[47];uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(j->kcp1[63]+x63);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    j->w2[0]=j->mid[0]+v3;j->w2[1]=j->mid[1]+v4;j->w2[2]=j->mid[2]+v5;j->w2[3]=j->mid[3]+v6;j->w2[4]=j->mid[4]+v7;j->w2[5]=j->mid[5]+v0;j->w2[6]=j->mid[6]+v1;j->w2[7]=j->mid[7]+v2;
    v0=0x6a09e667u;v1=0xbb67ae85u;v2=0x3c6ef372u;v3=0xa54ff53au;v4=0x510e527fu;v5=0x9b05688cu;v6=0x1f83d9abu;v7=0x5be0cd19u;bc=0x87095df7u;
    {uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0x428a2f98u+j->w2[0]);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=62;return;}
    goto b62;
e61:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
    {uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0x428a2f98u+j->w2[0]);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=62;return;}
    goto b62;
e62:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b62:
    {uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0x71374491u+j->w2[1]);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=63;return;}
    goto b63;
e63:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b63:
    {uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0xb5c0fbcfu+j->w2[2]);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=64;return;}
    goto b64;
e64:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b64:
    {uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0xe9b5dba5u+j->w2[3]);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=65;return;}
    goto b65;
e65:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b65:
    {uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0x3956c25bu+j->w2[4]);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=66;return;}
    goto b66;
e66:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b66:
    {uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(0x59f111f1u+j->w2[5]);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=67;return;}
    goto b67;
e67:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b67:
    {uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(0x923f82a4u+j->w2[6]);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=68;return;}
    goto b68;
e68:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b68:
    {uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(0xab1c5ed5u+j->w2[7]);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=69;return;}
    goto b69;
e69:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b69:
    {uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+0x5807aa98u;uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=70;return;}
    goto b70;
e70:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b70:
    {uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+0x12835b01u;uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=71;return;}
    goto b71;
e71:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b71:
    {uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+0x243185beu;uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=72;return;}
    goto b72;
e72:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b72:
    {uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+0x550c7dc3u;uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=73;return;}
    goto b73;
e73:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b73:
    {uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+0x72be5d74u;uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=74;return;}
    goto b74;
e74:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b74:
    {uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+0x80deb1feu;uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=75;return;}
    goto b75;
e75:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b75:
    {uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+0x9bdc06a7u;uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=76;return;}
    goto b76;
e76:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b76:
    {uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+0xc19bf274u;uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=77;return;}
    goto b77;
e77:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b77:
    {uint32_t x16=S0x(j->w2[1])+j->w2[0];j->w2[16]=0x00000000u+x16;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0xe49b69c1u+x16);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=78;return;}
    goto b78;
e78:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b78:
    {uint32_t x17=S0x(j->w2[2])+j->w2[1];j->w2[17]=0x00a00000u+x17;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0xf05e4786u+x17);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=79;return;}
    goto b79;
e79:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b79:
    {uint32_t x18=S1x(j->w2[16])+S0x(j->w2[3])+j->w2[2];j->w2[18]=0x00000000u+x18;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0x0fc19dc6u+x18);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=80;return;}
    goto b80;
e80:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b80:
    {uint32_t x19=S1x(j->w2[17])+S0x(j->w2[4])+j->w2[3];j->w2[19]=0x00000000u+x19;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0x240ca1ccu+x19);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=81;return;}
    goto b81;
e81:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b81:
    {uint32_t x20=S1x(j->w2[18])+S0x(j->w2[5])+j->w2[4];j->w2[20]=0x00000000u+x20;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0x2de92c6fu+x20);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=82;return;}
    goto b82;
e82:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b82:
    {uint32_t x21=S1x(j->w2[19])+S0x(j->w2[6])+j->w2[5];j->w2[21]=0x00000000u+x21;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(0x4a7484aau+x21);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=83;return;}
    goto b83;
e83:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b83:
    {uint32_t x22=S1x(j->w2[20])+S0x(j->w2[7])+j->w2[6];j->w2[22]=0x00000100u+x22;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(0x5cb0aadcu+x22);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=84;return;}
    goto b84;
e84:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b84:
    {uint32_t x23=S1x(j->w2[21])+j->w2[16]+j->w2[7];j->w2[23]=0x11002000u+x23;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(0x87f9a8dau+x23);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=85;return;}
    goto b85;
e85:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b85:
    {uint32_t x24=S1x(j->w2[22])+j->w2[17];j->w2[24]=0x80000000u+x24;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0x183e5152u+x24);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=86;return;}
    goto b86;
e86:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b86:
    {uint32_t x25=S1x(j->w2[23])+j->w2[18];j->w2[25]=0x00000000u+x25;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0xa831c66du+x25);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=87;return;}
    goto b87;
e87:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b87:
    {uint32_t x26=S1x(j->w2[24])+j->w2[19];j->w2[26]=0x00000000u+x26;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0xb00327c8u+x26);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=88;return;}
    goto b88;
e88:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b88:
    {uint32_t x27=S1x(j->w2[25])+j->w2[20];j->w2[27]=0x00000000u+x27;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0xbf597fc7u+x27);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=89;return;}
    goto b89;
e89:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b89:
    {uint32_t x28=S1x(j->w2[26])+j->w2[21];j->w2[28]=0x00000000u+x28;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0xc6e00bf3u+x28);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=90;return;}
    goto b90;
e90:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b90:
    {uint32_t x29=S1x(j->w2[27])+j->w2[22];j->w2[29]=0x00000000u+x29;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(0xd5a79147u+x29);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=91;return;}
    goto b91;
e91:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b91:
    {uint32_t x30=S1x(j->w2[28])+j->w2[23];j->w2[30]=0x00400022u+x30;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(0x070a6373u+x30);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=92;return;}
    goto b92;
e92:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b92:
    {uint32_t x31=S1x(j->w2[29])+j->w2[24]+S0x(j->w2[16]);j->w2[31]=0x00000100u+x31;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(0x14292a67u+x31);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=93;return;}
    goto b93;
e93:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b93:
    {uint32_t x32=S1x(j->w2[30])+j->w2[25]+S0x(j->w2[17])+j->w2[16];j->w2[32]=0x00000000u+x32;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0x27b70a85u+x32);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=94;return;}
    goto b94;
e94:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b94:
    {uint32_t x33=S1x(j->w2[31])+j->w2[26]+S0x(j->w2[18])+j->w2[17];j->w2[33]=0x00000000u+x33;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0x2e1b2138u+x33);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=95;return;}
    goto b95;
e95:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b95:
    {uint32_t x34=S1x(j->w2[32])+j->w2[27]+S0x(j->w2[19])+j->w2[18];j->w2[34]=0x00000000u+x34;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0x4d2c6dfcu+x34);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=96;return;}
    goto b96;
e96:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b96:
    {uint32_t x35=S1x(j->w2[33])+j->w2[28]+S0x(j->w2[20])+j->w2[19];j->w2[35]=0x00000000u+x35;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0x53380d13u+x35);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=97;return;}
    goto b97;
e97:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b97:
    {uint32_t x36=S1x(j->w2[34])+j->w2[29]+S0x(j->w2[21])+j->w2[20];j->w2[36]=0x00000000u+x36;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0x650a7354u+x36);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=98;return;}
    goto b98;
e98:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b98:
    {uint32_t x37=S1x(j->w2[35])+j->w2[30]+S0x(j->w2[22])+j->w2[21];j->w2[37]=0x00000000u+x37;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(0x766a0abbu+x37);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=99;return;}
    goto b99;
e99:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b99:
    {uint32_t x38=S1x(j->w2[36])+j->w2[31]+S0x(j->w2[23])+j->w2[22];j->w2[38]=0x00000000u+x38;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(0x81c2c92eu+x38);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=100;return;}
    goto b100;
e100:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b100:
    {uint32_t x39=S1x(j->w2[37])+j->w2[32]+S0x(j->w2[24])+j->w2[23];j->w2[39]=0x00000000u+x39;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(0x92722c85u+x39);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=101;return;}
    goto b101;
e101:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b101:
    {uint32_t x40=S1x(j->w2[38])+j->w2[33]+S0x(j->w2[25])+j->w2[24];j->w2[40]=0x00000000u+x40;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0xa2bfe8a1u+x40);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=102;return;}
    goto b102;
e102:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b102:
    {uint32_t x41=S1x(j->w2[39])+j->w2[34]+S0x(j->w2[26])+j->w2[25];j->w2[41]=0x00000000u+x41;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0xa81a664bu+x41);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=103;return;}
    goto b103;
e103:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b103:
    {uint32_t x42=S1x(j->w2[40])+j->w2[35]+S0x(j->w2[27])+j->w2[26];j->w2[42]=0x00000000u+x42;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0xc24b8b70u+x42);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=104;return;}
    goto b104;
e104:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b104:
    {uint32_t x43=S1x(j->w2[41])+j->w2[36]+S0x(j->w2[28])+j->w2[27];j->w2[43]=0x00000000u+x43;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0xc76c51a3u+x43);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=105;return;}
    goto b105;
e105:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b105:
    {uint32_t x44=S1x(j->w2[42])+j->w2[37]+S0x(j->w2[29])+j->w2[28];j->w2[44]=0x00000000u+x44;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0xd192e819u+x44);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=106;return;}
    goto b106;
e106:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b106:
    {uint32_t x45=S1x(j->w2[43])+j->w2[38]+S0x(j->w2[30])+j->w2[29];j->w2[45]=0x00000000u+x45;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(0xd6990624u+x45);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=107;return;}
    goto b107;
e107:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b107:
    {uint32_t x46=S1x(j->w2[44])+j->w2[39]+S0x(j->w2[31])+j->w2[30];j->w2[46]=0x00000000u+x46;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(0xf40e3585u+x46);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=108;return;}
    goto b108;
e108:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b108:
    {uint32_t x47=S1x(j->w2[45])+j->w2[40]+S0x(j->w2[32])+j->w2[31];j->w2[47]=0x00000000u+x47;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(0x106aa070u+x47);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=109;return;}
    goto b109;
e109:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b109:
    {uint32_t x48=S1x(j->w2[46])+j->w2[41]+S0x(j->w2[33])+j->w2[32];j->w2[48]=0x00000000u+x48;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0x19a4c116u+x48);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=110;return;}
    goto b110;
e110:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b110:
    {uint32_t x49=S1x(j->w2[47])+j->w2[42]+S0x(j->w2[34])+j->w2[33];j->w2[49]=0x00000000u+x49;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0x1e376c08u+x49);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=111;return;}
    goto b111;
e111:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b111:
    {uint32_t x50=S1x(j->w2[48])+j->w2[43]+S0x(j->w2[35])+j->w2[34];j->w2[50]=0x00000000u+x50;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0x2748774cu+x50);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v5;j->st[1]=v6;j->st[2]=v7;j->st[3]=v0;j->st[4]=v1;j->st[5]=v2;j->st[6]=v3;j->st[7]=v4;j->seg=112;return;}
    goto b112;
e112:
    v5=j->st[0];v6=j->st[1];v7=j->st[2];v0=j->st[3];v1=j->st[4];v2=j->st[5];v3=j->st[6];v4=j->st[7];bc=v6^v7;
b112:
    {uint32_t x51=S1x(j->w2[49])+j->w2[44]+S0x(j->w2[36])+j->w2[35];j->w2[51]=0x00000000u+x51;uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0x34b0bcb5u+x51);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v4;j->st[1]=v5;j->st[2]=v6;j->st[3]=v7;j->st[4]=v0;j->st[5]=v1;j->st[6]=v2;j->st[7]=v3;j->seg=113;return;}
    goto b113;
e113:
    v4=j->st[0];v5=j->st[1];v6=j->st[2];v7=j->st[3];v0=j->st[4];v1=j->st[5];v2=j->st[6];v3=j->st[7];bc=v5^v6;
b113:
    {uint32_t x52=S1x(j->w2[50])+j->w2[45]+S0x(j->w2[37])+j->w2[36];j->w2[52]=0x00000000u+x52;uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0x391c0cb3u+x52);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v3;j->st[1]=v4;j->st[2]=v5;j->st[3]=v6;j->st[4]=v7;j->st[5]=v0;j->st[6]=v1;j->st[7]=v2;j->seg=114;return;}
    goto b114;
e114:
    v3=j->st[0];v4=j->st[1];v5=j->st[2];v6=j->st[3];v7=j->st[4];v0=j->st[5];v1=j->st[6];v2=j->st[7];bc=v4^v5;
b114:
    {uint32_t x53=S1x(j->w2[51])+j->w2[46]+S0x(j->w2[38])+j->w2[37];j->w2[53]=0x00000000u+x53;uint32_t t1=v2+S1(v7)+CH(v7,v0,v1)+(0x4ed8aa4au+x53);uint32_t ab=v3^v4;v6+=t1;v2=t1+S0(v3)+(v4^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v2;j->st[1]=v3;j->st[2]=v4;j->st[3]=v5;j->st[4]=v6;j->st[5]=v7;j->st[6]=v0;j->st[7]=v1;j->seg=115;return;}
    goto b115;
e115:
    v2=j->st[0];v3=j->st[1];v4=j->st[2];v5=j->st[3];v6=j->st[4];v7=j->st[5];v0=j->st[6];v1=j->st[7];bc=v3^v4;
b115:
    {uint32_t x54=S1x(j->w2[52])+j->w2[47]+S0x(j->w2[39])+j->w2[38];j->w2[54]=0x00000000u+x54;uint32_t t1=v1+S1(v6)+CH(v6,v7,v0)+(0x5b9cca4fu+x54);uint32_t ab=v2^v3;v5+=t1;v1=t1+S0(v2)+(v3^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v1;j->st[1]=v2;j->st[2]=v3;j->st[3]=v4;j->st[4]=v5;j->st[5]=v6;j->st[6]=v7;j->st[7]=v0;j->seg=116;return;}
    goto b116;
e116:
    v1=j->st[0];v2=j->st[1];v3=j->st[2];v4=j->st[3];v5=j->st[4];v6=j->st[5];v7=j->st[6];v0=j->st[7];bc=v2^v3;
b116:
    {uint32_t x55=S1x(j->w2[53])+j->w2[48]+S0x(j->w2[40])+j->w2[39];j->w2[55]=0x00000000u+x55;uint32_t t1=v0+S1(v5)+CH(v5,v6,v7)+(0x682e6ff3u+x55);uint32_t ab=v1^v2;v4+=t1;v0=t1+S0(v1)+(v2^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=117;return;}
    goto b117;
e117:
    v0=j->st[0];v1=j->st[1];v2=j->st[2];v3=j->st[3];v4=j->st[4];v5=j->st[5];v6=j->st[6];v7=j->st[7];bc=v1^v2;
b117:
    {uint32_t x56=S1x(j->w2[54])+j->w2[49]+S0x(j->w2[41])+j->w2[40];j->w2[56]=0x00000000u+x56;uint32_t t1=v7+S1(v4)+CH(v4,v5,v6)+(0x748f82eeu+x56);uint32_t ab=v0^v1;v3+=t1;v7=t1+S0(v0)+(v1^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v7;j->st[1]=v0;j->st[2]=v1;j->st[3]=v2;j->st[4]=v3;j->st[5]=v4;j->st[6]=v5;j->st[7]=v6;j->seg=118;return;}
    goto b118;
e118:
    v7=j->st[0];v0=j->st[1];v1=j->st[2];v2=j->st[3];v3=j->st[4];v4=j->st[5];v5=j->st[6];v6=j->st[7];bc=v0^v1;
b118:
    {uint32_t x57=S1x(j->w2[55])+j->w2[50]+S0x(j->w2[42])+j->w2[41];j->w2[57]=0x00000000u+x57;uint32_t t1=v6+S1(v3)+CH(v3,v4,v5)+(0x78a5636fu+x57);uint32_t ab=v7^v0;v2+=t1;v6=t1+S0(v7)+(v0^(ab&bc));bc=ab;}
    if(--n<=0){j->st[0]=v6;j->st[1]=v7;j->st[2]=v0;j->st[3]=v1;j->st[4]=v2;j->st[5]=v3;j->st[6]=v4;j->st[7]=v5;j->seg=119;return;}
    goto b119;
e119:
    v6=j->st[0];v7=j->st[1];v0=j->st[2];v1=j->st[3];v2=j->st[4];v3=j->st[5];v4=j->st[6];v5=j->st[7];bc=v7^v0;
b119:
    {uint32_t x58=S1x(j->w2[56])+j->w2[51]+S0x(j->w2[43])+j->w2[42];j->w2[58]=0x00000000u+x58;uint32_t t1=v5+S1(v2)+CH(v2,v3,v4)+(0x84c87814u+x58);uint32_t ab=v6^v7;v1+=t1;v5=t1+S0(v6)+(v7^(ab&bc));bc=ab;}
    {uint32_t x59=S1x(j->w2[57])+j->w2[52]+S0x(j->w2[44])+j->w2[43];uint32_t t1=v4+S1(v1)+CH(v1,v2,v3)+(0x8cc70208u+x59);uint32_t ab=v5^v6;v0+=t1;v4=t1+S0(v5)+(v6^(ab&bc));bc=ab;}
    {uint32_t x60=S1x(j->w2[58])+j->w2[53]+S0x(j->w2[45])+j->w2[44];uint32_t t1=v3+S1(v0)+CH(v0,v1,v2)+(0x90befffau+x60);uint32_t ab=v4^v5;v7+=t1;v3=t1+S0(v4)+(v5^(ab&bc));bc=ab;}
    {uint32_t top=__builtin_bswap32(0x5be0cd19u+v7);
     if(j->rec&&j->nrec<j->maxrec)j->rec[j->nrec++]=top;
     if(top<=j->lim&&j->nfound<8)j->found[j->nfound++]=j->nonce;
     j->last_nonce=j->nonce;j->last_top=top;j->done++;j->nonce--;j->w1[3]=__builtin_bswap32(j->nonce);}
    v0=j->s3[0];v1=j->s3[1];v2=j->s3[2];v3=j->s3[3];v4=j->s3[4];v5=j->s3[5];v6=j->s3[6];v7=j->s3[7];bc=v1^v2;
    if(--n<=0){j->st[0]=v0;j->st[1]=v1;j->st[2]=v2;j->st[3]=v3;j->st[4]=v4;j->st[5]=v5;j->st[6]=v6;j->st[7]=v7;j->seg=0;return;}
    goto b0;
}

# Writes main/swfast.h: the software second guesser for Lucky Little Lottery, unrolled and with everything
# that's the same for every nonce worked out ahead of time. Run: python3 gen_swfast.py > ../../main/swfast.h
K=[0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
 0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
 0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
 0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2]
IV=[0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19]
M=0xffffffff
def ror(x,n):return ((x>>n)|(x<<(32-n)))&M
def s0(x):return ror(x,7)^ror(x,18)^(x>>3)
def s1(x):return ror(x,17)^ror(x,19)^(x>>10)
# hash 1 (second header block): words 0..2 come from the job, 3 is the nonce, 4..15 are padding; 16 and 17 depend only on the job
def c1(i):return i<=17 and i!=3
# hash 2: words 0..7 are hash 1, 8..15 padding
W2C={8:0x80000000,15:256}
def c2(i):return 8<=i<=15
H1_END=63; H2_END=60   # hash 2 stops after round 60: the top word is ready then
def needed(h,r):
    end=H1_END if h==1 else H2_END
    return any(16<=q<=end and r in (q-2,q-7,q-15,q-16) for q in range(r+1,end+1))
def var_terms(h,r):
    cst=c1 if h==1 else c2;arr='w1' if h==1 else 'w2';t=[]
    if not cst(r-2):t.append('S1x(j->%s[%d])'%(arr,r-2))
    if not cst(r-7):t.append('j->%s[%d]'%(arr,r-7))
    if not cst(r-15):t.append('S0x(j->%s[%d])'%(arr,r-15))
    if not cst(r-16):t.append('j->%s[%d]'%(arr,r-16))
    return t
def cp2(r):   # the part of hash 2's word r that's the same every time
    W=dict(W2C);[W.setdefault(i,0) for i in range(9,15)]
    v=0
    if c2(r-2):v+=s1(W[r-2])
    if c2(r-7):v+=W[r-7]
    if c2(r-15):v+=s0(W[r-15])
    if c2(r-16):v+=W[r-16]
    return v&M
out=[]
def emit(s):out.append(s)
def kw_code(h,r):
    """returns (setup lines, KW expression)"""
    if h==1:
        if r==3:return [],'(0x%08xu+j->w1[3])'%K[3]
        if r<=17:return [],'j->kw1[%d]'%r
        t=var_terms(1,r);lines=['uint32_t x%d=%s;'%(r,'+'.join(t))]
        if needed(1,r):lines.append('j->w1[%d]=j->cp1[%d]+x%d;'%(r,r,r))
        return lines,'(j->kcp1[%d]+x%d)'%(r,r)
    else:
        if r<8:return [],'(0x%08xu+j->w2[%d])'%(K[r],r)
        if r<=15:return [],'0x%08xu'%((K[r]+W2C.get(r,0))&M)
        t=var_terms(2,r);lines=['uint32_t x%d=%s;'%(r,'+'.join(t))]
        if needed(2,r):lines.append('j->w2[%d]=0x%08xu+x%d;'%(r,cp2(r),r))
        return lines,'(0x%08xu+x%d)'%((K[r]+cp2(r))&M,r)
N=['v%d'%i for i in range(8)]
def role(rot,k):return N[(k-rot)%8]
def rnd(h,r,rot):
    a,b,c,d,e,f,g,hh=[role(rot,k) for k in range(8)]
    lines,kw=kw_code(h,r)
    emit('    {'+''.join(lines)+'uint32_t t1=%s+S1(%s)+CH(%s,%s,%s)+%s;uint32_t ab=%s^%s;%s+=t1;%s=t1+S0(%s)+(%s^(ab&bc));bc=ab;}'%(hh,e,e,f,g,kw,a,b,d,hh,a,b))
# segments: lists of (hash, rounds)
segs=[(1,[r]) for r in range(3,64)]+[(2,[r]) for r in range(0,58)]+[(2,[58,59,60])]
NS=len(segs)
def rot_at(h,r):return (r-3)%8 if h==1 else r%8
emit('// Made by gen_swfast.py. Do not edit by hand.')
emit('#define SWF_NSEG %d'%NS)
emit('#define S1(x) (ROR(x,6)^ROR(x,11)^ROR(x,25))')
emit('#define S0(x) (ROR(x,2)^ROR(x,13)^ROR(x,22))')
emit('#define S0x(x) (ROR(x,7)^ROR(x,18)^((x)>>3))')
emit('#define S1x(x) (ROR(x,17)^ROR(x,19)^((x)>>10))')
emit('#define CH(e,f,g) ((g)^((e)&((f)^(g))))')
emit('#define MAJ(a,b,c) (((a)&(b))|((c)&((a)|(b))))')
emit('static inline int swf_c1(int i){return i<=17&&i!=3;}')
emit('// runs n pieces (one round each; the last piece of a guess is 3 rounds) of the next guesses, carrying on where it stopped last time')
emit('static void IRAM_ATTR __attribute__((noinline)) swf_run(swj_t *restrict j,int n){')
emit('    uint32_t v0,v1,v2,v3,v4,v5,v6,v7,bc;   // bc: b xor c, carried from round to round (it is the last round\'s a xor b)')
emit('    static const void *const T[SWF_NSEG] DRAM_ATTR={'+','.join('&&e%d'%i for i in range(NS))+'};')
emit('    goto *T[j->seg];')
for i,(h,rs) in enumerate(segs):
    rot=rot_at(h,rs[0])
    emit('e%d:'%i)
    emit('    '+''.join('%s=j->st[%d];'%(role(rot,k),k) for k in range(8))+'bc=%s^%s;'%(role(rot,1),role(rot,2)))
    emit('b%d:'%i)
    for rr in rs:
        rnd(h,rr,rot_at(h,rr))
    rot2=(rot+len(rs))%8
    nxt=(i+1)%NS
    if h==1 and rs[-1]==H1_END:
        # hash 1 done: its result is hash 2's message; hash 2 starts from the standard starting values
        emit('    '+''.join('j->w2[%d]=j->mid[%d]+%s;'%(k,k,role(rot2,k)) for k in range(8)))
        emit('    '+''.join('%s=0x%08xu;'%(N[k],IV[k]) for k in range(8))+'bc=0x%08xu;'%(IV[1]^IV[2]))
        rnd(2,0,0)   # hash 2's first round, from constants: the compiler works most of it out ahead of time
        emit('    if(--n<=0){'+''.join('j->st[%d]=%s;'%(k,role(1,k)) for k in range(8))+'j->seg=%d;return;}'%(nxt+1))
        emit('    goto b%d;'%(nxt+1))
    elif h==2 and rs[-1]==H2_END:
        E=role(rot2,4)
        emit('    {uint32_t top=__builtin_bswap32(0x%08xu+%s);'%(IV[7],E))
        emit('     if(j->rec&&j->nrec<j->maxrec)j->rec[j->nrec++]=top;')
        emit('     if(top<=j->lim&&j->nfound<8)j->found[j->nfound++]=j->nonce;')
        emit('     j->last_nonce=j->nonce;j->last_top=top;j->done++;j->nonce--;j->w1[3]=__builtin_bswap32(j->nonce);}')
        emit('    '+''.join('%s=j->s3[%d];'%(N[k],k) for k in range(8))+'bc=%s^%s;'%(N[1],N[2]))
        emit('    if(--n<=0){'+''.join('j->st[%d]=%s;'%(k,N[k]) for k in range(8))+'j->seg=0;return;}')
        emit('    goto b0;')
    else:
        emit('    if(--n<=0){'+''.join('j->st[%d]=%s;'%(k,role(rot2,k)) for k in range(8))+'j->seg=%d;return;}'%nxt)
        emit('    goto b%d;'%nxt)
emit('}')
import re
txt='\n'.join(out)
used=set(re.findall(r'goto (b\d+);',txt))
txt='\n'.join(l for l in txt.split('\n') if not (re.fullmatch(r'b\d+:',l) and l[:-1] not in used))
print(txt)

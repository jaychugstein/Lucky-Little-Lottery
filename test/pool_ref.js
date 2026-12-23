// Public Pool's rules, copied from MiningJob.ts (buildHeaderBuffer, response, swapEndianWords) and difficulty.utils.ts
const crypto=require('crypto'),{execFileSync}=require('child_process');
const h256=b=>crypto.createHash('sha256').update(crypto.createHash('sha256').update(b).digest()).digest();
const swap=b=>{const s=Buffer.alloc(b.length);for(let i=0;i<b.length;i+=4){s[i]=b[i+3];s[i+1]=b[i+2];s[i+2]=b[i+1];s[i+3]=b[i]}return s};
const rnd=n=>crypto.randomBytes(n);let bad=0;
for(let t=0;t<25;t++){
  const prevHash=rnd(32),version=0x20000000|(Math.random()*0xffff|0),bits=0x17000000|(Math.random()*0xffffff|0),ts=1797990000+t;
  const cb1=rnd(40+t*3),cb2=rnd(60+t),nbr=t%13,br=[...Array(nbr)].map(()=>rnd(32));
  const en1=rnd(4),en2=rnd(4),nonceHex=rnd(4).toString('hex'),nonce=parseInt(nonceHex,16);
  // what the pool sends in mining.notify
  const notify=['job'+t,swap(prevHash).toString('hex'),cb1.toString('hex'),cb2.toString('hex'),br.map(b=>b.toString('hex')),version.toString(16),bits.toString(16),ts.toString(16)];
  // what the pool rebuilds when the miner submits
  let root=h256(Buffer.concat([cb1,en1,en2,cb2]));const both=Buffer.alloc(64);both.set(root);for(const b of br){both.set(b,32);root=h256(both);both.set(root)}
  const hdr=Buffer.alloc(80);hdr.writeInt32LE(version|0,0);prevHash.copy(hdr,4);both.subarray(0,32).copy(hdr,36);hdr.writeUInt32LE(ts,68);hdr.writeUInt32LE(bits,72);hdr.writeUInt32LE(nonce,76);
  const hr=h256(hdr);let num=0;for(let i=31;i>=0;i--)num=num*256+hr[i];const diff=2.695953529101131e67/num;
  const out=execFileSync('./t_core',[notify[0],notify[1],notify[2],notify[3],String(nbr),...notify[4],notify[5],notify[6],notify[7],en1.toString('hex'),en2.toString('hex'),nonceHex]).toString().trim().split(' ');
  const ok=out[0]===hdr.toString('hex')&&Math.abs(+out[1]/diff-1)<1e-9&&out[2]==='same';
  if(!ok){bad++;console.log('MISMATCH case',t,out,hdr.toString('hex'),diff)}
}
console.log(bad?bad+' of 25 cases differ':'all 25 random pool jobs: header and difficulty match Public Pool exactly, midstate path agrees');

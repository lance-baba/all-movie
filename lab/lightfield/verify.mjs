// Compare the frozen cameras, sun orientation and fixed seeds against the old scene file.
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
const read=p=>fs.readFileSync(p,'utf8')
const get=source=>new Function(source+';return {scenes,geometry}')()
const before=get(read(process.argv[2]+'/world.js')),now=get(read('world.js')+'\n'+read('baths.js'))
assert.equal(now.scenes.length,4)
assert.deepEqual(now.scenes.slice(0,2),before.scenes)
const sha=data=>createHash('sha256').update(data).digest('hex')
for(let [id,s] of now.scenes.entries()){
 const mesh=now.geometry(id,s.seed)
 assert.equal(mesh.length%30,0);assert.ok(mesh.every(Number.isFinite))
 let n=0
 for(let i=9;i<mesh.length;i+=10)if(mesh[i]===6)n++
 assert.equal(n,id===1?798:0)
 if(n)for(let i=mesh.length-1;i>=mesh.length-10*n;i-=10)assert.equal(mesh[i],6)
 assert.equal(sha(mesh),sha(now.geometry(id,s.seed)))
 assert.notEqual(sha(mesh),sha(now.geometry(id,s.seed+1)))
 console.log(s.name,s.seed,s.shots.length,id<2?'matched views, triangles':'new views, triangles',mesh.length/30)
}
// Check parallel triangle queries against a direct world-space Möller–Trumbore test.
const check=new Function(read('world.js')+'\n'+read('transport.js')+`
 const r=rand(810),mesh=new Float32Array(30*90)
 for(let j=0;j<mesh.length;j+=10)mesh.set([r(-8,8),r(-6,6),r(-9,9)],j)
 let hits=0
 for(let dir of [[.42,1,-.26],[-.6,.2,-.33],[.71,.41,.13]]){
  const sun=unit(dir),ray=solarOcclusion(mesh,sun)
  function brute(p){
   for(let i=0;i<mesh.length;i+=30){
    const v=k=>Array.from(mesh.slice(i+k,i+k+3))
    const a=v(0),e=sub(v(10),a),f=sub(v(20),a),h=cross(sun,f),D=dot(e,h)
    if(abs(D)<1e-8)continue
    const s=sub(p,a),q=cross(s,e),u=dot(s,h)/D,t=dot(sun,q)/D
    if(u>=0&&t>=0&&u+t<=1&&dot(f,q)/D>.22)return true
   }
   return false
  }
  for(let j=0;j<700;j++){
   const p=[r(-9,9),r(-7,7),r(-10,10)],hit=ray(...p,.22)
   if(hit!==brute(p))throw Error('visibility mismatch '+p)
   hits+=Number(hit)
  }
 }
 if(!hits||hits===2100)throw Error('degenerate query set')
 console.log('2100 visibility tests OK, blocked',hits)
`)
check()

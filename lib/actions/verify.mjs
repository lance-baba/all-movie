// Run with Node. Report reproduces geometry checks, never human sign-off.
import {sample,library} from './motion.mjs'
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
import {readFileSync} from 'node:fs'
const files=['motion.mjs','player.mjs','index.html','../../vendor/three.js','verify.mjs','../../lab/qingling/motion.inc','../../lab/qingling/actions.inc']
const report={version:'9.5.1',status:'candidate',Hz:120,sha256:{},checks:[]}
for(const path of files)report.sha256[path]=createHash('sha256').update(readFileSync(new URL(path,import.meta.url))).digest('hex')
const {cos,sin,hypot,PI}=Math
function close(x,y){assert.ok(Math.abs(x-y)<1e-9,x+' != '+y)}
const preview='https://lance-baba.github.io/all-movie/actions-951/#'
for(const [id,a] of Object.entries(library)){
 assert.equal(a.props.length,3)
 assert.equal(new Set(a.props.map(p=>[p.w,p.h,p.d].join())).size,3)
 assert.equal(new Set(a.props.map(p=>p.shape)).size,3)
 for(const [index,p] of a.props.entries()){
  const {w,h,d,side:s}=p
  let last,travel=0
  const frames=Math.round(a.duration*report.Hz)
  for(let i=0;i<=frames;i++){
   const t=i/report.Hz
   const {nodes}=sample(id,p,t)
   const moved=sample(id,p,t/2,{origin:[3,-1,5],speed:2}).nodes
   for(const [k,v] of Object.entries(nodes))v.forEach((x,j)=>{
    close(moved[k][j],x+([3,-1,5][j]??0))
    if(last)travel+=Math.abs(x-last[k][j])
   })
   last=nodes
   const {body:b,left:L,right:R,needle:n,lever:l,wrist:r}=nodes
   if(id==='pickup'){
    assert.ok(R[0]-L[0]>=w-1e-9)
    if(t<=1.55)close(hypot(...b),0)
    if(t>=1.32){
     close(R[0]-b[0],w/2);close(b[0]-L[0],w/2)
     for(const pad of [L,R]){close(pad[1]-b[1],h*.54);close(pad[2],b[2])}
    }
    if(t>=2.48)assert.ok(b[1]>=.09)
   }else if(id==='door'){
    close(hypot(...b.slice(0,3)),0)
    if(t<=1.5)close(b[3],0)
    close(l[0]*cos(b[3])-l[2]*sin(b[3]),s*w*.84)
    close(l[0]*sin(b[3])+l[2]*cos(b[3]),d/2+w*.09)
    if(t>=.72){
     const dx=-s*.13*w*cos(l[5])
     close(r[0]-l[0],dx*cos(b[3]));close(r[2]-l[2],-dx*sin(b[3]))
     close(r[1]-l[1],-s*.13*w*sin(l[5]))
    }
    if(i===frames)close(b[3],s*1.12)
   }else if(id==='shake'){
    close(b[1],0);assert.ok(hypot(...b)<.00188)
    if(i===frames||t<=.14)close(hypot(...b),0)
   }else if(id==='tick'){
    close(hypot(...n.slice(0,3)),0)
    if(t<.176||t>=.27&&t<1.176||t>=1.27)
     close(-n[5]*180/PI,p.start+(t<.176?0:t<1.176?1:2)*p.step)
   }else if(id==='slide'){
    assert.ok(b[1]>=-1e-9)
    if(b[0]<w/2)close(b[1],.44145)
    if(t>=.85&&t<1.15)close(b[1],.44145-4.905*(t-.85)**2)
    if(t>=1.15)close(b[1],0)
   }else if(id==='tip'){
    close(b[0]+w/2*cos(b[5]),w/2);close(b[1]+w/2*sin(b[5]),0)
    for(const x of [-w/2,w/2])for(const y of [0,h])
     assert.ok(b[1]+x*sin(b[5])+y*cos(b[5])>=-1e-9)
    if(i===frames)close(b[5],-PI/2)
   }else if(id==='sway'){
    let x=0,y=0
    const len=(p.shape==='twig'?1:-1)*h/8
    for(let j=0;j<8;j++){
     const bone=nodes['bone'+j]
     close(x,bone[0]);close(y,bone[1])
     x-=len*sin(bone[5]);y+=len*cos(bone[5])
    }
    if(i===frames)close(x,0)
   }else if(id==='reveal'){
    const distance=Math.abs(b[0]-nodes.target[0])
    assert.ok(b[2]-d/2>nodes.target[2])
    if(t<=.32)assert.ok(distance+.225*w<=w/2)
    if(t>=2)assert.ok(distance-.225*w>w/2)
   }else assert.fail(id)
  }
  assert.ok(travel>0)
  report.checks.push({id,prop:p.name,shape:p.shape,frames:frames+1,preview:preview+id+'/'+index})
 }
}
for(const w of [NaN,0,-2,Infinity])assert.throws(()=>sample('pickup',{...library.pickup.props[0],w},0))
assert.throws(()=>sample('door',library.tick.props[0],1))
const result=JSON.stringify(report,null,2)+'\n'
if(process.argv.includes('--report'))process.stdout.write(result)
else {
 assert.equal(readFileSync(new URL('report.json',import.meta.url),'utf8'),result,'stale report')
 console.log('PASS',report.checks.length,'tracks',report.checks.reduce((s,x)=>s+x.frames,0),'samples')
}

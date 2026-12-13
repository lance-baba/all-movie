// Action and camera validation independent of the rendering backend.
import fs from 'node:fs'
import assert from 'node:assert/strict'
const source=['../../lab/lightfield/world.js','story.js'].map(f=>fs.readFileSync(f,'utf8')).join('\n')
const {shots,take,prop}=new Function(source+';return {shots,take,prop}')()
const frames=Array.from({length:648},(_,j)=>take((j+.5)/24))
const dist=(a,b)=>Math.hypot(...a.map((v,i)=>v-b[i]))
for(const {eye,dir,fov,ball,spin,s} of frames){
 assert.ok([...eye,...dir,fov,...ball,spin].every(Number.isFinite))
 assert.ok(Math.abs(Math.hypot(...dir)-1)<1e-6)
 assert.ok(s>=0 && s<12)
}
for(let i=0;i<12;i++)assert.equal(frames.filter(x=>x.s===i).length,24*(shots[i+1]-shots[i]))
for(let t of [1.50,2.16,2.50,2.67,23.25,24.3])assert.ok(Math.abs(prop(t)[0][1]-1.80)<.0001)
for(let i=0;i<27000;i++){
 let [x,y,z]=prop(i/1000)[0]
 if(x>=3.76&&x<4.51)assert.ok(y>1.873)
 if(x>=4.51&&y>0)assert.ok(y>=1.799)
}
assert.ok(dist(frames.at(-1).ball,frames.at(-1).eye)<.16)
assert.equal(JSON.parse(fs.readFileSync('captions.json')).length,6)
console.log('12 shots / 648 scene frames / 72 end frames. Ball clears the pool edge and reaches the receiving camera.')

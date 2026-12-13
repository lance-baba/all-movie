const assert=require('node:assert/strict')
const S=require('./story.json'),{roller,hairs}=require('./jacket'),{catState}=require('./cast')
const {camera,paint}=require('./film'),{createCanvas}=require('./engine')
let picked=0
for(let j=0;j<624;j++){
 const t=j/S.fps-S.intro
 const {x,y,angle}=roller(t)
 assert(camera(t).every(Number.isFinite))
 if(t>=S.up[0]&&t<=S.up[1]){
  assert(Math.abs(angle*27-(298-y))<.001)
  const contacts=hairs.filter(h=>h.y>=y)
  assert(contacts.length>=picked&&contacts.every(h=>Math.abs(h.x-x)<84))
  picked=contacts.length
 }
 const z=catState(t)
 assert([x,y,angle,z.x,z.y,z.squash].every(Number.isFinite))
}
assert.equal(picked,hairs.length)
for(const t of [12.95,...S.jump,...S.drop]){
 const z=catState(t),u=catState(t-.0001)
 assert(Math.hypot(z.x-u.x,z.y-u.y)<.5)
}
const canvas=createCanvas(720,1280),c=canvas.getContext('2d')
function sample(t,cam){paint(c,t,cam);return Buffer.from(canvas.data())}
const a=sample(18.36);sample(3.7);assert(a.equals(sample(18.36)))
for(const [t,u,cam] of [[6.6,8.1,[0,180,2.3]],[17.9,18.5,[-69,90,1.07]]]){
 let x=sample(t,cam),y=sample(u,cam),n=0
 for(let i=0;i<x.length;i+=4)if(Math.abs(x[i]-y[i])>25)n++
 console.log('locked camera',t,u,n,'changed red-channel samples')
 assert(n>10000)
}
console.log('transfer',picked,'cat position continuity and time sampling OK')

// Export static geometry from the studio ferry, keeping its proportions for distant shots.
import fs from 'node:fs'
const data=s=>'data:text/javascript;base64,'+Buffer.from(s).toString('base64')
const lib=data(fs.readFileSync('../../vendor/three.js'))
const module=fs.readFileSync('../../lib/ferry.js','utf8').replace("'three'","'"+lib+"'").split('const cv=document')[0]+`
for(const s of [-1,1]){
 for(let i=0;i<6;i++){
  const x=-.42+i*.31
  rod(iron,[x,1.96,s*.67],[x,2.18,s*.67],.009)
  if(i<5)rod(iron,[x,2.18,s*.67],[x+.31,2.18,s*.67],.009)
  if(i<4)part(new T.CylinderGeometry(.091,.091,.039,16),iron,x+.19,1.04,.603*s).rotation.x=pi/2
 }
 for(let i=-1;i<=1;i++)rod(iron,[1.16,1.33,i*.37],[1.16,1.62,i*.37+.12],.01)
 box(iron,.93,2.04,s*.55,.12,.14,.1)
 rod(iron,[-.34,1.94,s*.4],[-.34,2.68,s*.4],.009)
}
box(cream,.31,2,0,.61,.1,.26)
box(iron,-1.52,.81,0,1.19,.33,1.19)
box(wood,-1.52,1.,0,1.28,.051,1.26)
return boat}`
const model=(await import(data(module))).ferry()
model.updateMatrixWorld()
const stream=[]
for (const m of model.children) {
 let g=m.geometry.index ? m.geometry.toNonIndexed() : m.geometry.clone()
 g.applyMatrix4(m.matrixWorld)
 const a=g.getAttribute('position'),b=g.getAttribute('normal')
 for(let j=0;j<a.count;j++){
  const {r,g,b:blue}=m.material.color
  stream.push(a.getX(j)*4.35,a.getY(j)*3.32,a.getZ(j)*3.52,b.getX(j),b.getY(j),b.getZ(j),r,g,blue,m.material.isMeshBasicMaterial?2:1)
 }
}
fs.writeFileSync(process.argv[2]+'/ferry.dat',Buffer.from(new Float32Array(stream).buffer))

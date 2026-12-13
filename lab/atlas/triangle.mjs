import fs from 'node:fs'
import * as T from 'three'
import {make, geometries} from 'world'
const geo=geometries(),config=JSON.parse(fs.readFileSync('profile.json')),id=process.argv[2]
const {parts}=make(id,config.rooms[id],config.seed)
const faces=[]
for(const {type,m,c,tr} of parts){
 if(['window','lamp','glass'].includes(m))continue
 const size=new T.Vector3().setFromMatrixScale(tr)
 if(Math.max(...size)<.084)continue
 const col=new T.Color(c)
 const mesh=geo[type==='round'?'box':type]
 let vertex=mesh.attributes.position,index=mesh.index,xyz=[]
 for(let i=0;i<vertex.count;i++)xyz.push(new T.Vector3().fromBufferAttribute(vertex,i).applyMatrix4(tr))
 let rho=col.toArray().map(x=>Math.min(.82,x*({floor:.69,metal:.54,stone:.72,tile:.89}[m]||.69)))
 for(let i=0;i<(index?index.count:vertex.count);i+=3){
  for(let k=i;k<i+3;k++)faces.push(...xyz[index?index.getX(k):k])
  faces.push(...rho,+(m==='floor'))
 }
}
fs.writeFileSync('mesh.f32',Buffer.from(Float32Array.from(faces).buffer))
console.log(id,parts.length,faces.length/13)

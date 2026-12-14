// Bake one actor at a time so a shot can bind only the channels it needs.
import {library,sample} from './motion.mjs'
import {readFileSync} from 'node:fs'
const [id,index,key,rate='120',file]=process.argv.slice(2)
const a=library[id], prop=a?.props?.[index], Hz=Number(rate)
if(!prop||!Number.isInteger(Hz)||Hz<=0||Hz>2000)
 throw Error('usage: node bake.mjs pickup 0 body 120 [config.json]')
const {params={},origin,speed=1}=file?JSON.parse(readFileSync(file,'utf8')):{}
if(!Number.isFinite(speed)||speed<.01||speed>100)throw Error('invalid speed')
const end=a.duration/speed, rows=['time,x,y,z,yaw,pitch,roll']
for(let i=0;i<=Math.ceil(Hz*end);i++){
 const t=Math.min(end,i/Hz)
 const {nodes}=sample(id,{...prop,...params},t,{origin,speed})
 if(!Object.hasOwn(nodes,key))throw Error('choose '+Object.keys(nodes).join(', '))
 rows.push([t,...nodes[key]].join(','))
}
process.stdout.write(rows.join('\n')+'\n')

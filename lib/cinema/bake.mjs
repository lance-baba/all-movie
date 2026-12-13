// Input from the exact Embree scene, with glass and printed decals excluded.
import fs from 'node:fs'
const read=f=>fs.readFileSync(new URL(f,import.meta.url),'utf8')
const solve=new Function(read('v08/world.js')+'\n'+read('../lightfield08/transport.js')+'\nreturn lightGrid')()
const raw=fs.readFileSync('mesh.bin'), vertices=new Float32Array(raw.buffer,raw.byteOffset,raw.length/4)
const [id,step,...sun]=fs.readFileSync('volume.cfg','utf8').trim().split(' ').map(Number)
const data=solve(vertices,id,{step,size:[80,56,88],origin:[40,5,54]})(sun)
if(!data.some((v,i)=>i%4!==3&&v>0))throw Error('black volume')
fs.writeFileSync('volume.bin',data)

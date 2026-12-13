// Compare the frozen cameras, sun orientation and fixed seeds against the old scene file.
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {createHash} from 'node:crypto'
const read=p=>fs.readFileSync(p,'utf8')
const get=source=>new Function(source+';return {scenes,geometry}')()
const before=get(read(process.argv[2]+'/world.js')),now=get(read('world.js'))
assert.deepEqual(now.scenes,before.scenes)
const sha=data=>createHash('sha256').update(data).digest('hex')
for(let [id,s] of now.scenes.entries()){
 const mesh=now.geometry(id,s.seed)
 assert.equal(mesh.length%30,0);assert.ok(mesh.every(Number.isFinite))
 let n=0
 for(let i=9;i<mesh.length;i+=10)if(mesh[i]===6)n++
 assert.equal(n,id*798)
 if(n)for(let i=mesh.length-1;i>=mesh.length-10*n;i-=10)assert.equal(mesh[i],6)
 assert.equal(sha(mesh),sha(now.geometry(id,s.seed)))
 assert.notEqual(sha(mesh),sha(now.geometry(id,s.seed+1)))
 console.log(s.name,s.seed,s.shots.length,'shots match, triangles',mesh.length/30)
}

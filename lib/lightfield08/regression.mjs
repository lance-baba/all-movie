// Compare output bytes to the immutable V08 reference. Needs its commit locally.
import fs from 'node:fs'
import {createHash} from 'node:crypto'
import assert from 'node:assert/strict'
const git=f=>fs.readFileSync(process.argv[2]+"/"+f,"utf8")
const scene=git('world.js')+'\n'+git('baths.js')
const init=code=>new Function(scene+'\n'+code+';return {geometry,scenes,unit,lightGrid}')()
const old=init(git('transport.js')),current=init(fs.readFileSync(new URL('./transport.js',import.meta.url),'utf8'))
const digest=data=>createHash('sha256').update(data).digest('hex')
for(let [id,s] of old.scenes.entries()){
 let mesh=old.geometry(id,s.seed),light=old.unit(s.sun)
 let a=digest(old.lightGrid(mesh,id)(light)),b=digest(current.lightGrid(mesh,id)(light))
 assert.equal(a,b)
 console.log(id,s.name,b)
}

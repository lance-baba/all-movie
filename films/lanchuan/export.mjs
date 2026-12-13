import fs from 'node:fs'
const src=['city','noise','shots','sky'].map(x=>fs.readFileSync(x+'.js','utf8')).join('\n')
const dir=process.argv[2]
const data=new Function(src+';return {...city(),map:noiseMap(256),code:{pre,solid,surface,heavens,screen,depthOnly,caster,post,riverVS,water,timeline:Array.from({length:720},(_,i)=>frame((i+.5)/24))}}')()
fs.mkdirSync(dir,{recursive:true})
fs.writeFileSync(dir+'/mesh',new Uint8Array(data.mesh.buffer))
fs.writeFileSync(dir+'/map',data.map)
fs.writeFileSync(dir+'/data.json',JSON.stringify({...data.code,batches:data.batches}))

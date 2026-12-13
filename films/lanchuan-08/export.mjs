import fs from 'node:fs'
const src=['../../lib/lightfield08/transport','../../lib/lightfield08/atmosphere','city','noise','shots','sky'].map(x=>fs.readFileSync(x+'.js','utf8')).join('\n')
const dir=process.argv[2]
const data=new Function(src+';let c=city();return {...c,solve:probeGrid(c.mesh,layout),layout,map:noiseMap(256),code:{pre,solid,surface,heavens,screen,depthOnly,caster,post,riverVS,water,timeline:Array.from({length:720},(_,i)=>frame((i+.5)/24))}}')()
fs.mkdirSync(dir,{recursive:true})
fs.writeFileSync(dir+'/mesh',new Uint8Array(data.mesh.buffer))
fs.writeFileSync(dir+'/map',data.map)
fs.writeFileSync(dir+'/data.json',JSON.stringify({...data.code,batches:data.batches}))

fs.writeFileSync(dir+'/layout.json',JSON.stringify(data.layout))
for(let i=0;i<10;i++)fs.writeFileSync(dir+'/probe'+i,data.solve(data.code.timeline[i*72].sun))

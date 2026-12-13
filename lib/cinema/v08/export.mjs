// Generate intermediate buffers in a disposable directory. No imported meshes or images.
import fs from 'node:fs'
const script=['world.js','baths.js','transport.js','optics.js','render.js'].map(f=>fs.readFileSync(f,'utf8')).join('\n')
const dest=process.argv[2]
function save(file,array){fs.writeFileSync(dest+'/'+file,array)}
new Function('save',script+`
 save("shaders.json",JSON.stringify({prolog,caster,solid,surface,screen,fs,post,waterVS,water,dustVS,dustFS,scenes}))
 save("noise",noiseMap(256))
 for(let id=0;id<4;id++){
  if(process.env.SETS && !process.env.SETS.includes(String(id)))continue
  let vertices=geometry(id,scenes[id].seed,process.env.COARSE!=='1')
  save("bounce"+id,lightGrid(vertices,id)(unit(scenes[id].sun)))
  save("mesh"+id,new Uint8Array(vertices.buffer))
  save("shore"+id,shoreField(vertices))
 }
`)(save)

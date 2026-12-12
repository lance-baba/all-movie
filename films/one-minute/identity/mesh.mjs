import * as T from 'three'
import {FBXLoader} from 'three/addons/loaders/FBXLoader.js'
import fs from 'node:fs'
globalThis.window={innerWidth:1280,innerHeight:640,URL}
const root=new URL('./assets/',import.meta.url)
for(let g=0;g<2;g++){
 const f=fs.readFileSync(new URL((g?'Female':'Male')+'_Adult_07_facial.fbx',root))
 let warn=console.warn
 console.warn=()=>{}
 const obj=new FBXLoader().parse(f.buffer,'')
 console.warn=warn
 let skin,b={}
 obj.traverse(o=>{if(o.isSkinnedMesh)skin=o;if(o.isBone)b[o.name.replace(/^Bip01_?/,'')]=o})
 obj.updateMatrixWorld(true)
 const geo=skin.geometry,a=geo.attributes,eye=b.LEye.getWorldPosition(new T.Vector3());eye.x=0
 const xyz=[],mat=[],round=v=>Math.round(v*10000)/10000
 for(let gr of geo.groups)for(let j=gr.start;j<gr.start+gr.count;j++)mat[j]=gr.materialIndex
 for(let j=0;j<a.position.count;j++){
   const p=skin.getVertexPosition(j,new T.Vector3()).applyMatrix4(skin.matrixWorld).sub(eye)
   xyz.push([...p.toArray(),a.uv.getX(j)*690,(1-a.uv.getY(j))*690,mat[j],j].map(round))
 }
 const stat={relative:geo.morphTargetsRelative,count:a.position.count,eye:eye.toArray(),model:skin.matrixWorld.elements.map(round),first:[xyz[0],new T.Vector3().fromBufferAttribute(a.position,0).toArray()],names:Object.keys(skin.morphTargetDictionary)}
 console.log(g,stat)
 fs.writeFileSync(new URL('./id-base'+g+'.json',import.meta.url),JSON.stringify(xyz))
}

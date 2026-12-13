import {registerHooks} from 'node:module'
import {pathToFileURL} from 'node:url'
import fs from 'node:fs'
const root=pathToFileURL(process.cwd()+'/../../films/one-minute/identity/')
registerHooks({resolve(specifier,ctx,next){
 if(specifier=='three')return {url:new URL('three.module.min.js',root).href,shortCircuit:true}
 return next(specifier,ctx)
}})
const T=await import('three')
const {FBXLoader}=await import(new URL('loaders/FBXLoader.js',root))
globalThis.window={innerWidth:1280, innerHeight:640,URL}
const f=fs.readFileSync(new URL('assets/Male_Adult_07_facial.fbx',root))
const log=console.warn;console.warn=(s,...rest)=>{if(!String(s).includes("TGA loader not found"))log(s,...rest)}
const obj=new FBXLoader().parse(f.buffer,'')
let skin,b={}
obj.traverse(o=>{if(o.isSkinnedMesh)skin=o;if(o.isBone)b[o.name.replace(/^Bip01_?/,'')]=o})
obj.updateMatrixWorld(true)
const geo=skin.geometry,a=geo.attributes,eye=b.LEye.getWorldPosition(new T.Vector3());eye.x=0
// Retain the licensed head only. Drive both lids and the smile in the FBX rig.
for(const [key,index] of Object.entries(skin.morphTargetDictionary)){
 const pose={EyeBlink:.92,EyeLookDown:.38,MouthSmile:.431,CheekSquint:.24}
 for(const [label,weight] of Object.entries(pose))
   if(key.includes(label))skin.morphTargetInfluences[index]=weight
}
const points=[]
for (const group of geo.groups) if (group.materialIndex===1) {
 for(let j=group.start;j<group.start+group.count;j++){
   const p=skin.getVertexPosition(j,new T.Vector3()).applyMatrix4(skin.matrixWorld).sub(eye)
   points.push([p.x/100,p.y/100,p.z/100,a.uv.getX(j),1-a.uv.getY(j)])
 }
}
process.stdout.write(JSON.stringify(points))

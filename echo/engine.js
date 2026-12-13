import * as T from './three.js'
import {maps,material} from './surface.js'
import {make,geometries} from './world.js'
import {field} from './illumination.js'
import {airPass,weather} from './atmosphere.js'
import {texture} from './shared.js'
import {lens} from './lens.js'
import {direct,prepare} from './direction.js'
import profile from './profile.js'
const vec=(...v)=>new T.Vector3(...v)
const matrix=c=>{c.updateMatrixWorld();return new T.Matrix4().multiplyMatrices(c.projectionMatrix,c.matrixWorldInverse)}
function target(w,h,depth=false){
 const rt=new T.WebGLRenderTarget(w,h,{type:depth?T.UnsignedByteType:T.HalfFloatType})
 rt.depthTexture=new T.DepthTexture(w,h,T.UnsignedIntType);return rt
}
export async function create(canvas,id,data,width,renderer,lite){
 const H=width/profile.aspect,tex=await maps(data.maps),scene=new T.Scene(),r=profile.rooms[id]

 renderer.setSize(width,H,false)
 const mirror=target(width/2,H/2),frame=target(width,H),post=target(width,H),sunDepth=target(lite?1024:2048,lite?1024:2048,true),spotDepth=target(768,768,true)
 if(!lite && renderer.capabilities.maxSamples>=4)frame.samples=4
 const eye=new T.PerspectiveCamera(51,2,.044,77),virtual=eye.clone(),flat=new T.Camera(),lamp=new T.PerspectiveCamera(59,1,.08,32)
 const D=Math.max(r.width,r.length)*.63
 const sun=vec(...r.sun).normalize(),keyCam=new T.OrthographicCamera(-D,D,D*.67,-D*.67,.1,89)
 keyCam.position.copy(sun).multiplyScalar(40);keyCam.position.y+=2;keyCam.lookAt(0,2,0)
 const sources=r.lights.map(l=>vec(...l.slice(0,3))),watt=r.lights.map(l=>vec(...l.slice(3)))
 const U={}
 let params={clock:0,grain:texture(),size:new T.Vector2(width,H),eye:eye.position,sceneID:['rail','fuel','works'].indexOf(id),grade:1,sunMatrix:matrix(keyCam),sun,sunMap:sunDepth.depthTexture,spotMap:spotDepth.depthTexture,spotMatrix:null,spotPos:lamp.position,spotAxis:null,source:sources,watt,inv:null,roomSize:vec(r.width,r.height,r.length),leak:new T.Vector2(...r.leak),mirror:null,env:null,key:vec(...r.key),haze:vec(...r.haze),sky:vec(...r.sky),density:r.density,field:field(data.cache),air:1,gi:1,detail:1,aging:1,wet:1,shadows:1,torch:0,contact:1,albedoScale:1,indirectOnly:0,dof:1,focusDist:6,particles:1,waterMotion:1,reflection:1,probePass:0,pulse:1}
 let locals=sources.map((src,i)=>{
  const cam=new T.PerspectiveCamera(152,1,.13,30),rt=target(768,768,true)
  cam.position.copy(src);cam.up.set(0,0,-1);cam.lookAt(src.x,src.y-1,src.z)
  params['L'+i]=matrix(cam);params['local'+'ABC'[i]]=rt.depthTexture
  return {cam,rt}
 })
 for(let [name,value] of Object.entries(params))U[name]={value}
 const {parts,labels}=make(id,r,profile.seed),geo=geometries(),materials={},batches=new Map()
 const glass=[],floors=[],props=[],round=[]
 const mat=(k)=>materials[k]??=material(k,U,tex,labels[k])
 const story=prepare(id,parts,labels,scene,U,geo,mat)
 for(let p of parts){
  let key=p.m+p.type+p.detail
  if(!batches.has(key))batches.set(key,[])
  batches.get(key).push(p)
 }
 for(let rows of batches.values()){
  const {m,type,detail}=rows[0],batch=new T.InstancedMesh(geo[type],mat(m),rows.length)
  rows.forEach(({tr,c},i)=>{batch.setMatrixAt(i,tr);batch.setColorAt(i,new T.Color(c))})
  if(['window','lamp','glass'].includes(m))glass.push(batch)
  if(m==='floor')floors.push(batch)
  if(detail)props.push(batch)
  if(type==='round')round.push(batch)
  scene.add(batch)
 }
 const shadow=new T.MeshBasicMaterial({side:T.DoubleSide})
 function depth(cam,rt){
  scene.overrideMaterial=shadow
  glass.forEach(m=>m.visible=false)
  renderer.setRenderTarget(rt);renderer.render(scene,cam)
  scene.overrideMaterial=null;glass.forEach(m=>m.visible=true)
 }
 depth(keyCam,sunDepth);for(let {cam,rt} of locals)depth(cam,rt)
 scene.background=new T.Color(...r.haze)
 const dust=weather(id,U,profile.seed);scene.add(dust)
 const pre=new T.MeshBasicMaterial({colorWrite:false,side:T.DoubleSide})
 function opaque(rt,cam){
  const visible=dust.visible
  dust.visible=false
  scene.overrideMaterial=pre
  glass.forEach(m=>{if(m.material.transparent)m.visible=false})
  renderer.setRenderTarget(rt);renderer.render(scene,cam)
  glass.forEach(m=>m.visible=true)
  scene.overrideMaterial=null
  dust.visible=visible
  renderer.autoClear=false;renderer.render(scene,cam);renderer.autoClear=true
 }
 const air=airPass(U,frame),finish=lens(renderer,U,post,profile.tone)
 return function draw(t,cut,skip=""){
  const opt={}
  const {focus,aim,pulse}=direct(story,eye,t,cut)
  eye.updateProjectionMatrix();eye.lookAt(focus)
  virtual.copy(eye);virtual.position.y*=-1;virtual.lookAt(focus.x,-focus.y,focus.z)
  lamp.position.copy(eye.position).add(vec(.18,-.22,-.07))
  lamp.lookAt(aim)
  const torch=+(id==='works')
  const values={clock:t,spotMatrix:matrix(lamp),spotAxis:aim.sub(lamp.position).normalize(),inv:matrix(eye).invert(),focusDist:eye.position.distanceTo(focus),torch,albedoScale:opt.dark ? .08 : 1,indirectOnly:+!!opt.probe,pulse}
  for(let k of ['gi','wet','air','detail','contact','aging','shadows','grade','reflection','waterMotion','particles','dof'])values[k]=+(skip!==k)
  for(let [k,v] of Object.entries(values))U[k].value=v
  props.forEach(m=>m.visible=skip!=='props')
  round.forEach(m=>m.geometry=skip==='bevel'?geo.box:geo.round)
  dust.visible=false
  if(torch)depth(lamp,spotDepth)
  floors.forEach(m=>m.visible=false)
  U.mirror.value=null
  const river=scene.userData.flood,wet=river?.visible
  if(wet)river.visible=false
  opaque(mirror,virtual)
  if(wet)river.visible=true
  U.mirror.value=mirror.texture
  dust.visible=skip!=='particles'&&!opt.probe
  floors.forEach(m=>m.visible=true)
  opaque(frame,eye)
  renderer.setRenderTarget(post);renderer.render(air,flat);finish()
  return {gl:location.search.includes('capture=1')?renderer.getContext().getError():0,parts:parts.length,batches:batches.size,eye:eye.position.toArray(),focus:focus.toArray()}
 }
}

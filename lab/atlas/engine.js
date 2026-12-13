import * as T from 'three'
import {maps,material} from 'surface'
import {make,geometries} from 'world'
import {field} from 'illumination'
import {airPass,weather} from 'atmosphere'
import {texture} from 'shared'
import {lens} from 'lens'
import {car} from 'car'
import profile from 'profile'
const vec=(...v)=>new T.Vector3(...v)
const matrix=c=>{c.updateMatrixWorld();return new T.Matrix4().multiplyMatrices(c.projectionMatrix,c.matrixWorldInverse)}
function target(w,h,depth=false){
 const rt=new T.WebGLRenderTarget(w,h,{type:depth?T.UnsignedByteType:T.HalfFloatType})
 rt.depthTexture=new T.DepthTexture(w,h,T.UnsignedIntType);return rt
}
export async function create(canvas,id,data,width){
 const H=width/profile.aspect,tex=await maps(data.maps),scene=new T.Scene(),r=profile.rooms[id]
 const renderer=new T.WebGLRenderer({canvas,preserveDrawingBuffer:true})
 renderer.setSize(width,H,false)
 const mirror=target(width,H),frame=target(width,H),post=target(width,H),sunDepth=target(2048,2048,true),spotDepth=target(768,768,true)
 if(renderer.capabilities.maxSamples>=4)frame.samples=4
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
 let vehicle=null
 if(data.car){
  const raw=await new Response(new Response(Uint8Array.from(atob(data.car),c=>c.charCodeAt(0))).body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer()
  vehicle=car(scene,U,raw).group
  vehicle.position.x=.9;vehicle.position.z=.36;vehicle.rotation.y=.24
  const slots={}
  vehicle.traverse(m=>{
   if(!m.isMesh)return
   const i=m.material.uniforms.id.value
   const [k,c]=({11:['finish',0x9c210f],1:['carGlass',0x0d1518],14:['lamp',0x95baca],13:['lamp',0xac1406],18:['tire',0x151618],19:['tire',0x121211]})[i]||([15,17,21].includes(i)?['chrome',0x777876]:['tire',0x242424])
   m.material=slots[i]??=material(k,U,tex,null,c)
  })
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
 if(vehicle){
  const cube=new T.WebGLCubeRenderTarget(192,{type:T.HalfFloatType,generateMipmaps:true,minFilter:T.LinearMipmapLinearFilter})
  const camera=new T.CubeCamera(.07,65,cube)
  camera.position.set(.9,.91,.36)
  vehicle.visible=dust.visible=false;U.reflection.value=0
  U.spotMatrix.value=new T.Matrix4();U.spotAxis.value=vec(0,0,-1)
  camera.update(renderer,scene)
  U.env.value=cube.texture;vehicle.visible=true
 }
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
 const chart=new T.Scene(),card=new T.Mesh(new T.PlaneGeometry(1.8,1.1),material('ceramic',U,tex,null,0xe5e5e5))
 card.rotation.x=Math.PI/2
 chart.add(card)
 const control=new T.Mesh(new T.PlaneGeometry(.64,.155),new T.MeshBasicMaterial({color:new T.Color(.27,.13,.052),side:T.DoubleSide}))
 control.rotation.x=Math.PI/2;chart.add(control)
 const meter=new T.OrthographicCamera(-.87,.87,.435,-.435,.05,2)
 const air=airPass(U,frame),finish=lens(renderer,U,post,profile.tone)
 return function draw(t=2.64,skip='',opt={}){
  let view=opt.view||'main'
  const [a,b,c,d,fov]=r.shots[['main','close','reverse'].indexOf(view)]
  const f=.5-.5*Math.cos(t/6*Math.PI),lerp=(a,b)=>vec(...a).lerp(vec(...b),f)
  let focus=lerp(c,d)
  eye.position.copy(lerp(a,b))
  eye.fov=fov;eye.updateProjectionMatrix();eye.lookAt(focus)
  virtual.copy(eye);virtual.position.y*=-1;virtual.lookAt(focus.x,-focus.y,focus.z)
  lamp.position.copy(eye.position).add(vec(.18,-.22,-.07))
  const aim=focus.clone().add(vec(Math.sin(t*1.13)*(view==='close' ? .19 : 1.86),.35*Math.cos(2.*t),0))
  lamp.lookAt(aim)
  const torch=+(skip!=='torch'&&(id==='works'||opt.torch===true))
  const values={clock:t,spotMatrix:matrix(lamp),spotAxis:aim.sub(lamp.position).normalize(),inv:matrix(eye).invert(),focusDist:eye.position.distanceTo(focus),torch,albedoScale:opt.dark ? .08 : 1,indirectOnly:+!!opt.probe,pulse:id==='works' ? .56+.44*Math.sin(4.*t) : 1}
  for(let k of ['gi','wet','air','detail','contact','aging','shadows','grade','reflection','waterMotion','particles','dof'])values[k]=+(skip!==k)
  for(let [k,v] of Object.entries(values))U[k].value=v
  if(opt.meter){
   // A downward-facing, non-emissive witness card and an unlit reference in a
   // separate pass. They receive the production field without changing the bake.
   const pos=({rail:[1.1,.93,3.45],fuel:[-.29,.91,2.86],works:[1.27,.89,-3.86]})[id]
   card.position.set(...pos);control.position.copy(card.position).add(vec(0,-.02,.26))
   meter.position.copy(card.position);meter.position.y-=.67;meter.up.set(0,0,1);meter.lookAt(card.position)
   U.probePass.value=1
   U.indirectOnly.value=1
   renderer.setRenderTarget(post);renderer.render(chart,meter)
   const raw=new Uint16Array(4)
   renderer.readRenderTargetPixels(post,width/2,H/2,1,1,raw)
   const probe=Array.from(raw.slice(0,3),v=>T.DataUtils.fromHalfFloat(v))
   U.indirectOnly.value=0;renderer.render(chart,meter);finish();U.probePass.value=0
   return {gl:renderer.getContext().getError(),pos,probe}
  }
  props.forEach(m=>m.visible=skip!=='props')
  round.forEach(m=>m.geometry=skip==='bevel'?geo.box:geo.round)
  dust.visible=false
  if(torch)depth(lamp,spotDepth)
  floors.forEach(m=>m.visible=false)
  U.mirror.value=null
  opaque(mirror,virtual)
  U.mirror.value=mirror.texture
  dust.visible=skip!=='particles'&&!opt.probe
  floors.forEach(m=>m.visible=true)
  opaque(frame,eye)
  let probe=null
  if(opt.probe){
   const raw=new Uint16Array(4)
   renderer.readRenderTargetPixels(frame,width/2,H/2,1,1,raw)
   probe=Array.from(raw.slice(0,3),v=>T.DataUtils.fromHalfFloat(v))
  }
  renderer.setRenderTarget(post);renderer.render(air,flat);finish()
  return {gl:renderer.getContext().getError(),parts:parts.length,batches:batches.size,eye:eye.position.toArray(),focus:focus.toArray(),probe}
 }
}

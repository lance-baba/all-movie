import * as T from 'three'
import {texture} from 'shared'
import {car} from 'car'
import {road,precipitation} from 'road'
import {buildSet,sets} from 'sets'
import {lens} from 'lens'
export async function create(canvas,packed,width){
 const data=await new Response(new Response(Uint8Array.from(atob(packed),x=>x.charCodeAt(0))).body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer()
 const h=width/2,renderer=new T.WebGLRenderer({canvas,preserveDrawingBuffer:true})
 renderer.setSize(width,h,false)
 const target=()=>new T.WebGLRenderTarget(width,h,{type:T.HalfFloatType})
 const mirror=target(),frame=target(),cam=new T.PerspectiveCamera(37,2,.06,320),virtual=cam.clone()
 const U={}
 for(let [k,v] of Object.entries({grain:texture(),size:new T.Vector2(width,h),mirror:mirror.texture,clock:0,brake:0,weather:0,grade:1,coat:1,wet:1,speed:0,drift:0,side:0,span:0,top:0,lamp:0,fog:0}))U[k]={value:v}
 if(renderer.capabilities.maxSamples>=4)frame.samples=4
 const finish=lens(renderer,U,frame),scenes={}
 for(let id in sets){
  let scene=new T.Scene()
  scene.background=new T.Color(...sets[id].fog)
  scene.fog=new T.FogExp2(scene.background,.02)
  buildSet(scene,U,id)
  let vehicle=car(scene,U,data)
  scenes[id]={scene,vehicle,floor:road(scene,U),rain:precipitation(scene,U,vehicle.pivots)}
 }
 return function draw(id,t,skip=''){
  const {scene,vehicle,floor,rain}=scenes[id],set=sets[id]
  const braking=Math.min(1,Math.max(0,(t-3.75)*8)),dt=Math.max(0,t-3.75)
  const speed=12-3.8*dt,z=(t-3)*12-1.9*dt*dt
  for(let [k,v] of Object.entries({...set,speed,drift:z,clock:t,brake:braking,weather:skip==='rain'?0:set.weather,coat:+(skip!=='coat'),grade:+(skip!=='grade'),wet:+(skip!=='wet')}))if(U[k])U[k].value=v
  vehicle.move(z)
  const front=t<3.25, f=front?t/3.25:(t-3.25)/2.75
  const eye=front?[3.66-1.19*f,.61+.32*f,10.9-4.86*f]:[-3.08+.46*f,.77-.22*f,-5.65-3.98*f]
  if(id==='bridge'){eye[0]*=-1.06;eye[1]+=.13;eye[2]*=1.04}
  cam.position.set(eye[0],eye[1],z+eye[2]);cam.lookAt(0,.54,z+.16)
  virtual.position.copy(cam.position);virtual.position.y*=-1;virtual.lookAt(0,-.54,z+.16)
  floor.visible=rain.visible=false
  renderer.setRenderTarget(mirror);renderer.render(scene,virtual)
  floor.visible=rain.visible=true
  renderer.setRenderTarget(frame);renderer.render(scene,cam);finish()
  return {speed,z,angle:z/vehicle.radius,radius:vehicle.radius,braking}
 }
}

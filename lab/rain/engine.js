import {bake} from 'transport'
import * as T from 'three'
import {texture} from 'shared'
import {car} from 'car'
import {road,precipitation} from 'road'
import {buildSet,sets} from 'sets'
import {lens} from 'lens'
export async function create(canvas,packed,width,profile=null){
 const data=await new Response(new Response(Uint8Array.from(atob(packed),x=>x.charCodeAt(0))).body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer()
 const h=width/2,renderer=new T.WebGLRenderer({canvas,preserveDrawingBuffer:true})
 renderer.setSize(width,h,false)
 const target=()=>new T.WebGLRenderTarget(width,h,{type:T.HalfFloatType})
 const mirror=target(),frame=target(),cam=new T.PerspectiveCamera(37,2,.06,320),virtual=cam.clone()
 const U={}
 for(let [k,v] of Object.entries({bounceAtlas:null,power:1,inspect:0,skyPower:0,groundScale:1,wallAlbedo:0,garage:0,useGI:1,castShadow:1,grain:texture(),size:new T.Vector2(width,h),mirror:mirror.texture,clock:0,brake:0,weather:0,grade:1,coat:1,wet:1,speed:0,drift:0,side:0,span:0,top:0,lamp:0,fog:0}))U[k]={value:v}
 if(renderer.capabilities.maxSamples>=4)frame.samples=4
 const finish=lens(renderer,U,frame,profile?.tone),scenes={}
 const cube=profile?new T.WebGLCubeRenderTarget(128,{type:T.HalfFloatType,generateMipmaps:true,minFilter:T.LinearMipmapLinearFilter}):null
 const capture=cube?new T.CubeCamera(.08,140,cube):null
 Object.assign(U,{envMap04:{value:cube?.texture||null},newCoat:{value:0},newGlass:{value:0},captureEnv:{value:0}})
 for(let id in sets){
  let scene=new T.Scene()
  scene.background=new T.Color(...sets[id].fog)
  scene.fog=new T.FogExp2(scene.background,.02)
  buildSet(scene,U,id)
  let vehicle=car(scene,U,data)
  scenes[id]={cache:{},scene,vehicle,floor:road(scene,U),rain:precipitation(scene,U,vehicle.pivots)}
 }
 return function draw(id,t,skip='',opt={}){
  const {scene,vehicle,floor,rain,cache}=scenes[id],set=sets[id]
  const braking=Math.min(1,Math.max(0,(t-3.75)*8)),dt=Math.max(0,t-3.75)
  const speed=12-3.8*dt,z=(t-3)*12-1.9*dt*dt
  for(let [k,v] of Object.entries({...set,speed,drift:z,clock:t,brake:braking,weather:skip==='rain'?0:set.weather,coat:+(skip!=='coat'),grade:+(skip!=='grade'),wet:+(skip!=='wet')}))if(U[k])U[k].value=v
  const scale=opt.dark ? .08 : 1
  const field=cache[scale]??=bake(set,scale)
  U.groundScale.value=scale;U.bounceAtlas.value=field.tex;U.useGI.value=+(skip!=='gi')
  U.castShadow.value=+(skip!=='shadow');U.inspect.value=opt.channel||0
  U.garage.value=+(id==='garage')
  if(id==='garage')U.wet.value*=.38
  vehicle.move(z)
  const front=t<3.25, f=front?t/3.25:(t-3.25)/2.75
  const eye=front?[3.66-1.19*f,.61+.32*f,10.9-4.86*f]:[-3.08+.46*f,.77-.22*f,-5.65-3.98*f]
  if(id==='bridge'){eye[0]*=-1.06;eye[1]+=.13;eye[2]*=1.04}
  if(id==='garage'){eye[0]*=.86;eye[1]+=.25;eye[2]*=.97}
  cam.position.set(eye[0],eye[1],z+eye[2]);cam.lookAt(0,.54,z+.16)
  let target=[0,.54,z+.16]
  if(opt.view==='ledge'){
   cam.position.set(-1.45,.19,0);target=[-3.72,.895,0]
  }else if(opt.view==='shadow'){
   cam.position.set(2.8,2.45,4.65);target=[0,0,0]
  }else if(opt.view==='wide'){
   cam.position.set(-1.55,2.22,z+16);target=[1,1,z-6]
  }else if(opt.view==='close'){
   cam.position.set(1.68,.32,z+2.45);target=[.95,.36,z+1.45]
  }
  cam.lookAt(...target)
  virtual.position.copy(cam.position);virtual.position.y*=-1;virtual.lookAt(target[0],-target[1],target[2])
  if(opt.view==='ledge'){U.wet.value=0;U.weather.value=0}
  U.newCoat.value=+(profile!==null&&skip!=='paint'&&skip!=='legacy')
  U.newGlass.value=+(profile!==null&&skip!=='glass'&&skip!=='legacy')
  U.captureEnv.value=+(profile!==null&&skip!=='environment')
  if(capture){
   vehicle.group.visible=rain.visible=false
   capture.position.set(0,.87,z)
   const old=U.wet.value
   U.wet.value=0
   capture.update(renderer,scene)
   U.wet.value=old
   vehicle.group.visible=true
  }
  floor.visible=rain.visible=false
  if(U.wet.value>0){renderer.setRenderTarget(mirror);renderer.render(scene,virtual)}
  floor.visible=rain.visible=true
  renderer.setRenderTarget(frame);renderer.render(scene,cam);finish()
  let probe=null
  if(opt.channel){
   const raw=new Uint16Array(4)
   renderer.readRenderTargetPixels(frame,width/2,h/2,1,1,raw)
   probe=Array.from(raw.slice(0,3),v=>T.DataUtils.fromHalfFloat(v))
  }
  return {probe,patches:field.patches,gl:renderer.getContext().getError(),speed,z,angle:z/vehicle.radius,radius:vehicle.radius,braking}
 }
}

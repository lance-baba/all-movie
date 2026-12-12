import * as T from 'three'
import {finish} from 'lens'
import {weather} from 'water'
import {ferry} from 'ferry'
import {beacon} from 'beacon'
import {harbor,coast} from 'harbor'
const sets={harbor,coast},assets={ferry,beacon}
const vec=a=>new T.Vector3(...a)
const between=([a,b],u)=>vec(a).lerp(vec(b),u)

export function studio(canvas,catalog,width=960){
 const renderer=new T.WebGLRenderer({canvas,antialias:false,preserveDrawingBuffer:true})
 const h=width/2
 renderer.setSize(width,h,false)
 const target=()=>new T.WebGLRenderTarget(width,h,{type:T.HalfFloatType})
 const buffer=target(),mirror=target()
 buffer.depthTexture=new T.DepthTexture(width,h)
 const expose=finish(renderer,buffer)
 function load(shot){
  const look=catalog.looks[shot.look],scene=new T.Scene()
  const cam=new T.PerspectiveCamera(shot.fov,2,.05,700)
  const {model,animate}=assets[shot.subject]()
  scene.add(model)
  scene.fog=new T.FogExp2(look.fog,look.haze)
  const key=new T.DirectionalLight(look.key,look.power)
  key.position.copy(vec(look.sun))
  scene.add(key,new T.HemisphereLight(look.fill,0x425367,look.strength))
  sets[shot.set](scene,look,shot.seed)
  const extras=shot.props.map(p=>{
   const asset=assets[p.id](scene)
   asset.model.position.copy(vec(p.xyz));asset.model.scale.setScalar(p.scale)
   scene.add(asset.model);return asset
  })
  const reflect=weather(scene,mirror,look)
  return function draw(sec){
   const t=Math.max(0,Math.min(sec,shot.seconds)),u=t/shot.seconds
   model.position.copy(between(shot.path,u))
   model.position.y+=.075*Math.sin(t*2.71)*look.wind
   const [a,b]=shot.path
   model.rotation.set(.037*Math.cos(t*2.7)*look.wind,Math.atan2(a[2]-b[2],b[0]-a[0]),.027*Math.sin(t*3.4)*look.wind)
   animate(t)
   extras.forEach(o=>o.animate(t))
   cam.position.copy(between(shot.camera,u));cam.lookAt(between(shot.aim,u))
   reflect(renderer,cam,t,model)
   renderer.setRenderTarget(buffer);renderer.render(scene,cam)
   expose(cam,cam.position.distanceTo(model.position),t,look.exposure)
  }
 }
 const loaded=new Map()
 return function draw(id,t){
  if(!loaded.has(id))loaded.set(id,load(catalog.shots[id]))
  loaded.get(id)(t)
 }
}

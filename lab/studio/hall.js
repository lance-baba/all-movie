import * as T from 'three'
import {maps} from 'materials'
import {build} from 'space'
import {bakeRoom,illumination} from 'illumination'
import {texture} from 'shared'
import {lens} from 'lens'
import profile from 'profile'

const vec=(...p)=>new T.Vector3(...p)
function target(w,h,depth=false){
 const rt=new T.WebGLRenderTarget(w,h,{type:depth?T.UnsignedByteType:T.HalfFloatType})
 rt.depthTexture=new T.DepthTexture(w,h,T.UnsignedIntType)
 return rt
}
const clip=c=>{c.updateMatrixWorld();return new T.Matrix4().multiplyMatrices(c.projectionMatrix,c.matrixWorldInverse)}
function airPass(U,source){
 return new T.Mesh(new T.PlaneGeometry(2,2),new T.ShaderMaterial({
 uniforms:{...U,surface:{value:source.texture},depth:{value:source.depthTexture}},
 vertexShader:`varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,0.,1.);}`,
 fragmentShader:`
 varying vec2 v;
 uniform sampler2D surface,depth;
 uniform vec2 size;
 uniform vec3 eye,haze;
 uniform float density,air,contact;
 uniform mat4 inv;
 ${illumination}
 vec3 world(vec2 p){
  vec4 q=inv*vec4(p*2.-1.,texture2D(depth,p).r*2.-1.,1.);
  return q.xyz/q.w;
 }
 void main(){
  vec3 hit=world(v),dir=normalize(hit-eye);
  float dist=length(hit-eye);
  vec3 c=texture2D(surface,v).rgb;
  vec3 n=normalize(cross(dFdx(hit),dFdy(hit)));
  float jitter=fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.005837))));
  float ao=0.;
  for(int j=0;j<12;j++){
   float i=float(j)+jitter;
   vec2 uv=v+vec2(cos(2.4*i),sin(2.4*i))*(2.+i*2.)/size;
   vec3 p=world(uv)-hit;float r=length(p);
   ao+=max(0.,dot(n,p)/max(.001,r)-.14)*(1.-smoothstep(.12,.73,r));
  }
  c*=max(.37,1.-contact*ao*.128);
  float fog=1.-exp(-dist*density);
  c=mix(c,haze,fog);
  float beam=0.,lamp=0.;
  const int samples=56;
  for(int i=0;i<samples;i++){
   vec3 p=eye+(hit-eye)*((float(i)+jitter)/float(samples));
   vec3 q=(sunMatrix*vec4(p,1.)).xyz*.5+.5;
   beam+=step(q.z-.00008,texture2D(sunMap,q.xy).r);
   vec3 r=p-spotPos;
   lamp+=spotCone(normalize(r))/(1.+dot(r,r));
  }
  c+=air*(beam*key*fog*(.081+.29*pow(max(0.,dot(dir,sun)),5.))+lamp*dist*vec3(.019,.022,.023))/float(samples);
  gl_FragColor=vec4(c,1.);
 }`}))
}
export async function create(canvas,packed,width){
 const tex=await maps(packed),height=width/profile.aspect
 const renderer=new T.WebGLRenderer({canvas,preserveDrawingBuffer:true})
 renderer.setSize(width,height,false)
 const mirror=target(width,height),frame=target(width,height),composite=target(width,height)
 if(renderer.capabilities.maxSamples>=4)frame.samples=4
 const main=new T.PerspectiveCamera(55,2,.048,65),virt=main.clone(),flat=new T.Camera()
 const torchCam=new T.PerspectiveCamera(58,1,.095,26),flash=target(768,768,true)
 const shadow=new T.MeshBasicMaterial({side:T.DoubleSide})
 const U={}
 for(let [k,v] of Object.entries({sunMap:null,spotMap:flash.depthTexture,sunMatrix:null,spotMatrix:null,field:null,roomSize:null,eye:main.position,sun:null,key:null,sky:null,practical:null,haze:null,density:0,spotPos:torchCam.position,spotAxis:null,grain:texture(),mirror:mirror.texture,size:new T.Vector2(width,height),inv:null,clock:0,grade:1,pump:0,gi:1,air:1,contact:1,detail:1,wet:1,torch:1,shadows:1,weathering:1}))U[k]={value:v}
 const air=airPass(U,frame),finish=lens(renderer,U,composite,profile.tone)
 const cache={}
 function renderDepth(s,c,map){
  s.overrideMaterial=shadow;renderer.setRenderTarget(map);renderer.render(s,c);s.overrideMaterial=null
 }
 function init(id){
  const r=profile.rooms[id],parts=build(r,id==='pump',U,tex),{scene,glass}=parts
  const sun=vec(...r.sun).normalize(),D=r.length*.62
  const cam=new T.OrthographicCamera(-D,D,D*.61,-D*.61,.1,56)
  cam.position.copy(sun).multiplyScalar(26);cam.position.y+=2;cam.lookAt(0,2,0)
  const sunMatrix=clip(cam),depth=target(2048,2048,true)
  glass.forEach(m=>m.visible=false)
  renderDepth(scene,cam,depth)
  const b=bakeRoom(renderer,scene,cam,sunMatrix.clone().invert(),r)
  glass.forEach(m=>m.visible=true)
  scene.background=new T.Color(...r.haze)
  return {...parts,depth,count:b.count,params:{sunMatrix,sunMap:depth.depthTexture,field:b.map,roomSize:vec(r.width,r.height,r.length),sun,key:vec(...r.key),sky:vec(...r.sky),practical:vec(...r.practical),density:r.density,haze:vec(...r.haze)}}
 }
 return function draw(id,t,skip='',opt={}){
  const a=cache[id]??=init(id),{scene,glass,floor}=a
  const pump=id==='pump',u=t/6,f=.5-.5*Math.cos(u*Math.PI)
  let eye=pump?[-2.69+f*2.23,1.61-.34*f,3.52-4.65*f]:[2.17-1.76*f,1.71-.49*f,9.99-6.21*f]
  let focus=pump?[1.54+.12*f,1.22,-1.67-f*2.82]:[-2.12+2.21*f,1.45,-2.31]
  if(opt.view==='close'){
   eye=pump?[.01+.53*f,1.52,-.23-f*.65]:[1.26+.19*f,1.16,4.6-.51*f]
   focus=pump?[2.31,1.33,-2.67]:[3.11,1.,2.6]
  }else if(opt.view==='reverse'){
   eye=pump?[-1.42,1.2,-4.18+3.12*f]:[-2.22,1.19,-9.89+3.75*f]
   focus=pump?[1.36,1.71,1.6]:[-1.23,2.5,6.]
  }
  main.fov=opt.view==='close'?39:54
  main.updateProjectionMatrix();main.position.set(...eye);main.lookAt(...focus)
  virt.copy(main);virt.position.y*=-1;virt.lookAt(focus[0],-focus[1],focus[2])
  torchCam.position.copy(main.position).add(vec(.16,-.21,-.07))
  const aim=vec(...focus).add(vec(Math.sin(t*1.2)*(opt.view ? .33 : 1.23),.36*Math.cos(t*1.65),0))
  torchCam.lookAt(aim)
  const torch=skip==='torch'?0:pump||opt.torch?1:0
  let params={...a.params,spotMatrix:clip(torchCam),spotAxis:aim.sub(torchCam.position).normalize(),inv:clip(main).invert(),torch,clock:t,pump:+pump}
  for(let name of ['detail','weathering','shadows','air','gi','wet','contact','grade'])params[name]=+(skip!==name)
  for(let [k,v] of Object.entries(params))U[k].value=v
  if(torch)renderDepth(scene,torchCam,flash)
  floor.forEach(m=>m.visible=false)
  renderer.setRenderTarget(mirror);renderer.render(scene,virt)
  floor.forEach(m=>m.visible=true)
  renderer.setRenderTarget(frame);renderer.render(scene,main)
  renderer.setRenderTarget(composite);renderer.render(air,flat);finish()
  return {gl:renderer.getContext().getError(),patches:a.count,eye,focus,fov:main.fov}
 }
}

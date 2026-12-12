import * as T from 'three'
import {FBXLoader} from 'three/addons/loaders/FBXLoader.js'

import {RoundedBoxGeometry} from 'three/addons/geometries/RoundedBoxGeometry.js'
const w=1280,h=720
const r=new T.WebGLRenderer({antialias:false,preserveDrawingBuffer:true})
r.setSize(w,h);document.body.append(r.domElement)
r.shadowMap.enabled=false;r.shadowMap.type=T.PCFShadowMap
const world=new T.Scene(),cam=new T.PerspectiveCamera(34,w/h,1,2600)
const V=(...args)=>new T.Vector3(...args),Q=()=>new T.Quaternion(),pi=Math.PI,d=pi/180
const X=V(1,0,0),Y=V(0,1,0),Z=V(0,0,1)
const sat=t=>Math.min(1,Math.max(0,t)),lerp=(a,b,t)=>a+(b-a)*t
function s(a,b,t){const u=sat((t-a)/(b-a));return u*u*(3-2*u)}
const pulse=(t,a,b,c,f)=>s(a,b,t)*(1-s(c,f,t))
function k(t,keys){
 let i=1;while(i<keys.length-1&&t>keys[i][0])i++
 let [a,x]=keys[i-1],[b,y]=keys[i],u=sat((t-a)/(b-a)),[p,l]=keys[Math.max(0,i-2)],[n,g]=keys[Math.min(i+1,keys.length-1)]
 const m=(x-l)*(y-x)>0?(y-l)*(b-a)/(b-p):0,q=(g-y)*(y-x)>0?(g-x)*(b-a)/(n-a):0
 return lerp(x,y,u*u*(3-2*u))+u*(1-u)*(m*(1-u)-q*u)
}
const add=(p,o,x=0,y=0,z=0)=>{p.add(o);o.position.set(x,y,z);return o}
const group=(p,...xyz)=>add(p,new T.Group(),...xyz)
const mat=(color,opt={})=>new T.MeshStandardMaterial({color,...opt})
const flat=(color,opt={})=>new T.MeshBasicMaterial({color,...opt})
function mesh(p,g,m,...xyz){let o=add(p,new T.Mesh(g,m),...xyz);o.receiveShadow=true;return o}
function box(p,x,y,z,a,b,c,m,r=0){return mesh(p,r?new RoundedBoxGeometry(a,b,c,2,r):new T.BoxGeometry(a,b,c),m,x,y,z)}
function cyl(p,x,y,z,a,b,c,m){return mesh(p,new T.CylinderGeometry(a,b,c,48),m,x,y,z)}
function texcanvas(size,draw){
 let canvas=document.createElement('canvas');canvas.width=canvas.height=size;draw(canvas.getContext('2d'),size)
 let tx=new T.CanvasTexture(canvas);tx.colorSpace=T.SRGBColorSpace;return tx
}
let seed=215
const rand=()=>((seed=seed*16807%2147483647)/2147483647)
const blur=texcanvas(128,(c,n)=>{
 let g=c.createRadialGradient(64,64,0,64,64,64)
 for(let i=0;i<=10;i++)g.addColorStop(i/10,'rgba(255,255,255,'+Math.pow(1-i/10,2)+')')
 c.fillStyle=g;c.fillRect(0,0,n,n)
})
function shadow(x,z,a,b,opacity=.9){
 let sh=mesh(world,new T.PlaneGeometry(a,b),flat(0x0d0710,{transparent:true,depthWrite:false,map:blur,opacity}),x,.65,z)
 sh.rotation.x=-pi/2;return sh
}
function glow(p,x,y,z,size,color,opacity){
 let o=add(p,new T.Sprite(new T.SpriteMaterial({map:blur,transparent:true,color,opacity,depthWrite:false,blending:T.AdditiveBlending})),x,y,z)
 o.scale.set(size,size,1);return o
}
const wood=texcanvas(1024,(c,n)=>{
 c.fillStyle='#703e25';c.fillRect(0,0,n,n)
 for(let j=0;j<16;j++){
  let z=j*64;c.fillStyle='rgba(250,152,90,'+rand()*.18+')';c.fillRect(0,z,n,64)
  for(let i=0;i<380;i++){
   c.strokeStyle=rand()<.5?'rgba(32,8,10,.17)':'rgba(255,211,152,.075)';c.lineWidth=.5+rand()*2
   let x=rand()*1400-430,y=z+rand()*64;c.beginPath();c.moveTo(x,y);c.quadraticCurveTo(x+150,y+rand()*6-3,x+rand()*530,y+rand()*3);c.stroke()
  }
  let x=Math.round(rand()*1024)
  c.fillStyle='#30171a';c.fillRect(x,z,2,64);c.fillRect(0,z,n,3)
  c.fillStyle='#bd8557';c.fillRect(0,z+3,n,1)
  for(let a of [-8,8])for(let b of [11,53]){c.fillStyle='#34201a';c.beginPath();c.arc(x+a,z+b,2.2,0,pi*2);c.fill()}
 }
})
wood.wrapS=wood.wrapT=T.RepeatWrapping;wood.repeat.set(1.1,.73);wood.anisotropy=8
const walnut=mat(0x492920),ebony=mat(0x241a1e),rail=mat(0xc28a49,{metalness:.36,roughness:.36}),oak=mat(0xa4572d),brass=mat(0xffbe69,{metalness:.24,roughness:.22})
const {env}=await(await fetch('timing.json')).json()
const jade=mat(0x273940),steel=mat(0x101920),old=mat(0x947556),ivory=mat(0xb79e75)
const plane=(p,w,h,m,...a)=>mesh(p,new T.PlaneGeometry(w,h),m,...a)
const grain=texcanvas(512,(c,n)=>{
 const I=c.createImageData(n,n)
 for(let i=0;i<n*n*4;i+=4){
   let v=141+rand()*110
   I.data[i]=I.data[i+1]=I.data[i+2]=v;I.data[i+3]=255
 }
 c.putImageData(I,0,0)
 for(let j=0;j<725;j++){
   const x=rand()*512,y=rand()*512
   c.fillStyle='rgba(15,7,4,'+rand()*.52+')'
   c.fillRect(x,y,rand()*26,rand()*1.1)
 }
})
grain.colorSpace=T.NoColorSpace;grain.wrapS=grain.wrapT=T.RepeatWrapping
for(const [m,r,b] of [[jade,.63,.09],[steel,.55,.14],[old,.72,.21],[ivory,.39,.04],[rail,.52,.08],[ebony,.75,.05]]){
 m.roughness=r;m.roughnessMap=grain;m.bumpMap=grain;m.bumpScale=b
}
old.metalness=.48;steel.metalness=.18
const glint=flat(0xffdf94),chart=mat(0xe9d5a6)
add(world,new T.HemisphereLight(0x9abbd3,0x5d81a3,.55))
add(world,new T.PointLight(0xffbd73,1170,94,1.77),21,31,20)
add(world,new T.DirectionalLight(0x91cfff,2.15),-23,43,-30)
const key=add(world,new T.DirectionalLight(0xffc87c,1.6),65,84,36)
r.shadowMap.enabled=true;key.castShadow=true;key.shadow.mapSize.set(1024,1024)
Object.assign(key.shadow.camera,{left:-54,right:54,top:54,bottom:-54,near:5,far:256})
box(world,0,-2,0,176,4,110,mat(0xb5a698,{map:wood,bumpMap:wood,bumpScale:.48,roughness:.49}))
box(world,0,26,-53,180,56,2,jade)
const radio=group(world,-8,11,-17)
box(radio,0,0,0,48,21,22,jade,1.2)
box(radio,0,0,11,46,19,1,old,1.2)
box(radio,0,0,11.4,45.7,18.7,1.1,steel,.81)
for(const x of [-21,21])for(const y of [-8,8]){
 cyl(radio,x,y,12.1,.36,.36,.38,rail).rotateX(pi/2)
 box(radio,x,y,12.31,.55,.084,.06,ebony)
}
const display=texcanvas(1024,(c,n)=>{
 let g=c.createLinearGradient(0,0,0,n)
 g.addColorStop(0,'#914524');g.addColorStop(.24,'#ffd174');g.addColorStop(.75,'#ffde85');g.addColorStop(1,'#ae5126')
 c.fillStyle=g;c.fillRect(0,0,n,n);c.fillStyle='#49211a'
 c.scale(1,3)
 c.font='500 33px sans-serif';c.fillText('V H F     /     海 岸 电 台',38,68)
 c.font='bold 32px monospace';c.fillText('CHANNEL   16',764,68)
 for(let i=0;i<=80;i++){let x=44+i*11.62
 c.fillRect(x,117,2,i%10===0?84:i%5===0?60:31)
 if(i%10===0)c.fillText(148+i/5,x-26,248)
 }
 c.fillRect(40,98,942,3);c.fillRect(40,269,942,3)
 c.font='28px monospace';c.fillText('R X    •    M H z                                           D J – 0 7',42,313)
})
box(radio,5.6,3.32,12,26,8.65,.48,rail,.35)
plane(radio,25.6,8.26,flat(0xffffff,{map:display}),5.6,3.32,12.26)
const needle=box(radio,6,3.32,12.33,.13,8.31,.08,mat(0xb91e06))
for(let i=0;i<16;i++)box(radio,-14.1,-6.6+i*.86,12.1,9.6,.28,.71,jade,.1)
for(let [x,size] of [[-4,2.6],[4,1.67],[11,2.5]]){
 for(let [z,h,m,v] of [[12.35,.65,rail,.3],[13.2,1.6,jade,0],[14.19,.46,ebony,-.18],[14.51,.26,old,-.56]])cyl(radio,x,-4.64,z,size+v,size+v,h,m).rotateX(pi/2)
 box(radio,x,-3.98,14.7,.14,1.22,.17,glint)
}
for(const [x,radius] of [[-4,2.6],[4,1.67],[11,2.5]]){
 for(let j=0;j<48;j++){
  const a=2*pi*j/48
  const tick=box(radio,x+Math.cos(a)*radius,-4.64+Math.sin(a)*radius,13.32,.086,.09,1.4,ebony)
  tick.rotation.z=a
  if(j%2===0 && (j<15||j>32||j%6===0)){
   let l=j%6===0?.62:.25
   box(radio,x+Math.cos(a)*(radius+.65+l*.5),-4.64+Math.sin(a)*(radius+.65+l*.5),12.03,l,.068,.04,ivory).rotation.z=a
  }
 }
 mesh(radio,new T.TorusGeometry(radius-.38,.058,5,48),rail,x,-4.64,14.46)
}
const lamp=glow(radio,17.1,-4.5,13,8,0xff6e1d,.99)
cyl(radio,17.1,-4.5,12.3,.69,.69,.92,glint).rotateX(pi/2)
for(let i=0;i<4;i++)box(radio,2,10.5,-7+2*i,29,.2,1,steel)
const clip=group(world,27,0,-3)
for(let j=0;j<4;j++)cyl(clip,0,1+4*j,0,[11,5,4,5][j],[12,7,6,4][j],3.95,[jade,old,jade,rail][j])
cyl(clip,0,23,0,2,2,22,rail)
cyl(clip,0,34,0,9,14,15,mat(0xb46024))
cyl(clip,0,26,0,13,13,1,glint)
glow(clip,-4,25,3,29,0xff9a23,.89)
const journal=group(world,1,1.56,16);journal.rotation.y=.12
box(journal,0,-.9,0,39,1.44,26,mat(0x213336),.44)
for(let x of [-9.33,9.33])box(journal,x,-.43,0,18.5,.96,24.5,chart,.14)
function paper(changed){
 return texcanvas(1024,(c,n)=>{
 c.fillStyle='#e3d5b4';c.fillRect(0,0,n,n)
 for(let j=0;j<28000;j++){c.fillStyle='rgba(72,41,21,'+(rand()*.13)+')';c.fillRect(rand()*n,rand()*n,4,1)}
 const g=c.createLinearGradient(0,0,170,0);g.addColorStop(0,'#6e5340');g.addColorStop(.24,'#ac9673');g.addColorStop(1,'#dccfaf00');c.fillStyle=g;c.fillRect(0,0,190,n)
 c.fillStyle='#473329';c.font='bold 52px "Noto Serif CJK SC"';c.fillText('东 岬 灯 塔　 /　 值 班 簿',133,114)
 c.font='33px "Noto Serif CJK SC"';c.fillText('2014 年 11 月 06 日                                      第  37  页',132,194)
 for(let i=0;i<9;i++){c.fillStyle='#927861';c.fillRect(103,223+i*83,837,1.8)}
 c.fillRect(256,222,1.8,665)
 for(let [j,line] of ['18:30    风力五级　能见度低','19:10    雷暴　主灯熄灭','19:25    全港呼叫　海青七号',changed?'20:16    海青七号　平安返航':'20:16    海青七号　失去联系'].entries()){
 c.fillStyle=j===3?(changed?'#143d39':'#972b16'):'#213545'
 c.font=(j===3?'bold 49':'42')+'px "Noto Serif CJK SC"'
 c.fillText(line.slice(0,5),118,281+j*83);c.fillText(line.slice(9),283,281+j*83)
 }
 c.save();c.translate(760,709);c.rotate(-.23);c.lineWidth=5;c.strokeStyle=c.fillStyle='#aa422caa'
 c.strokeRect(-120,-49,240,96);c.strokeRect(-112,-41,224,80)
 c.font='bold 42px "Noto Serif CJK SC"';c.fillText('东岬灯塔',-86,15)
 c.restore()
 })
}
const sheets=[paper(false),paper(true)]
const ink=mat(0xe7ded6,{map:sheets[0],bumpMap:grain,bumpScale:.038,roughness:1})
plane(journal,18.5,24.3,ink,9.33,.07,0).rotateX(-pi/2)
plane(journal,18.5,24.3,mat(0xceb992),-9.33,.07,0).rotateX(-pi/2)
const pen=group(journal,-5,.72,1);pen.rotation.set(1.57,0,-.32)
cyl(pen,0,0,0,.52,.52,16,jade);cyl(pen,0,-8.9,0,.49,.04,1.8,rail)
cyl(pen,0,5,0,.55,.55,.51,rail)
const torch=group(world,-24,2.82,12)
torch.rotation.set(1.38,.32,.25,'YXZ')
cyl(torch,0,0,0,2.3,2.2,15,steel)
for(let i=-6;i<7;i++)cyl(torch,0,i,0,2.36,2.36,.32,i===5?rail:jade)
cyl(torch,0,9,0,3.66,2.26,3,old)
cyl(torch,0,11,0,3.76,3.76,1.6,steel)
cyl(torch,0,11.85,0,3.31,3.31,.22,ivory)
cyl(torch,0,12,0,1.22,1.22,.33,glint)
box(torch,0,4,2.29,1.63,2.6,.66,mat(0xb7240c),.32)
torch.rotation.set(1.524,.36,0,'YXZ');torch.position.y=2.784
for(let j=0;j<=6;j++)mesh(torch,new T.TorusGeometry(3.22-.285*j,.092,8,56),rail,0,12.18,0).rotateX(pi/2)
mesh(torch,new T.TorusGeometry(3.53,.134,10,60),jade,0,11.9,0).rotateX(pi/2)
const cord=group(world,29,1.6,20)
mesh(cord,new T.TubeGeometry(new T.CatmullRomCurve3([V(0,0,0),V(9,-.72,-3.2),V(13,-.72,-11),V(12,0,-30),V(16,14,-59)]),54,.69,10),steel)
box(cord,0,0,0,6,3,4,ebony,.77)
for(let i of [-1,1])box(cord,-4.4,0,i,3,.35,.63,rail)
const tag=texcanvas(512,(c,n)=>{
 c.fillStyle='#962a16';c.fillRect(0,0,n,n);c.fillStyle='#ffebbb';c.font='bold 90px "Noto Serif CJK SC"';c.fillText('主灯停用',73,278)
})
plane(cord,9,5,mat(0xffffff,{map:tag}),5.4,-1.54,1.45).rotateX(-pi/2)
const door=group(world,0,0,-37)
for(let j=-5;j<=5;j++)box(door,6*j,26,0,5.8,62,2,mat(0x6a6869,{map:wood}))
for(let h of [1,21,47])box(door,0,h,1,66,2,1.5,ebony)
box(door,17,18,2.3,5,10,1,old,.54)
for(let j of [14.75,21.26])cyl(door,17,j,3.6,.51,.51,2,rail).rotateX(pi/2)
cyl(door,17,18,4.36,.63,.63,7,brass)
mesh(door,new T.TorusGeometry(8,.84,12,64),rail,0,33,1.6)
mesh(door,new T.CircleGeometry(7.8,64),flat(0xd48343),0,33,1.59)
glow(door,0,33,2.6,37,0xf49442,.39).material.depthTest=false
world.traverse(o=>{if(o.isMesh)o.castShadow=true})
shadow(-8,-6,76,17,.99).position.y=.04
const pool=shadow(-24,14,18,45,1);pool.position.y=.04;pool.rotation.order='YXZ';pool.rotation.y=.36
shadow(29,20,19,12,.96).position.y=.044
shadow(27,-3,47,38,.96).position.y=.04
const buffer=new T.WebGLRenderTarget(w,h,{depthTexture:new T.DepthTexture(w,h),type:T.HalfFloatType})
const quad=new T.OrthographicCamera(-1,1,1,-1,0,1),screen=new T.Scene()
const fx=new T.ShaderMaterial({
 uniforms:{pic:{value:buffer.texture},dep:{value:buffer.depthTexture},focus:{value:0},t:{value:0},light:{value:0}},
 vertexShader:'varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,0.,1.);}',
 fragmentShader:`varying vec2 v;uniform sampler2D pic,dep;uniform float focus,t,light;
 vec3 col(vec2 p){return texture2D(pic,p).rgb;}
 float depth(vec2 p){return 2600./(2600.-texture2D(dep,p).r*2599.);}
 void main(){
 vec2 px=1./vec2(${w}.,${h}.);
 float z=depth(v);
 float noise=fract(52.982*fract(dot(gl_FragCoord.xy+fract(t*15.),vec2(.06711,.005837))));
 float rad=min(8.,max(0.,abs(1.-focus/z)*302./focus-.47));
 vec3 c=col(v);
 if(rad>.29){
    vec3 sum=c;
    for(int i=0;i<9;i++){
     float k=float(i)+.5;
     vec2 o=vec2(cos(k*2.4),sin(k*2.4))*sqrt(k/9.);
     sum+=col(v+o*px*rad);
    }
    c=mix(c,sum/10.,smoothstep(.29,1.3,rad));
 }
 vec2 dist=v-.5;
 c*=1.-1.02*dot(dist,dist);
 c+=light*vec3(.44,.54,.72)*(.15+v.x);
 // Photographic highlight shoulder and cooler shadows in linear light.
 c=max(vec3(0.),c*.98);
 c=(c*(2.05*c+.18))/(c*(1.94*c+1.07)+.204);
 c=pow(clamp(c,0.,1.),vec3(.525));
 float l=dot(c,vec3(.27,.61,.12));
 c=mix(vec3(l),c,.88);
 c+=vec3(.006,.031,.046)*pow(1.-l,2.)+vec3(.022,.007,-.011)*l;
 gl_FragColor=vec4(c+.014*(noise-.5),1.);
 }`})
mesh(screen,new T.PlaneGeometry(2,2),fx)

window.frame=(t,u,part,id)=>{
 world.background=new T.Color(0x0b151e)
 
 const look={
 radio:[22,26,34,-5,13,-5,32],needle:[-5,17,15,-2,14,-5,25],noise:[-17,13,28,-3,10,-6,31],
 book:[4,29,29,10,1,14,39],change:[11,27,24,10,1,15,33],
 unplug:[39,25,34,30,1,20,35],torch:[-7,20,38,-24,3,16,36],door:[-12,22,-4,6,29,-36,43]
 }[id]
 let [x,y,z,a,b,c,fov]=look
 cam.position.set(x+u*2,y+Math.sin(t)*.25,z-2*u)
 cam.lookAt(a,b,c);cam.fov=fov-3*u;cam.updateProjectionMatrix()
 journal.visible=id!=='torch'&&id!=='unplug'
 ink.map=sheets[+(t>=191.9)]
 needle.position.x=6.4+.33*Math.sin(t*9.2)+.14*Math.sin(t*37)
 lamp.material.opacity=id==='noise'?1.-s(183,184,t):.72+.52*env[0][Math.floor(t*24)]
 radio.visible=id!=='door'
 door.position.z=-37+.064*Math.sin(t*44)
 key.intensity=1.16+3.5*pulse(t,191.42,191.9,191.98,192.42)
 pool.visible=torch.visible=id==='torch'
 cord.visible=id==='unplug'
 fx.uniforms.focus.value=cam.position.distanceTo(V(a,b,c))
 fx.uniforms.t.value=t
 r.setRenderTarget(buffer);r.render(world,cam);r.setRenderTarget(null);r.render(screen,quad)
 return r.domElement.toDataURL('image/jpeg',.954)
}

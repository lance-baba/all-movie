import * as T from './three.js'
import {library,sample} from './motion.mjs'
const $=s=>document.getElementById(s)
const canvas=$('stage'),scene=new T.Scene(),camera=new T.OrthographicCamera()
let renderer
try{renderer=new T.WebGLRenderer({canvas,antialias:true})}
catch(e){$('phase').textContent='请使用支持 WebGL 2 的浏览器';throw e}
renderer.setPixelRatio(Math.min(2,devicePixelRatio))
renderer.shadowMap.enabled=true
renderer.shadowMap.type=T.PCFSoftShadowMap
scene.background=new T.Color(0x20303d)
scene.add(new T.HemisphereLight(0xe8f6ff,0x9b938a,1.65))
const sun=new T.DirectionalLight(0xffecd4,2.35),rim=new T.DirectionalLight(0xb6e0ff,1.65)
rim.position.set(2,3,-4);scene.add(sun,sun.target,rim)
sun.castShadow=true;sun.shadow.mapSize.set(1024,1024);sun.shadow.bias=-.0004
const pi=Math.PI,ivory=0xe9dec4,blue=0x315872,dark=0x142330,gold=0xd59548,red=0xe16445,steel=0x819bad
let parts={},root,id,index,a,p,span,centre,eye,elapsed=0,playing=true,speed=1
function group(parent=root,x=0,y=0,z=0){
 const g=new T.Group();parent.add(g);g.position.set(x,y,z);return g
}
function mesh(g,geo,c,x,y,z){
 const m=new T.Mesh(geo,new T.MeshStandardMaterial({color:c,metalness:c===gold||c===steel?.38:.08,roughness:.49}))
 m.position.set(x,y,z);m.castShadow=m.receiveShadow=true;g.add(m);return m
}
function block(g,w,h,d,c,x,y,z){if(![w,h,d].every(v=>v>0&&v<20))throw Error("invalid geometry");return mesh(g,new T.BoxGeometry(w,h,d),c,x,y,z)}
function cyl(g,r,h,c,x,y,z){return mesh(g,new T.CylinderGeometry(r,r,h,48),c,x,y,z)}
function ball(g,r,c,x,y,z){return mesh(g,new T.SphereGeometry(r,24,16),c,x,y,z)}
function floor(y){
 const m=mesh(root,new T.PlaneGeometry(span*24,span*24),0x243747,0,y,0)
 m.rotation.x=-pi/2;m.castShadow=false
 const grid=new T.GridHelper(span*6,60,0x658092,0x415569)
 grid.position.y=y+span*.0002;root.add(grid)
}
function build(){
 if(root){
  scene.remove(root);root.traverse(m=>{m.geometry?.dispose();m.material?.dispose()})
 }
 root=group(scene);parts={}
 for(const key of Object.keys(sample(id,p,0).nodes))parts[key]=group()
 const {w,h,d,shape:k}=p,{body:b,wrist:r,lever:l,needle:n,target:q}=parts
 eye=[.8,.49,1];centre=[0,h*.45,0];span=Math.max(h*1.83,w*2.08,d*1.9)
 if(['pickup','shake','tip','slide'].includes(id)){
  if(['case','phone'].includes(k)){
   const phone=k==='phone'
   block(b,w,h,d,phone?steel:0x985937,0,h/2,0)
   if(phone){
    block(b,.93*w,.036*h,.96*d,dark,0,h*.99,0)
    block(b,.28*w,h*.03,d*.02,blue,0,h*1.02,-.42*d)
   }else{
    Object.assign(block(b,w,h*.022,d,dark,0,h*.72,0).material,{polygonOffset:true,polygonOffsetFactor:-1,polygonOffsetUnits:-1})
    block(b,w*.18,h*.26,d*.05,gold,0,h*.7,d*.51)
   }
  }else{
   const bottle=k==='bottle',H=bottle?h*.72:h
   cyl(b,w*.5,H,k==='tin'?red:k==='cell'?blue:bottle?0x236662:ivory,0,H/2,0)
   for(const f of [.055,.935])Object.assign(cyl(b,w*.5,H*.067,k==='cup'?blue:gold,0,H*f,0).material,{polygonOffset:true,polygonOffsetFactor:-1,polygonOffsetUnits:-1})
   if(bottle){
    cyl(b,w*.213,h*.3,0x236662,0,h*.85,0)
    cyl(b,w*.255,h*.09,gold,0,h*.955,0)
   }else if(k==='cup'){
    cyl(b,w*.45,h*.005,dark,0,h,0)
    mesh(b,new T.TorusGeometry(.028,.005,12,40),ivory,0,h*.52,w*.51).rotation.y=pi/2
   }else cyl(b,w*.46,h*.01,steel,0,h,0)
  }
  if(id==='pickup'){
   const top=.66*h+.027
   for(const s of [-1,1]){
    const g=parts[s<0?'left':'right']
    block(g,.014,top,.025,steel,s*.012,top/2,0)
    block(g,.009,.79*h,.024,red,s*.0045,0,0)
   }
   block(r,w*2,.018,.035,blue,0,0,0)
   cyl(r,.019,.061,gold,0,.035,0)
   span=.24+2.1*h;centre=[w*.3,span*.41,0]
  }
  if(id==='tip'){centre=[.46*h,.44*h,0];span=Math.max(h*2.2,w*2.55)}
  if(id==='slide'){
   span=1.13;centre=[0,.27,0];eye=[.36,.4,1]
   block(root,.84,.44145,.55,blue,-.42,.220725,0)
   block(root,.012,.023,.56,gold,-.006,.426,0)
  }
  floor(0)
 }else if(id==='door'){
  const s=p.side,col=k==='wood'?0x965434:k==='locker'?blue:steel
  span=1.58*h;centre=[s*w*.46,h*.49,-w*.27];eye=[-s*.12,.36,1]
  floor(-.008)
  block(b,w,h,d,col,s*w/2,h/2,0)
  for(const f of [.18,.81]){
   cyl(root,d*.62,.14*h,gold,0,h*f,0)
   block(b,.77*w,.268*h,.015,k==='wood'?0x80462d:dark,s*w/2,h*f,d/2)
   block(b,.735*w,.25*h,.017,col,s*w/2,h*f,d/2)
  }
  if(k==='hatch'){
   cyl(b,.205*w,d*.12,blue,s*w/2,.79*h,d*.62).rotation.x=pi/2
   mesh(b,new T.TorusGeometry(.207*w,.016*w,10,48),gold,s*w/2,.79*h,d*.681)
  }
  cyl(l,.028*w,.1*w,steel,0,0,-.045*w).rotation.x=pi/2
  block(l,.18*w,.032*w,.04*w,dark,-s*.09*w,0,0)
  ball(r,.046*w,gold,0,0,0)
 }else if(id==='tick'){
  centre=[0,0,0];span=1.46*w;eye=[.16,.1,1]
  if(k==='dial')block(root,w,h,d,blue,0,0,-d*.66)
  for(const [size,c,z] of [[.5,gold,-.65],[.46,ivory,-.55]])cyl(root,h*size,d*.8,c,0,0,z*d).rotation.x=pi/2
  for(let i=0;i<60;i++){
   const g=group();g.rotation.z=i*pi/30
   block(g,h*.009,h*(i%5?.03:.075),.025*d,dark,0,h*.39,-d*.115)
  }
  block(n,h*.016,h*.45,.06*d,red,0,h*.139,0)
  cyl(n,h*.032,d*.17,dark,0,0,0).rotation.x=pi/2
 }else if(id==='sway'){
  const twig=k==='twig',sgn=twig?1:-1
  centre=[.12*h,sgn*.48*h,0];span=h*1.52;eye=[.45,.13,1]
  if(twig)floor(0)
  else block(root,w*1.25,.03,.05,gold,0,.015,0)
  for(let i=0;i<8;i++){
   const g=parts['bone'+i],L=h/8
   if(twig){
    cyl(g,w*(.39-i*.032),L*1.06,0x745539,0,L/2,0)
    if(i>0)for(const s of [-1,1]){
     const leaf=ball(g,.095,i%2?0x6c925c:0x82b978,s*.086,L*.58,s*.04)
     leaf.scale.set(1.45,.45,.32);leaf.rotation.z=s*.65
    }
   }else for(let j=0;j<16;j++)
    block(g,w/16,L*1.035,d,k==='cloth'?ivory:i===5?gold:red,(j-7.5)*w/16,-L/2,k==='cloth'?.017*Math.sin(j*1.26):0)
  }
 }else{
  centre=[-w*.24,h*.51,0];span=Math.max(1.64*w,1.48*h);eye=[0,0,1]
  block(q,w*.45,h*.58,.04,blue,0,0,0)
  ball(q,Math.min(.15*w,.16*h),gold,0,0,.02)
  if(k==='van'){
   block(b,w,h*.77,d,ivory,0,h*.575,0)
   block(b,.22*w,h*.29,d*1.01,blue,-w*.34,h*.75,0)
   for(const s of [-1,1])cyl(b,h*.18,d*1.03,dark,w*.31*s,h*.18,0).rotation.x=pi/2
  }else{
   block(b,w,h,d,steel,0,h/2,0)
   for(const f of [.07,.93])block(b,w,h*.022,d*1.01,gold,0,h*f,0)
  }
 }
 resize()
}
function resize(){
 const W=canvas.clientWidth,H=canvas.clientHeight
 renderer.setSize(W,H,false)
 const half=span*.5/Math.min(1,W/H)
 Object.assign(camera,{left:-half*W/H,right:half*W/H,top:half,bottom:-half,near:.01*span,far:30*span})
 camera.position.set(...eye).multiplyScalar(4*span).add(new T.Vector3(...centre))
 camera.lookAt(...centre);camera.updateProjectionMatrix()
 sun.position.set(-2*span,4*span,3*span)
 Object.assign(sun.shadow.camera,{left:-span,right:span,top:span,bottom:-span,near:.01*span,far:10*span})
 sun.shadow.camera.updateProjectionMatrix()
 draw()
}
function draw(){
 const {nodes,phase}=sample(id,p,elapsed)
 for(const [k,[x,y,z,Y,X,Z]] of Object.entries(nodes)){
  parts[k].position.set(x,y,z);parts[k].rotation.set(X,Y,Z,'YXZ')
 }
 $('phase').textContent=phase
 $('clock').textContent=elapsed.toFixed(2)+' / '+a.duration.toFixed(2)
 $('scrub').value=1000*elapsed/a.duration
 renderer.render(scene,camera)
}
function buttons(name,items,current,select){
 $(name).replaceChildren(...items.map(([key,title])=>{
  const btn=document.createElement('button')
  btn.textContent=title;btn.className=key===current?'on':''
  btn.setAttribute('aria-pressed',String(key===current));btn.onclick=()=>select(key);return btn
 }))
}
let last
function choose(kind,i=0){
 if(id!==kind)elapsed=0
 id=kind;index=i;a=library[id];p=a.props[index]
 buttons('actions',Object.entries(library).map(([k,v])=>[k,v.title]),id,k=>choose(k))
 buttons('props',a.props.map((v,j)=>[j,v.name]),i,j=>choose(id,j))
 $('label').textContent=['基准','替换 A','替换 B'][index]+'  /  '+p.name
 $('info').textContent=a.contact+'　·　'+a.curve
 history.replaceState(null,'','#'+kind+'/'+index)
 build();last=performance.now()
}
function run(on){playing=on;$('play').textContent=on?'暂停':'播放';last=performance.now()}
$('play').onclick=()=>run(!playing)
$('restart').onclick=()=>{elapsed=0;run(true);draw()}
$('rate').onclick=()=>{speed=speed===1?.25:1;$('rate').textContent=speed===1?'1× 原速':'¼× 慢放'}
$('scrub').oninput=()=>{run(false);elapsed=a.duration*$('scrub').value/1000;draw()}
const [first,i]=location.hash.slice(1).split('/')
choose(Object.hasOwn(library,first)?first:'pickup',[0,1,2].includes(+i)?+i:0)
window.addEventListener('resize',resize)
function frame(now){
 if(playing&&!document.hidden){
  elapsed+=Math.max(0,now-last)*speed/1000
  if(elapsed>a.duration)elapsed%=a.duration
  draw()
 }
 last=now;requestAnimationFrame(frame)
}
requestAnimationFrame(frame)

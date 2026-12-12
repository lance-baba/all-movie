import * as T from 'three'
import {FBXLoader} from 'three/addons/loaders/FBXLoader.js'

import {RoundedBoxGeometry} from 'three/addons/geometries/RoundedBoxGeometry.js'
const w=1280,h=640
const r=new T.WebGLRenderer({antialias:false,preserveDrawingBuffer:true})
r.setSize(w,h);document.body.append(r.domElement)
r.shadowMap.enabled=true;r.shadowMap.type=T.PCFSoftShadowMap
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
function mesh(p,g,m,...xyz){let o=add(p,new T.Mesh(g,m),...xyz);return o}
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
wood.wrapS=wood.wrapT=T.RepeatWrapping;wood.repeat.set(3,2);wood.anisotropy=8
const walnut=mat(0x492920),ebony=mat(0x241a1e),rail=mat(0xc28a49,{metalness:.36,roughness:.36}),oak=mat(0xa4572d),brass=mat(0xffbe69,{metalness:.24,roughness:.22})
const floor=mesh(world,new T.PlaneGeometry(1000,720),mat(0xbbaaa0,{map:wood,roughness:.63}),-145,0,100)
floor.rotation.order='YXZ';floor.rotation.set(-pi/2,-pi/2,0)
const key=add(world,new T.DirectionalLight(0xffd6ad,2.58),-170,255,191)
key.target=group(world,0,136,7);key.castShadow=true
Object.assign(key.shadow.camera,{left:-73,right:73,top:68,bottom:-68,near:90,far:430})
key.shadow.mapSize.set(1536,1536);key.shadow.normalBias=.093;key.shadow.bias=-.00031
const rim=add(world,new T.DirectionalLight(0x8fc9ff,3.55),158,226,-57)
rim.target=key.target
const sky=add(world,new T.HemisphereLight(0xa3cde1,0xc29883,.69))
const darkFill=add(world,new T.DirectionalLight(0x95cdff,.29),0,159,185)
darkFill.target=key.target
const lathe=(pts,n=80)=>new T.LatheGeometry(pts.map(p=>new T.Vector2(...p)),n)
const json=async p=>(await fetch(p)).json()
const clips={stop:(await json('assets/steps.json')).stop,stand:await json('assets/stand.json')}
const lookBook=await json('look.json')
const pos=o=>o.getWorldPosition(V()),rot=o=>o.getWorldQuaternion(Q())
function setRot(o,q){o.quaternion.copy(rot(o.parent).invert().multiply(q))}
function turn(o,axis,a){setRot(o,rot(o).premultiply(Q().setFromAxisAngle(axis,a*d)))}
function aim(b,j,to){
 const p=pos(b),r=Q().setFromUnitVectors(pos(j).sub(p).normalize(),to.clone().sub(p).normalize())
 setRot(b,rot(b).premultiply(r))
}
function ik(P,side,leg,to,pole,weight=1,orient=null){
 const [a,b,c]= (leg?['Thigh','Calf','Foot']:['UpperArm','Forearm','Hand']).map(n=>P.b[side+'_'+n])
 let A=pos(a),B=pos(b),C=pos(c),q=rot(c),m=A.distanceTo(B),n=B.distanceTo(C)
 const target=C.clone().lerp(to,weight)
 let dir=target.clone().sub(A).normalize(),len=Math.min(m+n-.002,Math.max(Math.abs(m-n)+.01,A.distanceTo(target)))
 const span=(len*len+m*m-n*n)/(2*len),bend=Math.sqrt(Math.max(0,m*m-span*span))
 const plane=v=>v.addScaledVector(dir,-v.dot(dir)).normalize()
 const cross=plane(plane(B.clone().sub(A)).lerp(plane(pole.clone()),weight))
 const point=A.clone().addScaledVector(dir,span).addScaledVector(cross,bend)
 aim(a,b,point);aim(b,c,A.addScaledVector(dir,len))
 setRot(c,orient?q.slerp(orient,weight):q)
}
function woven(hue,sat,lum){
 const tex=texcanvas(1024,(c,n)=>{
  c.fillStyle='hsl('+hue+','+sat+'%,'+(lum-7)+'%)';c.fillRect(0,0,n,n)
  for(let j=-2;j<70;j++)for(let i=-1;i<66;i++)for(const a of [-1,1]){
    c.save();c.translate(16*i+8+3.5*a,15*j);c.rotate(.32*a)
    c.fillStyle='hsl('+hue+','+sat+'%,'+(lum-4+rand()*6)+'%)'
    c.beginPath();c.ellipse(0,0,4.4,10,0,0,pi*2);c.fill()
    c.fillStyle='hsl('+hue+','+sat+'%,'+(lum+rand()*6)+'%)'
    c.beginPath();c.ellipse(-1,0,2.9,9,0,0,pi*2);c.fill()
    c.restore()
  }
  for(let i=0;i<125000;i++){c.fillStyle=rand()<.57?'#08000929':'#f1cec818';c.fillRect(rand()*n,rand()*n,1.33,3.8)}
 })
 tex.wrapT=tex.wrapS=T.RepeatWrapping;tex.repeat.set(3,.54);tex.anisotropy=4;return tex
}
async function actor(id,num){
 const obj=await new FBXLoader().loadAsync('assets/'+id+'_Adult_07_facial.fbx')
 const b={},rest={},rig=group(world),bones=[],maps={}
 rig.add(obj)
 let skin
 obj.traverse(o=>{
  if(o.isBone){let name=o.name.replace(/^Bip01_?/,'');b[name]=o;bones.push(o);rest[o.name]=[...o.position.toArray(),...o.quaternion.toArray()]}
  if(o.isSkinnedMesh)skin=o
 })
 const load=new T.TextureLoader()
 await Promise.all(['head_color','body_color','opacity_color','head_normal','body_normal','head_specular','body_specular'].map(async n=>{
  let t=await load.loadAsync('assets/'+num+'_'+n+(n.includes('opacity')?'.png':'.jpg'));if(n.endsWith('color'))t.colorSpace=T.SRGBColorSpace;maps[n]=t
 }))
 skin.material=skin.material.map(old=>{
  let name=old.name.split('_').at(-1)
  return Object.assign(mat(0xffffff,{map:maps[name+'_color'],normalMap:maps[name+'_normal']||null,normalScale:new T.Vector2(.53,-.53),roughness:.78,alphaTest:name==='opacity'?.46:0,side:name==='opacity'?T.DoubleSide:T.FrontSide}),{name})
 })
 if(id==="Male")skin.material.find(m=>m.name==="body").color.set(0x97bfe6)
 skin.castShadow=true;skin.receiveShadow=true;skin.frustumCulled=false
 let morph={},geo=skin.geometry
 let ids=Object.keys(skin.morphTargetDictionary).filter(name=>/EyeBlink|EyeWide|BrowDown|JawOpen|MouthPucker|EyeLookDown|BrowInnerUp|EyeSquint|MouthSmileLeft|MouthSmileRight|MouthFrown|MouthLowerDown/.test(name))
 for(let key in geo.morphAttributes)geo.morphAttributes[key]=ids.map(name=>geo.morphAttributes[key][skin.morphTargetDictionary[name]])
 skin.updateMorphTargets();ids.forEach((n,i)=>morph[n.split('_').at(-1)]=i)
 const P={maps,obj,rig,skin,morph,b,rest,bones,sh:[shadow(0,0,44,80),shadow(0,0,44,80)],bodySh:shadow(0,0,110,132)}
 if(id==='Male'){
  let cap=group(b.Head);setRot(cap,Q());cap.position.add(b.Head.worldToLocal(pos(b.Head).add(V(0,16.2,.4))))
  P.beanie=cap;const knit=woven(12,22,78);knit.repeat.set(1.37,.33)
  const red=mat(lookBook.characters[0].knit,{map:knit,bumpMap:knit,bumpScale:.74,roughness:.94})
  mesh(cap,lathe([[9,-3],[10.4,-1],[10.2,1],[9.8,3],[9.4,4],[8.2,6],[6,7.6],[3,8.4],[0,8.5]],360),red)
  mesh(cap,lathe([[8.4,-3.45],[9.5,-3.64],[10.1,-3.55],[10.5,-3.36],[10.7,-2.92],[10.85,-1.81],[10.89,-.21],[10.75,.3],[10.52,.57],[10.16,.73],[9.7,.6]],360),red)
  cap.scale.set(.90,1,1.06);cap.rotateX(-.055);cap.position.add(V(0,0,0))
  cap.traverse(q=>{if(!q.isMesh)return;q.castShadow=q.receiveShadow=true
   const a=q.geometry.attributes.position
   for(let k=0;k<a.count;k++){const t=Math.atan2(a.getX(k),a.getZ(k)),y=a.getY(k)
    const rib=1+(.008*Math.cos(72*t+.23*Math.sin(4*t-y))+.009*Math.cos(t*12+y*.44))*(.9+.1*Math.sin(7*t))
    a.setXYZ(k,a.getX(k)*rib,y+.21*Math.sin(3*t+y*.33)+.13*Math.sin(7*t+y*.56),a.getZ(k)*rib)}
   q.geometry.computeVertexNormals()})
  
 }
 return P
}
const people=await Promise.all([actor('Male','m013'),actor('Female','f007')])
function pose(P,seq){
 P.rig.position.set(0,0,0);P.rig.quaternion.identity()
 for(const o of P.bones){
  const def=P.rest[o.name]
  o.position.fromArray(def);o.quaternion.fromArray(def,3)
  for(const [name,time,off=0,weight=1] of seq){
   const rows=clips[name][o.name];if(!rows||!weight)continue
   let f=Math.min(rows.length-1,Math.max(0,time*30)),i=Math.floor(f),a=rows[i],b=rows[Math.min(i+1,rows.length-1)]
   let p=V().fromArray(a).lerp(V().fromArray(b),f-i)
   if(o===P.b[''])p.z+=off
   if(o===P.b[''])o.position.lerp(p,weight)
   o.quaternion.slerp(Q().fromArray(a,3).slerp(Q().fromArray(b,3),f-i),weight)
  }
 }
 P.skin.morphTargetInfluences.fill(0)
}

const ax=(axis,a)=>Q().setFromAxisAngle(axis,a*d)
const euler=(yaw,pitch,bank=0)=>Q().setFromEuler(new T.Euler(pitch*d,yaw*d,bank*d,'YXZ'))
let focusDistance=0
function point(x,y,z,a,b,c,fov){focusDistance=Math.hypot(x-a,y-b,z-c);cam.position.set(x,y,z);cam.lookAt(a,b,c);cam.fov=fov;cam.updateProjectionMatrix()}

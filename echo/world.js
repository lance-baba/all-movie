import * as T from './three.js'
import {rail,fuel,works} from './sets.js'
export const colors={cream:0xd2bf9f,brick:0x975443,red:0xb92816,white:0xf3e4bd,blue:0x327077,dark:0x253436,iron:0x656661,gold:0xffaa31,rust:0x773a22,wood:0x995432}
const {cream,brick,red,white,blue,dark,iron,gold,rust,wood}=colors
export function make(id,r,seed){
 const parts=[],labels={},pi=Math.PI
 const rnd=()=>((seed=seed*16807%2147483647)/2147483647)
 const mat=new T.Object3D()
 let detail=false
 function add(type,m,c,x,y,z,w,h,d,rx=0,ry=0,rz=0){
  mat.position.set(x,y,z);mat.rotation.set(rx,ry,rz);mat.scale.set(w,h,d);mat.updateMatrix()
  parts.push({type,m,c,tr:mat.matrix.clone(),detail})
 }
 const box=(...args)=>add('box',...args),bar=(...args)=>box('metal',...args)
 const soft=(...args)=>add('round',...args)
 function pipe(c,x,y,z,r,l,axis='y',m='metal',type='pipe'){
  add(type,m,c,x,y,z,r,l,r,axis==='z'?pi/2:0,0,axis==='x'?pi/2:0)
 }
 function link(c,a,b,r=.032,m='metal'){
  const d=new T.Vector3().fromArray(b).sub(new T.Vector3(...a))
  mat.position.fromArray(a).addScaledVector(d,.5);mat.scale.set(r,d.length(),r)
  mat.quaternion.setFromUnitVectors(new T.Vector3(0,1,0),d.normalize());mat.updateMatrix()
  parts.push({type:'pipe',m,c,tr:mat.matrix.clone(),detail})
 }
 function cable(c,points,r=.017){
  const p=new T.CatmullRomCurve3(points.map(v=>new T.Vector3(...v))).getPoints(25)
  for(let i=1;i<p.length;i++)link(c,p[i-1].toArray(),p[i].toArray(),r)
 }
 function sign(key,txt,sub,bg='#163636',fg='#fae5bb',backlit=false){
  labels[key]={txt,sub,bg,fg,backlit}
 }
 function plate(k,x,y,z,w,h,ry=0){box(k,white,x,y,z,w,h,.036,0,ry)}
 function flange(x,y,z,r,axis='y'){
  pipe(iron,x,y,z,r*1.31,.088,axis)
  for(let j=0;j<8;j++){
   const dx=Math.cos(j*pi/4)*r*1.13,dz=Math.sin(j*pi/4)*r*1.13
   pipe(rust,x+dx,y+(axis==='z'?dz:0),z+(axis==='z'?0:dz),.029,.14,axis,'metal','hex')
  }
 }
 function handle(x,y,z,r,col=red){
  add('ring','metal',col,x,y,z,r,r,r)
  for(let j=0;j<3;j++)bar(col,x,y,z,r*.091,r*1.97,r*.14,0,0,pi*j/3)
  pipe(iron,x,y,z,r*.167,r*.66,'z','metal','hex')
 }
 function cabinet(x,z){
  soft('metal',blue,x,1.11,z,1.43,2.22,.54)
  for(let s of [-1,1]){
   const X=x+.349*s
   soft('metal',iron,X,1.14,z+.282,.68,2.12,.056)
   for(let i=0;i<9;i++)bar(dark,X,1.74+i*.042,z+.315,.5,.019,.026)
   bar(dark,x+s*.13,1.09,z+.35,.054,.26,.056)
  }
  plate('caution',x-.34,1.46,z+.334,.49,.24)
  for(let j=0;j<3;j++)pipe(j===1?red:gold,x+.22+j*.116,1.48,z+.343,.034,.05,'z','lamp')
 }
 function extinguisher(x,z){
  pipe(red,x,.34,z,.115,.63)
  for(let y of [.039,.61,.659])pipe(dark,x,y,z,y>.64?.084:.12,.044)
  pipe(iron,x,.719,z,.036,.124)
  bar(dark,x-.071,.792,z,.23,.036,.071)
  pipe(white,x,.39,z,.116,.236,'y','ceramic')
  cable(dark,[[x,.758,z],[x+.16,.69,z],[x+.15,.28,z]],.017)
 }
 function debris(n,w,d,minX=-w/2){
  const before=detail;detail=true
  for(let k=0;k<n;k++){
   let x=minX+w*rnd(),z=(rnd()-.5)*d
   let s=.015+.117*rnd()**2
   if(k%10===1)box('paper',k%3?cream:white,x,.008,z,.145,.01,.218,0,rnd()*6)
   else if(k%3) add('leaf','paper',[0xb27032,0x723421,0x87814a,0xaa7926][k%4],x,.012,z,s*.44,.011,s,.04,rnd()*6)
   else add('rock','stone',k%2?cream:dark,x,.003,z,s*.73,s*.28,s*.61,0,rnd()*6)
  }
  detail=before
 }
 function ivy(x,y,z,len,dx){
  const before=detail;detail=true
  let last=[x,y,z]
  for(let i=0;i<len;i++){
   let q=[x+Math.sin(i*.7)*.053+i*dx,y-i*.089,z+Math.cos(i*.41)*.061]
   if(i)link(0x4f4928,last,q,.008)
   last=q
   for(let a of [-1,1]){
    const s=.046+rnd()*.107
    add('leaf','paper',[0x5c6528,0x878538,0x42531f,0x515429][Math.floor(rnd()*4)],q[0]+s*a*.42,q[1]-.032,q[2],s*.7,.013,s,1.13,rnd()*4,a*.67)
   }
  }
  detail=before
 }
 function caution(x,y,z,w,h,ry=0){
  box('stripe',white,x,y,z,w,h,.025,0,ry)
 }
 sign('caution','440 V','DANGER   /   HIGH VOLTAGE','#a22e19')
 sign('gauge','@gauge','BAR')
 sign('clock','@clock','NORTH   RAIL')
 sign('stripe','@stripe','')
 const kit={r,rnd,pi,add,box,bar,soft,pipe,link,cable,sign,plate,flange,handle,cabinet,extinguisher,debris,ivy,caution,props:f=>{detail=true;f();detail=false}}
 ;({rail,fuel,works})[id](kit)
 if(parts.some(p=>!p.tr.elements.every(Number.isFinite)||p.tr.determinant()<=0))throw Error('Invalid prop transform')
 return {parts,labels}
}
export function geometries(){
 const round=new T.BoxGeometry(1,1,1,3,3,3)
 const p=round.attributes.position,n=round.attributes.normal
 for(let i=0;i<p.count;i++){
  let v=new T.Vector3().fromBufferAttribute(p,i)
  let inner=v.clone().clampScalar(-.166667,.166667),normal=v.clone().sub(inner).normalize()
  inner.multiplyScalar(2.64).addScaledVector(normal,.06)
  n.setXYZ(i,...normal);p.setXYZ(i,...inner)
 }
 return {box:new T.BoxGeometry(),round,pipe:new T.CylinderGeometry(1,1,1,20),ring:new T.TorusGeometry(1,.084,8,32),hex:new T.CylinderGeometry(1,1,1,6),leaf:new T.OctahedronGeometry(1),rock:new T.IcosahedronGeometry(1)}
}

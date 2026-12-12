import * as T from 'three'
import {kit} from 'tools'

export function harbor(root,look,seed){
 const {box,mesh,cyl,glow,texture,solid,basic,rnd}=kit(root,seed)
 const iron=solid(0x182738), rock=solid(0x212835)
 const lights=basic(0xffbd71);lights.color.multiplyScalar(4.5)
 const windows=texture(256,512,c=>{
  c.fillStyle='#101723';c.fillRect(0,0,256,512)
  for(let i=0;i<30;i++)for(let j=0;j<14;j++){
   c.fillStyle=rnd()<.62?'#151f2e':rnd()<.52?'#ffc386':'#789fb3'
   c.fillRect(5+j*18,3+i*17,10+rnd()*6,7+rnd()*6)
  }
 })
 const glass=new T.MeshBasicMaterial({map:windows})
 for(let i=0;i<45;i++){
  let x=rnd()*190-95,z=-78-rnd()*70,h=5+Math.pow(rnd(),1.7)*29
  box(root,glass,x,h/2,z,5+rnd()*7,h,8)
  if(h>22){cyl(root,iron,x,h+1,z,.085,2);glow(root,x,h+2,z,2,2,0xff3311)}
 }
 box(root,iron,0,.4,-36,180,1.3,5)
 for(let i=-7;i<=7;i++){
  let x=i*6
  box(root,iron,x,1.8,-36,5.95,1.8,3.6)
  cyl(root,iron,x,2.66,-34,.052,4.8)
  box(root,lights,x,5,-34,.53,.16,.32)
  glow(root,x,5,-33.77,6,5,0xff821a,1.6)
  if(i%3===0){
   box(root,iron,x,7,-37,1.1,14,1)
   box(root,iron,x+1.8,12,-37,9,.7,.7)
   box(root,iron,x+3.3,15,-37,11,.35,.35).rotation.z=.57
   glow(root,x+7.8,18,-37,1.7,1.7,0xff450b)
  }
 }
}
// The coast and port own their scenery only. Lighting, water and optics are shared.
export function coast(root,look,seed){
 const {mesh,rnd}=kit(root,seed)
 const slate=new T.MeshStandardMaterial({color:0x252f38,flatShading:true})
 const geo=new T.DodecahedronGeometry(1,1)
 for(let i=0;i<115;i++){
  const x=rnd()*180-90
  const r=mesh(root,geo,slate,x,-1,-75-rnd()*95)
  r.scale.set(9,1+Math.abs(x)*.19+4*rnd()+4*Math.sin(x*.17),13)
  r.rotation.y=rnd()*6
 }
 for(let i=0;i<62;i++){
  let o=mesh(root,geo,slate,-24+rnd()*20,-1.5,-34+rnd()*7)
  o.scale.set(2+rnd()*2,1.5+rnd()*3,2+rnd()*2)
  o.rotation.set(rnd(),rnd(),rnd())
 }
}

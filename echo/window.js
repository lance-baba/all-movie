// A wire-reinforced pane seated just above the panic bar. The trace is on the far side.
import * as T from './three.js'
export function windowInDoor(parts,mat,labels,scene){
 const bar=(x,y,w,h,c=0x5f4b37,d=.045)=>{
  parts.push({type:'round',m:'metal',c,tr:new T.Matrix4().makeScale(w,h,d).setPosition(x,y,-11.601),detail:false})
 }
 const y=1.379
 for(let s of [-1,1]){
  bar(0,y+s*.213,.757,.046)
  bar(s*.355,y,.048,.394)
  for(let k of [-1,1])bar(.3*k,y+s*.215,.019,.018,0x9f835a,.058)
 }
 labels.pane={txt:' ',sub:' ',backlit:false}
 const m=mat('pane')
 m.uniforms.lit.value=.35
 const pane=new T.Mesh(new T.PlaneGeometry(.68,.394),m)
 pane.position.set(0,y,-11.592)
 scene.add(pane)
 const w=768,h=448
 const cv=document.createElement('canvas');cv.width=w;cv.height=h
 const ctx=cv.getContext('2d')
 let seed=913,rand=()=> (seed=seed*16807%2147483647)/2147483647
 const gradient=ctx.createRadialGradient(400,197,14,403,238,390)
 gradient.addColorStop(0,'#95ac9f');gradient.addColorStop(.65,'#52686b');gradient.addColorStop(1,'#18252a')
 ctx.fillStyle=gradient;ctx.fillRect(0,0,w,h)
 for(let i=0;i<870;i++){
  const x=rand()*w,r=rand()*3,z=rand()*h
  ctx.fillStyle='#bdcabd20';ctx.fillRect(x,z,r*.62,Math.min(210,r*rand()*50))
  ctx.fillStyle='#14242d66';ctx.beginPath();ctx.ellipse(x,z,r,r*1.4,0,0,7);ctx.fill()
 }
 const before=ctx.getImageData(0,0,w,h)
 ctx.clearRect(0,0,w,h)
 ctx.translate(356,263);ctx.rotate(-.24)
 ctx.fillStyle='#0b1820'
 for(const [x,z,a,b,angle] of [[3,4,49,49,.11],[17,30,35,30,-.5],[-33,-67,11,29,-.23],[-13,-79,11,36,-.082],[10,-76,10,34,.054],[32,-60,10,27,.19],[-50,-6,20,29,-.53],[-74,-22,12,24,-.81]]){
  ctx.beginPath();ctx.ellipse(x,z,a,b,angle,0,7);ctx.fill()
 }
 ctx.resetTransform()
 const mask=ctx.getImageData(0,0,w,h)
 const pixels=ctx.createImageData(w,h),contact=ctx.createImageData(w,h)
 for(let i=0;i<w*h;i++){
  const x=i%w,z=Math.floor(i/w),wire=(x-z+w*4)%49<2||(x+z)%49<2
  let weight=0
  for(let j=0;j<11;j++)weight+=mask.data[4*(i+Math.round(rand()*13-6)+w*Math.round(rand()*13-6))+3]||0
  const f=weight/2805*(.64+.21*rand()),noise=rand()*29-14.5
  for(let c=0;c<3;c++){
   const a=(before.data[i*4+c]+noise)*(wire?.48:1)
   pixels.data[i*4+c]=a;contact.data[i*4+c]=a*(1-f)
  }
  pixels.data[i*4+3]=contact.data[i*4+3]=255
 }
 function texture(img){
  const a=document.createElement('canvas');a.width=w;a.height=h;a.getContext('2d').putImageData(img,0,0)
  return new T.CanvasTexture(a)
 }
 const plain=texture(pixels),print=texture(contact)
 return t=>{
  m.uniforms.albedo.value=t>=87.26&&t<156?print:plain
  m.uniforms.lit.value=.25+.11*Math.cos(t*2.55)
 }
}

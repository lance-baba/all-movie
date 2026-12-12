// Extracted from cinema/sea.js used in 等一分钟. One unit = one meter.
import * as T from 'three'
export function ferry(){
const boat=new T.Group()
const V=T.Vector3,pi=Math.PI
const paint=color=>new T.MeshStandardMaterial({color,roughness:.68})
const glow=color=>new T.MeshBasicMaterial({color})
const red=paint(0xb9361e),cream=paint(0xffedc0),iron=paint(0x182433),wood=paint(0x915239),brass=paint(0xd39041),glass=glow(0xffb35a)
function part(geometry,material,x=0,y=0,z=0){
 const obj=new T.Mesh(geometry,material)
 obj.position.set(x,y,z)
 boat.add(obj)
 return obj
}
function box(m,x,y,z,w,h,d){return part(new T.BoxGeometry(w,h,d),m,x,y,z)}
function rod(m,a,b,r=.014){
 const start=new V(...a),end=new V(...b),mid=start.clone().lerp(end,.5)
 const obj=part(new T.CylinderGeometry(r,r,start.distanceTo(end),10),m,...mid)
 obj.quaternion.setFromUnitVectors(new V(0,1,0),end.sub(start).normalize())
 return obj
}
function rope(m,points,r=.009){
 part(new T.TubeGeometry(new T.CatmullRomCurve3(points.map(p=>new V(...p))),30,r,5),m)
}
function edge(u,s,h){
 const bow=Math.pow(u,5)
 return [-2.25+4.6*u+.32*h*bow,h+.28*bow,s*(.72+.18*Math.sin(u*pi)-.71*bow)*(.77+.35*h)]
}
for(const s of [-1,1]){
 for(const [low,high,m] of [[-.55,.52,red],[.52,.56,cream],[.56,.68,iron],[.68,.72,wood]]){
 const pos=[],idx=[]
 for(let i=0;i<=40;i++){
  for(const h of [low,high])pos.push(...edge(i/40,s,h))
  const j=2*i
  if(i)idx.push(j-2,j-1,j,j,j-1,j+1)
 }
 const geo=new T.BufferGeometry()
 geo.setAttribute('position',new T.Float32BufferAttribute(pos,3));geo.setAttribute("uv",new T.Float32BufferAttribute(Array.from({length:82},(_,i)=>[Math.floor(i/2)/40,i%2]).flat(),2));geo.setIndex(idx);geo.computeVertexNormals()
 m.side=T.DoubleSide
 part(geo,m)
 }
 let rail=[]
 for(let i=0;i<=12;i++){
  let foot=edge(i/12,s,.72),top=[foot[0],foot[1]+.29,foot[2]]
  rod(iron,foot,top)
  rail.push(top)
 }
 rope(brass,rail,.018)
 for(let u of [.14,.43,.72]){
 let [x,y,z]=edge(u,s,.51)
 part(new T.TorusGeometry(.178,.068,10,32),iron,x,y,z+s*.065)
 rod(wood,[x,y+.15,z+s*.065],[x,y+.51,z])
 }
 for(let i=0;i<4;i++)box(glass,-.18+.355*i,1.54,s*.602,.283,.419,.019)
 rope(iron,[[-2.18,1,s*.66],[-1.24,1.72,s*.35],[.09,3.62,0]],.009)
 rod(iron,[.09,3.47,0],[2.33,1.2,0],.008)
}
box(red,-2.25,.12,0,.04,1.01,1.34)
box(iron,-2.27,.613,0,.07,.115,1.49)
box(wood,-.42,.65,0,3.71,.08,1.35)
box(cream,.35,1.19,0,1.55,1.12,1.19)
box(iron,.35,1.54,0,1.57,.52,1.2)
for(let s of [-1,1])for(let i=-1;i<=1;i++)box(glass,.35+s*.792,1.54,i*.369,.024,.4,.296)
box(cream,.35,1.85,0,1.82,.129,1.45)
box(red,.35,1.934,0,1.87,.066,1.5)
rod(iron,[-.77,.67,0],[-.77,2.14,0],.156)
rod(red,[-.77,1.88,0],[-.77,2.04,0],.169)
rod(iron,[.09,1.92,0],[.09,3.79,0],.033)
rod(iron,[.09,3.03,-.66],[.09,3.03,.66],.021)
rod(brass,[-2,.66,0],[-2,2.42,0],.028)
rope(iron,[[-2,2.42,0],[-1,2.58,0],[.09,3.52,0]])
for(let j=0;j<5;j++)box(wood,-1.57,.755+j*.097,.28,.7,.08,.6)
const bulb=glow(0xffeb93)
part(new T.SphereGeometry(.076,16,12),bulb,.09,3.53,0)
const cv=document.createElement('canvas')
cv.width=cv.height=128
const ctx=cv.getContext('2d'),gradient=ctx.createRadialGradient(64,64,0,64,64,64)
for(let i=0;i<=10;i++)gradient.addColorStop(i/10,'rgba(255,255,255,'+Math.exp(-i*.64)+')')
ctx.fillStyle=gradient;ctx.fillRect(0,0,128,128)
const tex=new T.CanvasTexture(cv)
function halo(x,y,z,size){
 const obj=new T.Sprite(new T.SpriteMaterial({map:tex,depthWrite:false,blending:T.AdditiveBlending,color:0xffa137}))
 obj.position.set(x,y,z);obj.scale.setScalar(size);boat.add(obj);return obj
}
const flash=halo(.09,3.53,.09,2.25)
halo(.38,1.56,.69,2).material.opacity=.58
halo(-.54,1.56,0,1.75).material.opacity=.54
let seed=88
function random(){
 seed=seed*16807%2147483647
 return seed/2147483647
}
const surface=document.createElement('canvas')
surface.width=1024;surface.height=512
const brush=surface.getContext('2d')
brush.fillStyle='white';brush.fillRect(0,0,1024,512)
for(let i=0;i<18500;i++){
 brush.fillStyle='rgba(42,23,18,'+random()*.32+')'
 brush.fillRect(random()*1024,random()*512,random()*4,random()*14)
}
for(let i=0;i<280;i++){
 brush.fillStyle='rgba(24,17,19,.24)'
 brush.fillRect(random()*1024,512-random()*180,random()*11,180)
}
red.map=new T.CanvasTexture(surface)
const droplets=new T.BufferGeometry()
const points=new Float32Array(600*3)
droplets.setAttribute('position',new T.BufferAttribute(points,3))
const spray=new T.Points(droplets,new T.PointsMaterial({size:.039,color:0xd8f3ff,transparent:true,opacity:.66,depthWrite:false}))
boat.add(spray)
const seeds=Array.from({length:600},()=>[random(),random(),random()])
function animate(t){
 seeds.forEach(([a,b,c],i)=>{
  const phase=(a+t*(.63+c*.65))%1
  points[3*i]=1.93-phase*(1.1+3.8*b)
  points[3*i+1]=.02+phase*(1-phase)*c*(1.2-b)-.04*Math.sin(t*3)
  points[3*i+2]=(.55+phase*.61+b*.12)*(i%2?1:-1)
 })
 droplets.attributes.position.needsUpdate=true

 flash.material.opacity=.7+.2*Math.cos(t*2)
}
glass.color.multiplyScalar(3.6)
bulb.color.multiplyScalar(6)
return {model:boat,animate}
}

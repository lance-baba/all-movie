const exposed=(obj)=>obj.traverse(o=>{if(o.isMesh)o.castShadow=o.receiveShadow=true})
const strand=(root,pts,width,m)=>mesh(root,new T.TubeGeometry(new T.CatmullRomCurve3(pts),Math.max(20,pts.length),width,6),m)
function panel(root,fn,matl,N=80,H=14){
 const geo=new T.PlaneGeometry(1,1,N,H),attr=geo.attributes.position
 for(let i=0;i<attr.count;i++){
   const u=i%(N+1)/N,v=Math.floor(i/(N+1))/H
   const p=fn(u,v)
   attr.setXYZ(i,p.x,p.y,p.z)
 }
 geo.computeVertexNormals();matl.side=T.DoubleSide
 const o=mesh(root,geo,matl)
 return o
}
const bronze=mat(0xcd9258,{roughness:.38,metalness:.43}),zip=mat(0x241c1a,{roughness:.54}),rubber=mat(0x10141a,{roughness:.71})
const weathered=texcanvas(512,(c,n)=>{
 c.fillStyle='#e4e4e4';c.fillRect(0,0,n,n)
 for(let i=0;i<27000;i++){
   const x=rand()*n,y=rand()*n
   c.fillStyle=rand()<.5?'#ffffff67':'#150d0c63'
   c.fillRect(x,y,.64+rand()*2,rand()*6)
 }
 for(let i=0;i<200;i++){
  const x=rand()*n,y=rand()*n
  c.fillStyle='#1f1b1a42'
  for(let j=0;j<15;j++)c.fillRect(x+rand()*13,y+rand()*8,rand()*3,rand()*5)
 }
})
function jacket(P,g){
 const item=lookBook.characters[g],b=P.b
 const join=group(b.Spine2)
 join.position.copy(b.Spine2.worldToLocal(pos(b.Neck)))
 setRot(join,Q())
 const canvas=color=>mat(color,{map:weathered,bumpMap:weathered,bumpScale:.32,roughness:.74})
 const trim=canvas(item.shell)
 // Hood rolls down the back. Pale reverse of the storm flap faces outward.
 const hood=(u,v)=>{
   const a=1.51+u*(2*pi-3.02),f=Math.cos(a),q=Math.sin(a)
   const w=11.5+5*Math.sin(v*pi)+1*v+.55*Math.sin(a*7-v*5)
   return V(q*w,1-5*f-v*(15-2*f)+.77*Math.cos(a*4+v*5),f*(w+1)-1+g*2)
 }
 panel(join,hood,trim)
 strand(join,Array.from({length:70},(_,j)=>hood(j/69,0)),.21,trim)
 if(!g){
  jersey(P.beanie.children[0].material,true)
  const inner=mesh(join,lathe([[0,-18],[12,-14],[9.4,-6],[8,-2],[7.4,-1],[6,-1],[5,-4],[5,-7]]),mat(0x121820,{roughness:1}))
  inner.scale.z=1.04
  const folded=mesh(join,lathe([[6,1],[9,3],[10,3.6],[12,2.5],[12,-3],[10,-9],[7,-9]]),trim)
  folded.position.z=-2.4;folded.scale.z=1.06
  const a=folded.geometry.attributes.position
  for(let i=0;i<a.count;i++)a.setY(i,a.getY(i)-12*s(2,10,a.getZ(i)))
  folded.geometry.computeVertexNormals()
 }
 for(const side of [-1,1]){
   const flap=(u,v)=>{
    const a=.012+2.54*u,sa=Math.sin(a),ca=Math.cos(a)
    const w=10.4+v*(3.3+1.5*sa)+1.33*Math.sin(pi*u)+.38*Math.sin(u*12+v)
    return V(side*sa*w,2.7-5*ca-v*(8-2*sa)-Math.pow(1-u,5)*(7+2*v)+.59*Math.sin(u*9)-g*7-4*s(.72,1,u),ca*(w-1)+2.6+g*2.9+(1-u)*v*2)
   }
   panel(join,flap,canvas(item.collar),42,12)
   // Turn under the outer edge so the cloth meets the chest without an open seam.
   panel(join,(u,v)=>{
    let pt=flap(u,1)
    pt.y-=v*6;pt.x*=1-.15*v;pt.z-=5.4*v
    return pt
   },trim,36,8)
   strand(join,Array.from({length:39},(_,i)=>flap(i/38,0)),.18,trim)
   const edge=Array.from({length:38},(_,i)=>flap(i/37,1))
   strand(join,edge,.25,trim)
   strand(join,edge.map(p=>p.clone().add(V(0,-.44,0))),.091,bronze)
   const stud=flap(.38,.78)
   const snap=mesh(join,new T.TorusGeometry(.42,.12,9,22),bronze,...stud.toArray())
   snap.rotation.y=side*.68;snap.rotation.x=-.48
   const disk=mesh(snap,new T.CircleGeometry(.37,24),zip,0,0,.01)
 }
 if(g){
  const knitted=woven(39,22,78);knitted.repeat.set(1.58,.34)
  const wool=mat(item.wool,{map:knitted,bumpMap:knitted,bumpScale:.74,roughness:.95})
  jersey(wool,false)
  const scarf=group(join,0,1.25,1.6)
  const foundation=mesh(scarf,lathe([[4,2],[6,2.2],[7,1],[7.8,-4],[10.5,-14],[8,-18],[4,-16],[4,2]]),wool)
  foundation.scale.z=1.22
  for(let j=0;j<2;j++){
    const wrap=(u,v)=>{
     const a=u*pi*2,q=Math.cos(a),r=Math.sin(a)
     let w=(6.94+j*2.16)+3.12*Math.sin(pi*v)+.21*Math.sin(6*a+v*4)+.19*Math.sin(16*a+v*5)+.104*Math.sin(58*a+v*4)
     return V(w*r,5.1-11*v-3.21*j-2.31*q+(j?1:-1)*3.9*r+.57*Math.cos(a*4+v),w*q+1.4+2.03*j)
    }
    panel(scarf,wrap,wool,288,32)
    const edge=Array.from({length:96},(_,k)=>wrap(k/95,.038))
    strand(scarf,edge,.16,wool)
    panel(scarf,(u,v)=>{
      const p=wrap(u,.035)
      p.y-=3*v-.32*Math.sin(v*pi);p.z*=1-.45*v;p.x*=1-.45*v
      return p
    },wool,108,10)
  }
 }
 // Small strands break up the outline of the hair without following the camera.
 const hair=group(b.Head)
 setRot(hair,Q())
 // Dark velvet behind the lip gap. Neutral mesh has an open rear wall.
 const cavity=mesh(hair,new T.SphereGeometry(1,36,20),flat(0x240d0f),0,g?1.73:2.3,g?8.26:8.73)
 cavity.scale.set(2.75,1.38,1.22)
 // Thin strips taper to the ends. A single batched mesh for each head.
 let points=[],colours=[],faces=[]
 const fibre=(pts,r,c)=>{
   const curve=new T.CatmullRomCurve3(pts)
   let offset=points.length/3
   for(let i=0;i<=16;i++){
     const f=i/16,q=curve.getPoint(f),along=curve.getTangent(f)
     const width=r*(1.-.83*f*f),side=along.clone().cross(Z).normalize()
     for(const t of [-1,1]){
       points.push(...q.clone().addScaledVector(side,t*width).toArray())
       colours.push(...c.toArray())
     }
     if(i){let a=offset+i*2; faces.push(a-2,a-1,a,a-1,a+1,a)}
   }
 }
 for(const side of [-1,1])for(let i=0;i<(g?142:360);i++){
    const age=rand(),q=rand(),n=rand(),a=rand(),loose=i<29
    const pt=(x,y,z)=>V(side*x,y,z)
    const pts=g?[
      pt(1.4+2*q,18.1,5.8),pt(4.23+q,16.1+q,6.1+1.25*n),
      pt(5.94+1.0*q-1.42*(+loose)*age,12.4+a*.52,6.28+1.3*n+age*(+loose)*1.65),
      pt(6.65+.88*q-1.27*age*(+loose),8.73+n,4.2+n*1.9+age*(+loose)*3.9),
      pt(7.15+.59*q,loose?4.81-3.54*q:8.3-age*2.4,2.23+3.74*n+2.2*age*(+loose)),
      pt(7.4+.59*q+1.3*Math.sin(a*4),loose?-3.4+6.77*q:6.8-age*4.15,.74+4.2*n+3.13*age*(+loose))]:[
      pt(5.9,15.46,4.2),pt(7.24+.79*q,13.86,1.32+5.19*n),
      pt(7.76+.42*q,11.19,1.15+4.87*n),
      pt(7.56+.38*q,9.79+age,1.36+4.21*n),
      pt(7.23+.67*q,5.92+4.68*age+1.43*n,1.12+n*3.82)]
    const colour=new T.Color(g?0x311d15:(!g&&a<.112?0x928475:0x302220)).multiplyScalar(.41+.95*rand())
    fibre(pts,g?(loose?.018:.017):.042,colour)
 }
 const tuft=new T.BufferGeometry()
 tuft.setAttribute('position',new T.Float32BufferAttribute(points,3))
 tuft.setAttribute('color',new T.Float32BufferAttribute(colours,3))
 tuft.setIndex(faces);tuft.computeVertexNormals()
 const normals=tuft.attributes.normal
 for(let i=0;i<normals.count;i++){
    const v=V(points[i*3],points[i*3+1]-10,points[i*3+2]).normalize()
    normals.setXYZ(i,...v.toArray())
 }
 mesh(hair,tuft,mat(0xffffff,{vertexColors:true,side:T.DoubleSide,roughness:.84,transparent:true,opacity:.75,depthWrite:false}))
 exposed(join)
}
people.forEach(jacket)
const radios=await json('assets/radio.json')
const handset=group(world)
box(handset,0,1.35,0,3.52,14.4,4.44,rubber,.92)
box(handset,0,6.78,0,3.64,3.8,4.62,mat(0x24272c),.41)
for(let k=0;k<5;k++)box(handset,0,5.55+.54*k,2.32,2.61,.26,.09,rubber,.042)
for(let i of [-1,1])cyl(handset,.85*i,8.85,0,.51,.52,.98,zip)
cyl(handset,.85,12.84,0,.32,.44,8.36,rubber)
cyl(handset,.85,9.88,0,.47,.51,2.1,rubber)
cyl(handset,.85,16.61,0,.333,.331,.115,bronze)
box(handset,-1.8,6.56,0,.32,1.41,1.46,ebony,.1)
exposed(handset)
const soles=[shadow(0,0,33,57),shadow(0,0,33,57)]
shadow(0,0,110,70,.77).position.y=.06
// Stage is built in room coordinates. The backplate stays fixed behind the set.
const setMap=await new T.TextureLoader().loadAsync('assets/set.png')
setMap.colorSpace=T.SRGBColorSpace
setMap.repeat.set(1,.492)
const stage=group(world)
const wall=mesh(stage,new T.PlaneGeometry(652,326),flat(0xffffff,{map:setMap}),0,115,-187)
floor.position.set(0,-.08,0);floor.material.color.set(0xb6a58d)
floor.material.roughness=.73;floor.material.color.set(0x574944);wood.repeat.set(1.65,1.14)
for(let j=0;j<3;j++)box(stage,0,1+j*2,-182,658,2.06,6-j*1.4,j===1?walnut:ebony)
const pool=shadow(0,-104,830,311,.91);pool.position.y=.02
stage.attach(pool)
const L=lookBook.lighting
for(const [lamp,spec] of [[key,L.key],[rim,L.rim],[darkFill,L.window]]){
 lamp.color.set(spec.color);lamp.intensity=spec.power
}
sky.color.set(L.fill.color);sky.groundColor.set(L.fill.floor);sky.intensity=L.fill.sky
function room(g){
 const style=lookBook.characters[g],az=d*style.roomAzimuth
 stage.rotation.y=az;lantern.visible=!!g
 setMap.offset.y=g?.004:.504
 const fixed=p=>V(...p).applyAxisAngle(Y,az)
 key.position.copy(fixed(style.faceLight))
 rim.position.copy(fixed(L.rim.position))
 darkFill.position.copy(fixed(L.window.position))
 return az
}
// A practical at the same mounting point for every lighthouse lens.
const lantern=group(stage,-55,163,-94)
const iron=mat(0x261b16,{metalness:.58,roughness:.38})
const post=box(lantern,0,-31,-10,10,264,10,mat(0x8a6d5c,{map:wood,roughness:.73}),.37)
for(const h of [-11,10]){
 box(lantern,0,h,-4,2.1,1.6,9,iron,.25)
 cyl(lantern,0,h,0,4,4,1.2,iron)
}
const bulb=mesh(lantern,new T.SphereGeometry(5.72,40,30),flat(0xffdda4))
bulb.material.color.multiplyScalar(2.9);bulb.scale.set(.85,1.8,.85)
for(const y of [-10,-6,-1,5,10])mesh(lantern,new T.TorusGeometry(5.55,.23,8,42),iron,0,y,0).rotateX(pi/2)
for(let k=0;k<8;k++)cyl(lantern,Math.cos(k*pi/4)*5.48,0,Math.sin(k*pi/4)*5.48,.21,.21,20,iron)
cyl(lantern,0,11,0,3.2,7.41,3,iron)
cyl(lantern,0,12.9,0,3.1,3.1,1.5,bronze)
cyl(lantern,0,-11,0,5.9,3.1,2.2,iron)
glow(lantern,0,0,6.7,53,0xff8d28,.89)
glow(lantern,0,0,6.8,17,0xffc257,1.68)
const practical=add(lantern,new T.PointLight(0xff902f,3300,176,1.9),0,0,7)
for(const y of [-158,-92,-25,17]){
 box(lantern,0,y,-10,10.4,3,10.4,iron,.32)
 for(let x of [-3.3,3.3])cyl(lantern,x,y,-4.7,.41,.41,.47,bronze).rotateX(Math.PI/2)
}
box(lantern,0,-157,-10,13,12,13,iron,.4)
const baseShade=shadow(0,0,48,60,.9)
lantern.add(baseShade);baseShade.position.set(0,-162.84,-10)

import * as T from 'three'
// Curved, tapered strands. The centre line lives in head space. Only the cross
// section faces the camera. Shading follows the tangent and the local lights.
const V=(...v)=>new T.Vector3(...v), up=V(0,1,0),across=V(1,0,0),tau=2*Math.PI
const clamp=x=>Math.min(1,Math.max(0,x))
const mix=(a,b,t)=>a+(b-a)*t
const vert=`
attribute vec3 tangentDir;
attribute vec4 strand;
varying vec3 direction,body,viewPos;
varying vec4 paint;
uniform float targetHeight;
void main(){
 vec3 p=(modelViewMatrix*vec4(position,1.)).xyz;
 vec3 t=normalize(normalMatrix*tangentDir);
 vec3 right=normalize(cross(normalize(-p),t));
 float px=-2.*p.z/(projectionMatrix[1][1]*targetHeight);
 float halfSize=max(.71*px,abs(strand.x));
 p+=right*sign(strand.x)*halfSize;
 paint=vec4(sign(strand.x),min(1.,abs(strand.x)/halfSize)*strand.y,strand.zw);
 direction=t;body=normalize(normalMatrix*normal);viewPos=p;
 gl_Position=projectionMatrix*vec4(p,1.);
}`
const frag=`
varying vec3 direction,body,viewPos;
varying vec4 paint;
uniform vec3 pigment;
uniform vec3 lights[3],power[3];
void main(){
 vec3 V=normalize(-viewPos),T=normalize(direction),N=normalize(body);
 vec3 color=pigment*vec3(.36,.42,.57);
 float alias=abs(paint.x);
 float edge=1.-max(dot(N,V),0.);
 for(int i=0;i<3;i++){
  vec3 L=normalize(mat3(viewMatrix)*lights[i]);
  vec3 H=normalize(V+L);
  float nl=dot(N,L);
  float tl=dot(T,L);
  float forward=pow(max(0.,dot(-V,L)),2.);
  float scatter=sqrt(max(0.,1.-tl*tl));
  float fade=smoothstep(-.46,.62,nl);
  float gloss=dot(T,H)+.092+.075*(paint.z-1.);
  float soft=exp(-37.*gloss*gloss);
  float sharp=exp(-193.*(gloss-.17)*(gloss-.17));
  float spec=soft*.014+sharp*.009;
  float transmit=forward*pow(edge,2.5)*(.17+.83*paint.w);
  color+=power[i]*(pigment*scatter*(.38*max(nl,0.)+.085*fade+2.3*transmit)
                       +spec*fade*(.28+.72*max(nl,0.))+vec3(.056,.035,.019)*transmit);
 }
 color*=paint.z*(.78+.22*paint.w);
 float a=paint.y*(1.-smoothstep(.44,1.,alias));
 if(a<.006)discard;
 gl_FragColor=vec4(color,a);
}`
export function makeGroom(parent,style,{lights,targetHeight}){
 const cfg=style,root=new T.Group()
 root.name='Hair';root.scale.fromArray(cfg.scale);root.position.fromArray(cfg.offset);parent.add(root)
 let seed=cfg.seed
 const rnd=()=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296)
 const rn=()=>rnd()*2-1
 const centre=V(...cfg.centre)
 const directions=lights.map(()=>V()),power=lights.map(()=>V())
 function sync(){
  lights.forEach((l,i)=>{
   directions[i].copy(l.position).sub(l.target.position).normalize()
   power[i].fromArray(l.color.toArray()).multiplyScalar(l.intensity)
  })
 }
 const uniforms={pigment:{value:V(...cfg.tint)},lights:{value:directions},power:{value:power},targetHeight:{value:targetHeight}}
 const stats={guides:cfg.rows.length,curves:0,triangles:0}
 function batch(type){
  const ps=[],ns=[],ts=[],params=[],faces=[]
  function add(points,width,brightness,opacity,frizz,steps,cut=1,tail=false){
   const path=new T.CatmullRomCurve3(points),origin=ps.length/3
   const last=V(),q=V(),t=V(),n=V(),next=V()
   stats.curves++
   path.getPoint(0,q);last.copy(q)
   for(let j=0;j<=steps;j++){
    const a=j/steps
    path.getPoint(Math.min(1,(j+1)/steps)*cut,next)
    t.subVectors(next,last).normalize()
    const b=tail?Math.min(cfg.tail.length-1.0001,(cfg.tail.length-1)*a*cut):0,k=Math.floor(b)
    if(tail){
     const c=cfg.tail[k],d=cfg.tail[k+1]
     n.set(mix(c[0],d[0],b-k),mix(c[1],d[1],b-k),mix(c[2],d[2],b-k))
     n.y=cfg.tie[1]+(n.y-cfg.tie[1])*cfg.length
     n.subVectors(q,n)
     if(n.lengthSq()<.001)n.set(0,0,-1)
    }else n.subVectors(q,centre)
    n.normalize()
    const ramp=tail?1:clamp((a-.012)/(type===0?.189:.145))
    const shaft=cfg.width*width*(.13+.87*ramp)*(1-.94*Math.pow(a,tail?6:3.7))
    for(let side of [-1,1]){
     ps.push(q.x,q.y,q.z);ns.push(n.x,n.y,n.z);ts.push(t.x,t.y,t.z)
     params.push(side*shaft,opacity*(tail?1:ramp*ramp*(3.-2.*ramp)),brightness,frizz)
    }
    if(j){const a=origin+2*j;faces.push(a-2,a-1,a,a-1,a+1,a)}
    last.copy(q);q.copy(next)
   }
  }
  function finish(){
   const geo=new T.BufferGeometry()
   for(const [name,values,num] of [['position',ps,3],['normal',ns,3],['tangentDir',ts,3],['strand',params,4]]){
    geo.setAttribute(name,new T.Float32BufferAttribute(values,num))
   }
   geo.setIndex(faces);geo.computeBoundingSphere()
   stats.triangles+=faces.length/3
   const shader=new T.ShaderMaterial({vertexShader:vert,fragmentShader:frag,uniforms,side:T.DoubleSide,transparent:true,depthWrite:type===0})
   shader.forceSinglePass=true
   const o=new T.Mesh(geo,shader)
   o.name=['Undercoat','Individual strands','Loose ends'][type]
   o.renderOrder=type+1;root.add(o)
  }
  return {add,finish}
 }
 function guide(side,q){
  const i=Math.min(Math.floor(q),cfg.rows.length-2),f=q-i
  return cfg.rows[i].map((coord,k)=>{
   const p=V(...coord).lerp(V(...cfg.rows[i+1][k]),f)
   p.x=p.x*side+cfg.part*Math.exp(-.11*Math.max(0,q-2)**2-.21*k*k)*Math.min(1,q)
   return p
  })
 }
 // Back the guiding curves with a continuous inner layer. This fills narrow
 // gaps near the part even at glancing angles without thickening fine strands.
 function comb(side,q,k,p){
   const t=k/6
   if(q<9){
    const top=Math.sin(Math.PI*Math.min(1,t*1.9))*Math.min(1,q)*.82
    p.x+=side*top*(.31*Math.sin(q*1.06+side*.8)+.09*Math.sin(q*3.15))
    p.y+=top*(.16*Math.cos(q*2.1-side)+.07*Math.cos(q*3.73+side))
    p.z+=top*(.28*Math.sin(q*2.18-side)+.18*Math.cos(q*3.86+side))
   }
   return p
 }
 const alongRoot=new T.ShaderMaterial({
   uniforms:{pigment:uniforms.pigment},side:T.DoubleSide,transparent:true,depthWrite:false,
   vertexShader:`varying vec2 v;
    void main(){v=uv;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}`,
   fragmentShader:`uniform vec3 pigment;varying vec2 v;
    void main(){
     float wisps=sin(v.y*851.3)*.006+sin(v.y*357.9)*.009+cos(v.y*2990.)*.006;
     float coverage=smoothstep(.045,.206,v.x+wisps);
     gl_FragColor=vec4(pigment*.4,coverage);
    }`
 })
 alongRoot.forceSinglePass=true
 const backing=new T.MeshBasicMaterial({color:new T.Color(...cfg.tint).multiplyScalar(.41),side:T.DoubleSide})
 for(const side of [-1,1]){
   const L=140,W=38,buffer=new T.PlaneGeometry(1,1,W,L),p=buffer.attributes.position
   for(let i=0;i<=L;i++){
    const q=(cfg.rows.length-1)*i/L,coords=guide(side,q)
    const path=new T.CatmullRomCurve3(coords.map((pt,k)=>comb(side,q,k,pt)))
    for(let j=0;j<=W;j++){
      const u=j/W,v=path.getPoint(u),n=v.clone().sub(centre).normalize()
      v.addScaledVector(n,-(.19+.29*Math.pow(1.-u,12)))
      if(q<4)v.x-=side*.15*Math.pow(1-u,10)
      p.setXYZ(i*(W+1)+j,v.x,v.y,v.z)
    }
   }
   root.add(new T.Mesh(buffer,alongRoot))
 }
 const axis=new T.CatmullRomCurve3(cfg.tail.map(([x,y,z])=>V(x,cfg.tie[1]+cfg.length*(y-cfg.tie[1]),z)))
 const inside=new T.TubeGeometry(axis,48,1,30,false)
 {
  const a=inside.attributes.position
  for(let k=0;k<a.count;k++){
   const t=Math.floor(k/31)/48
   const i=Math.min(t*(cfg.tail.length-1),cfg.tail.length-1.0001),j=Math.floor(i)
   const scale=mix(cfg.tail[j][3],cfg.tail[j+1][3],i-j)*.69*(1.-Math.pow(t,7))
   const c=axis.getPointAt(t)
   const p=V().fromBufferAttribute(a,k).sub(c).multiplyScalar(scale).add(c)
   a.setXYZ(k,p.x,p.y,p.z)
  }
 }
 root.add(new T.Mesh(inside,backing))
 for(let pass=0;pass<3;pass++){
  const sheet=batch(pass),base=pass===0,loose=pass===2
  for(const side of [-1,1]){
   const sections=cfg.rows.length-1
   const groups=loose?180:154
   for(let g=0;g<groups;g++){
    const mid=sections*(g+.5)/groups,phase=rnd()*tau
    const lift=(loose?.25+.66*rnd():base?-.095:.037+.136*rnd())
    const wave=.052+.113*rnd(),sway=rn()*.183,cluster=.67+rnd()*.56
    const count=Math.ceil(cfg.density*(loose?1:base?9:11))
    for(let j=0;j<count;j++){
     const q=Math.min(sections-.0001,Math.max(.0001,mid+(j/count-.5)*sections/groups*1.25+.022*rn()))
     let a=rnd(),h=lift+.105*rn(),shift=.21*rn()
     const shape=guide(side,q).map((p,k)=>{
      const t=k/6,arch=Math.sin(t*Math.PI),n=p.clone().sub(centre).normalize()
      comb(side,q,k,p)
      const bulk=h*(.11+.89*arch)+cfg.wave*wave*Math.sin(phase+k*1.9+shift)*arch
      p.addScaledVector(n,bulk+rn()*(loose?.21:.047))
      p.y+=arch*sway
      p.x+=arch*.17*Math.sin(k*1.6+phase)+.068*rn()
      if(!k){
       p.x+=.18*rn();p.y+=.27*rn();p.z+=.19*rn()
       if(q<7)p.y+=.14*Math.sin(q*4.9+side)+.47*Math.sin(q*3.47+side)*rn()
       if(q<3.7)p.x-=side*.29
       if(q>2.9&&q<6.9){p.y+=.29*rn();p.x+=.12*rn()}
       p.addScaledVector(n,-.37*rnd())
      }
      return p
     })
     const width=base?.053+.022*rnd():loose?.007+.006*rnd():.009+.013*rnd()
     const shade=base?.46+.46*a:loose?.73+1.21*a:.46+.94*a
     sheet.add(shape,width,shade*cluster,base?.99:loose?.48:.86,loose?1:base?.04:.26,base?26:38,loose?.29+.71*rnd():1)
    }
   }
  }
  // Cross sections follow the curved tail instead of lying in parallel planes.
  const locks=loose?60:87
  for(let i=0;i<locks;i++){
   const a=tau*i/locks,phase=tau*rnd(),val=.72+.64*rnd()
   const thick=loose?1.05+.19*rnd():base?.57+.46*rnd():.79+.25*rnd()
   const count=Math.ceil(cfg.density*(loose?1:base?10:13))
   for(let j=0;j<count;j++){
    const dur=.76+.24*rnd(),theta=a+.15*rn(),fraction=thick+.087*rn()
    const pts=cfg.tail.map(([x,y,z,r],k)=>{
     const f=k/(cfg.tail.length-1),t=theta+.51*f+.184*Math.sin(phase+2.3*k)*cfg.wave
     const lift=Math.cos(t)*fraction*r+.08*rn()
     const turn=clamp((k-.97)/2)*Math.PI*.5
     const sway=(.64+f*1.16)*Math.sin(phase+1.48*k)*cfg.wave
     return V(x+Math.sin(t)*fraction*r+.095*rn()+f*sway,cfg.tie[1]+(y-cfg.tie[1])*cfg.length+Math.cos(turn)*lift,z-Math.sin(turn)*lift+sway*f)
    })
    sheet.add(pts,base?.085:loose?.013:.019,(base?.49:.81)*val*(.72+.63*rnd()),base?.99:loose?.68:.91,loose?1:base?.06:.33,34,dur,true)
   }
  }
  if(loose){
   // Vellus-length strokes bridging exposed skin and longer, swept-back locks.
   for(const side of [-1,1])for(let i=0;i<395;i++){
    const q=2.37+rnd()*7.7, [a,b,c]=guide(side,q)
    const dir=b.clone().sub(a).normalize(),offset=V(.45*rn(),.4*rn(),.19*rn())
    const start=a.clone().add(offset).addScaledVector(dir,-.67*rnd())
    const end=b.clone().lerp(c,.23*rnd())
    const mid=start.clone().lerp(end,.38)
    mid.addScaledVector(mid.clone().sub(centre).normalize(),.12+.44*rnd())
    mid.x+=.35*rn();mid.y+=.29*rn()
    sheet.add([start,mid,end],.006+.005*rnd(),.68+.68*rnd(),.22+rn()*.14,.58,13,.46+.52*rnd())
   }
   for(const side of [-1,1])for(let i=0;i<60;i++){
    const u=rnd(),z=rnd()
    const pts=[V(side*(6.9+.8*z),9.45+u,-2.3-.7*z),V(side*(7.38+.5*z),8.1+u,-2.9-.7*z),V(side*(6.68+.7*z),6.11+u,-3.36-.9*z),V(side*(6.43+.76*z),3.74,-2.3-z),V(side*(6.74+.78*z),1.81,-2.55+u),V(side*(6.42+.78*z),-1.44,-2.15+u)]
    pts.forEach(p=>p.x+=.26*rn())
    sheet.add(pts,.0065+.008*rnd(),.84+.51*rn(),.48,.84,26,.3+.69*rnd())
   }
   for(const [side,path,radius,n] of cfg.locks){
    const amount=Math.round(n*cfg.density*cfg.looseness)
    for(let j=0;j<amount;j++){
     const q=rn(),s=rn(),phase=rnd()*tau
     const pts=path.map(([x,y,z],k)=>{
      const t=k/(path.length-1)
      const width=radius*(.74+2.1*t)
      return V(x+side*width*(q+.85*Math.cos(phase+2*k)),y+width*s,z+width*(s+.84*Math.sin(phase+k)))
     })
     sheet.add(pts,.008+.008*rnd(),.51+.99*rnd(),.49+.18*rnd(),.72,35,.61+.39*rnd())
    }
   }
  }
  sheet.finish()
 }
 const tie=new T.Group()
 tie.position.fromArray(cfg.tie);root.add(tie)
 const band=new T.MeshBasicMaterial({color:0x27191a})
 for(let j=-1;j<=1;j++){
  const ring=new T.Mesh(new T.TorusGeometry(1.62,.205,10,52),band)
  ring.position.z=.265*j;ring.rotation.x=.115+.075*j;ring.rotation.y=.089*j;tie.add(ring)
 }
 sync()
 return {root,sync,stats}
}

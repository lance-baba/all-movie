import * as T from 'three'
const W=1152,H=648
const renderer=new T.WebGLRenderer({antialias:true,preserveDrawingBuffer:true})
renderer.setSize(W,H)
document.body.append(renderer.domElement)
const scene=new T.Scene(),camera=new T.PerspectiveCamera(39,W/H,.05,100)
const boat=new T.Group()
scene.add(boat)
const plane=new T.Scene(),flat=new T.OrthographicCamera(-1,1,1,-1,0,2)
const shore=await new T.TextureLoader().loadAsync('assets/shore.png')
const reflection=new T.WebGLRenderTarget(640,360)
reflection.texture.colorSpace=T.SRGBColorSpace
const uniforms={tone:{value:0},mist:{value:0},lampPower:{value:0},wreck:{value:0},shore:{value:shore},mirror:{value:reflection.texture},time:{value:0},style:{value:0},origin:{value:new T.Vector2()}}
const ocean=new T.ShaderMaterial({uniforms,depthWrite:false,
vertexShader:`varying vec2 st;void main(){st=uv;gl_Position=vec4(position.xy,0.,1.);}`,
fragmentShader:`
varying vec2 st;
uniform sampler2D shore,mirror;
uniform float time,style,lampPower,mist,tone,wreck;
uniform vec2 origin;
float hash(vec2 p){
 vec3 q=fract(p.xyx*.1031);
 q+=dot(q,q.yxz+33.33);
 return fract((q.x+q.y)*q.z);
}
float noise(vec2 p){
 vec2 i=floor(p),u=fract(p);
 u=u*u*(3.-2.*u);
 return mix(mix(hash(i),hash(i+vec2(1,0)),u.x),mix(hash(i+vec2(0,1)),hash(i+1.),u.x),u.y);
}
vec3 land(vec2 p){
 return texture2D(shore,vec2(clamp(p.x,.001,.999),1.-style*.5-.5*clamp(p.y,.003,.997))).rgb;
}
void main(){
 float t=time;
 vec2 p=vec2(st.x,1.-st.y);
 float horizon=.641;
 float depth=p.y-horizon;
 vec2 lamp=vec2(.7825,.292);
 vec2 d=(p-lamp)*vec2(1.778,1.);
 float light=lampPower;
 vec3 amber=vec3(1.,.67,.28);
 vec3 c=land(vec2(p.x,p.y*1.44));
 if(depth>0.){
  float dist=1.55/(depth+.022);
  vec2 q=vec2((p.x-.5)*dist*1.78,dist);
  vec2 r=q*vec2(2.,6.);
  float n=noise(r*.32+t*.55);
  float swell=noise(r*.72+vec2(-t,t*.72)+n*2.);
  float fine=noise(r*2.2-t*1.2+n*3.);
  float a=.39*n+.34*swell+.19*fine+.08*noise(r*5.+t*2.);
  float slope=a-.5;
  vec2 ripple=vec2((fine-.5)*.12,slope*1.4)*sqrt(depth);
  vec3 sky=land(vec2(p.x,(horizon-depth)*1.44)+ripple*2.);
  vec3 blue=mix(vec3(.06,.127,.203),vec3(.022,.465,.67),style);
  c=mix(blue,sky,clamp(.68-depth*1.45+slope,.1,.9));
  if(style>.5)c=mix(c,floor(c*13.)/13.,.65);
  float sun=exp(-abs(p.x-.465+ripple.x*3.)*10.);
  c+=amber*sun*(.18+smoothstep(.54,.69,a)*1.6);
  c+=amber*light*exp(-abs(p.x-lamp.x+ripple.x)*46.)*(.21+smoothstep(.5,.71,a));
  c+=smoothstep(.72,.82,a)*vec3(.39,.49,.54);
  vec4 m=texture2D(mirror,st+ripple*.53);
  c=mix(c,m.rgb,.71*m.a);
  vec2 wake=p-origin;
  float v=abs(wake.y+.16*wake.x)-.014+.078*wake.x;
  float foam=exp(-abs(v+slope*.064)*95.)*(1.-smoothstep(-.05,.18,wake.x));
  c=mix(c,vec3(.87,.95,1.),foam*smoothstep(.34,.66,fine));
  c=mix(land(vec2(p.x,.926)),c,smoothstep(0.,.009,depth));
 }
 float radius=length(d);
 vec3 dusk=pow(c,vec3(1.16))*vec3(.44,.71,1.0)+vec3(.01,.035,.058);
 c=mix(dusk,c*vec3(1.,.96,.91),tone);
 float haze=noise(vec2(p.x*3.-t*.09,p.y*14.)+noise(p*6.+t*.03));
 c=mix(c,vec3(.36,.51,.64),mist*(.29+.68*haze)*exp(-abs(p.y-.55)*2.2));
 vec2 wc=(p-vec2(.302,.587))*vec2(1.78,1.);
 c+=wreck*vec3(.8,.92,1.)*(1.72*exp(-length(wc)*105.)+.6*exp(-length(wc)*16.)+.57*exp(-abs(wc.y)*710.-abs(wc.x)*9.));
 c+=light*amber*(1.5*exp(-radius*88.)+.38*exp(-radius*16.)+.45*exp(-abs(d.y)*680.-abs(d.x)*12.));
 float beam=abs(d.y+.23*d.x);
 c+=light*amber*.55*exp(-beam/(.006+.06*abs(d.x))-abs(d.x)*3.)*step(d.x,0.);
 c+=(hash(gl_FragCoord.xy)-.5)*.023;
 gl_FragColor=vec4(c*(1.-dot(st-.5,st-.5)*.62),1.);
}`})
plane.add(new T.Mesh(new T.PlaneGeometry(2,2),ocean))
const V=T.Vector3,pi=Math.PI
const paint=color=>new T.MeshStandardMaterial({color,roughness:.68})
const glow=color=>new T.MeshBasicMaterial({color})
const red=paint(0xb9361e),cream=paint(0xffedc0),iron=paint(0x182433),wood=paint(0x915239),brass=paint(0xd39041),glass=glow(0xffcb74)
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
const bulb=glow(0xfff3bc)
part(new T.SphereGeometry(.076,16,12),bulb,.09,3.53,0)
const fill=new T.HemisphereLight(0xc5d7ff,0xa28375,1)
const sun=new T.DirectionalLight(0xffcf91,3)
sun.position.set(5,4,-4)
scene.add(fill,sun)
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
renderer.autoClear=false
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
const birds=[]
for(let i=0;i<5;i++){
 const bird=new T.Group()
 scene.add(bird)
 for(const side of [-1,1]){
  const shape=new T.BufferGeometry()
  shape.setAttribute('position',new T.Float32BufferAttribute([0,0,0,.21*side,.095,0,.06*side,0,.14,.21*side,.095,0,.06*side,0,.14,.47*side,.036,.18],3))
  const wing=new T.Mesh(shape,new T.MeshBasicMaterial({side:T.DoubleSide,color:0x313348}))
  bird.add(wing)
 }
 birds.push(bird)
}
const droplets=new T.BufferGeometry()
const points=new Float32Array(600*3)
droplets.setAttribute('position',new T.BufferAttribute(points,3))
const spray=new T.Points(droplets,new T.PointsMaterial({size:.039,color:0xd8f3ff,transparent:true,opacity:.66,depthWrite:false}))
boat.add(spray)
const seeds=Array.from({length:600},()=>[random(),random(),random()])
function animate(t,style){
 birds.forEach((bird,i)=>{
  bird.position.set(13-t*2.95+Math.abs(i-2)*1.4,9.1+Math.sin(i*3.5)*.84+.22*Math.sin(t*2+i),-22-i)
  bird.rotation.y=.63
  bird.children.forEach((wing,j)=>wing.rotation.z=(j?1:-1)*(.1+.48*Math.sin(t*5.2+i)))
 })
 seeds.forEach(([a,b,c],i)=>{
  const phase=(a+t*(.63+c*.65))%1
  points[3*i]=1.93-phase*(1.1+3.8*b)
  points[3*i+1]=.02+phase*(1-phase)*c*(1.2-b)-.04*Math.sin(t*3)
  points[3*i+2]=(.55+phase*.61+b*.12)*(i%2?1:-1)
 })
 droplets.attributes.position.needsUpdate=true
 red.color.set(style?0xff522a:0xb63e23)
 glass.color.set(style?0xffe7a5:0xffbf71)
}

const v=document.createElement('canvas')
v.width=W;v.height=H;const screenPen=v.getContext('2d')
window.frame=(t,u,part,name)=>{
 const access=name==='dawn'||name==='final'
 const harsh=['storm','false','wreck'].includes(name)
 let fog=harsh?.91:(access?.12:.35)
 uniforms.time.value=t;uniforms.style.value=0
 const pulse=(x,w)=>Math.exp(-Math.pow((t-x)/w,6))
 uniforms.lampPower.value=name==='lights'?pulse(164,.35)+pulse(165.6,.36):0
 uniforms.wreck.value=harsh?.85+.14*Math.cos(t*3):0
 uniforms.mist.value=fog
 uniforms.tone.value=access?.92:name==='title'?.26:.04
 fill.intensity=access?1.14:.68
 sun.intensity=access?2.4:1.4
 camera.position.set(0,1.65,10)
 camera.lookAt(0,2.55,0)
 camera.updateMatrixWorld()
 const path={false:[-5.7,0,2,0],title:[-3.1,1.2,2,1],tower:[-4,0,0,0],wreck:[1.85,1,2,-1],storm:[-2,0,0,0],lights:[-3.3,.82,-1,-3],turn:[-1.3,3.3,-2,-5],dawn:[-3.2,2.6,1,-3],final:[.6,3,-6,-12]}[name]
 boat.visible=!['tower','storm'].includes(name)
 boat.position.set(path[0]+path[1]*u,.04+(.077+fog*.05)*Math.sin(t*2.7),path[2]+path[3]*u)
 boat.rotation.set(.064*Math.cos(t*2.7),name==='turn'?1.45-.97*u:name==='wreck'?1.85:.53+.083*u,.057*Math.sin(t*3.4))
 flash.material.opacity=.26+(name==='turn'?1.72*(pulse(174,.38)+pulse(175.6,.36)):0)
 let pt=new V(boat.position.x,0,boat.position.z).project(camera)
 uniforms.origin.value.set(boat.visible?.5+.5*pt.x:-1,.5-.5*pt.y)
 animate(t,0);renderer.setClearColor(0,0);renderer.setRenderTarget(reflection);renderer.clear()
 scene.scale.y=-1;renderer.render(scene,camera);scene.scale.y=1
 renderer.setRenderTarget(null);renderer.clear()
 renderer.render(plane,flat)
 renderer.localClippingEnabled=true
 renderer.clippingPlanes=[new T.Plane(new V(0,1,0),0)]
 renderer.render(scene,camera)
 renderer.clippingPlanes=[]
 let [zoom,x,y]=({tower:[1.56,.69,.24],storm:[2,.75,.23],lights:[1.16,.44,.35],false:[1.67,.24,.56],wreck:[1.22,.27,.62],turn:[1.27,.46,.55]})[name]||[1,.5,.5]
 zoom+=u*.057
 screenPen.drawImage(renderer.domElement,x*(W-W/zoom),y*(H-H/zoom),W/zoom,H/zoom,0,0,W,H)
 if(name==='storm'){screenPen.fillStyle='rgba(190,219,255,'+(.65*pulse(124.1,.102)+.32*pulse(124.36,.075))+')';screenPen.fillRect(0,0,W,H)}
 return v.toDataURL('image/jpeg',.95)
}

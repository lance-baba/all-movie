import {windowInDoor} from './window.js'
import * as T from './three.js'
const vec=(...v)=>new T.Vector3(...v),PI=Math.PI
const saturate=x=>Math.min(1,Math.max(0,x))
function ease(a,b,t){let x=saturate((t-a)/(b-a));return x*x*(3-2*x)}
const events=[.18,.57,1.26,26,26.39,27.08,77.61,78,78.69,87.26,105.51,105.9,106.59,112.13,112.52,113.21,134.4,134.79,135.48,157.1,157.49,158.18]
function card(material,w,h,flip=false){
 const c=document.createElement('canvas');c.width=w;c.height=h
 const tex=new T.CanvasTexture(c);tex.flipY=!flip;tex.anisotropy=4
 material.uniforms.albedo.value.dispose()
 material.uniforms.albedo.value=tex
 const g=c.getContext('2d')
 let last=null
 return (index,render)=>{
  if(last===index)return
  g.save();g.textAlign='center';g.textBaseline='middle'
  const label=(txt,y,size,color,weight=600,x=w/2)=>{
   g.fillStyle=color;g.font=weight+' '+size+'px "Noto Sans CJK SC","PingFang SC",sans-serif';g.fillText(txt,x,y,w*.924)
  }
  render(g,label);g.restore();tex.needsUpdate=true;last=index
 }
}
function flood(scene,U){
 const uniforms={t:{value:0},key:U.key,mirror:U.mirror,size:U.size,grain:U.grain}
 const mesh=new T.Mesh(new T.PlaneGeometry(6.28,37.8,104,280),new T.ShaderMaterial({
  uniforms,side:T.DoubleSide,
  vertexShader:`uniform float t;varying vec3 wp;varying float front;
  float wave(vec2 p){return sin(p.x*6.+sin(p.y*5.))*.46+cos(p.y*4.+p.x*3.)*.33+sin(p.y*9.-p.x*2.)*.18;}
  void main(){
   vec3 p=vec3(position.x-4.78,0.,position.y);
   front=(t-147.)*7.-7.-p.z;
   p.y=-.68+smoothstep(-1.8,1.4,front)*(.51+.084*wave(vec2(p.x,p.z-3.1*t))+.14*exp(-abs(front)*1.2));
   wp=p;gl_Position=projectionMatrix*viewMatrix*vec4(p,1.);
  }`,
  fragmentShader:`uniform sampler2D mirror,grain;uniform vec2 size;varying vec3 wp;uniform vec3 key;varying float front;uniform float t;
  void main(){
   if(front< -1.8)discard;
   vec3 normal=normalize(cross(dFdx(wp),dFdy(wp)));if(normal.y<0.)normal=-normal;
   vec2 p=vec2(wp.x,wp.z-(t-147.)*3.08);
   vec2 warp=vec2(texture2D(grain,p*.009).r,texture2D(grain,p*.006+vec2(.3,.4)).r)-.5;
   p.x+=.126*sin(2.*p.y+.6*sin(p.x*2.))+.18*warp.x;
   p.y+=.3*warp.y;
   vec2 q=p*vec2(13.,5.);
   float streak=texture2D(grain,p*vec2(.024,.005)).r*.54+texture2D(grain,p*vec2(.081,.031)).r*.3+texture2D(grain,p*.21).r*.16;
   float n=sin(q.x+2.*sin(q.y))+cos(q.y*1.4+q.x)+sin(q.y*2.1-q.x);
   normal.xz+=(vec2(n,sin(n*3.))+warp*2.8)*.066;
   vec3 r=reflect(normalize(wp-cameraPosition),normalize(normal));
   vec2 uv=gl_FragCoord.xy/size;
   uv.y=1.-uv.y;
   uv+=vec2(normal.x*.035,normal.z*.09+.014*n);
   vec3 reflection=.5*texture2D(mirror,uv).rgb+.25*(texture2D(mirror,uv+.003).rgb+texture2D(mirror,uv-.003).rgb);
   float fres=.16+.48*pow(1.-abs(dot(normalize(wp-cameraPosition),normalize(normal))),3.);
   vec3 c=mix(vec3(.048,.079,.088),min(vec3(2.6),reflection),fres);
   c+=pow(max(0.,dot(r,normalize(vec3(-1.,.55,-.48)))),42.)*key*.58;
   float edge=smoothstep(2.43,3.15,abs(wp.x+4.77));
   float foam=smoothstep(.71,.96,streak+.025*n+.29*exp(-abs(front)*.49)+.14*edge+.074*abs(normal.z));
   gl_FragColor=vec4(c+key*.065*foam+vec3(.47,.55,.57)*foam,1.);
  }`}))
 mesh.frustumCulled=false;scene.add(mesh);scene.userData.flood=mesh
 return t=>{mesh.visible=t>=147&&t<162;uniforms.t.value=t}
}
function phone(scene,mat){
 const shell=new T.Mesh(new T.BoxGeometry(.081,.012,.164),mat('metal'))
 shell.rotation.y=-PI/2;shell.position.set(5.12,.590,3.11);scene.add(shell)
 const screen=new T.Mesh(new T.PlaneGeometry(.074,.156),mat('call'))
 screen.position.set(5.12,.597,3.11);screen.rotation.order='YXZ';screen.rotation.x=-PI/2;screen.rotation.y=-PI/2
 scene.add(screen)
 const draw=card(screen.material,480,1000)
 return t=>{
  shell.visible=screen.visible=t>161
  const active=t>176.45,offset=active?.00093*Math.sin(t*85)*Math.max(0,Math.cos((t-176.5)*3.22)):0
  shell.position.z=screen.position.z=3.11+offset
  draw(active,(g,txt)=>{
   let grad=g.createLinearGradient(0,0,0,1000)
   grad.addColorStop(0,'#224343');grad.addColorStop(1,'#102128')
   g.fillStyle=active?grad:'#10161c';g.fillRect(0,0,480,1000)
   if(!active)return
   txt('18:46                       4G   ▰',48,25,'#a6bcb9')
   txt('来电',213,43,'#93ada7');txt('爸',360,144,'#e5e6d5',500)
   txt('手机',487,35,'#90aba9',400)
   for(let i of [-1,1]){
    g.fillStyle=i===1?'#3d9674':'#b9422d';g.beginPath();g.arc(240+134*i,801,65,0,PI*2);g.fill()
    txt(i===1?'接听':'拒绝',802,32,'#eeeecc',500,240+134*i)
   }
  })
 }
}
export function prepare(id,parts,labels,scene,U,geo,mat){
 const rail=id==='rail'
 const sign=(name,txt,sub,bg='#26353a',fg='#f0e1bc',backlit=true)=>labels[name]={txt,sub,bg,fg,backlit}
 let update,loose=[]
 function animate(test,origin,angle,axis='z'){
  const list=parts.filter(test)
  for(const p of list){
   const m={geometry:geo[p.type],material:mat(p.m)}
   // Instanced surfaces get their base tint through instanceColor.
   const obj=new T.InstancedMesh(m.geometry,m.material,1)
   obj.setColorAt(0,new T.Color(p.c));obj.setMatrixAt(0,p.tr)
   obj.frustumCulled=false;scene.add(obj)
   parts.splice(parts.indexOf(p),1)
   const a=new T.Matrix4().makeTranslation(...origin),b=a.clone().invert().multiply(p.tr)
   loose.push(t=>{
    const rot=new T.Matrix4().makeRotationAxis(axis==='x'?vec(1,0,0):vec(0,0,1),angle(t))
    obj.setMatrixAt(0,a.clone().multiply(rot).multiply(b));obj.instanceMatrix.needsUpdate=true
   })
  }
 }
 const near=(a,b)=>Math.abs(a-b)<.002
 if(rail){
  sign('tag','沈  川','2006','#51342a')
  sign('call','来电',' ')
  labels.board.backlit=true
  const disp=card(mat('board'),1400,438),tag=card(mat('tag'),512,578),water=flood(scene,U),call=phone(scene,mat)
  const face=mat('clock'),clock=card(face,832,832,true);face.uniforms.lit.value=.23
  animate(p=>{const e=p.tr.elements;return near(e[12],4.41)&&e[13]>.67&&e[13]<.75},[4.41,.64,3.51],
    t=>events.slice(0,3).reduce((a,k)=>a+(t<k?0:Math.sin((t-k)*38)*Math.exp(-9*(t-k))*.99),0),'z')
  // Brass flaps sit on the leather straps; the hinge stays at the top edge.
  for(let z of [3.21,3.81]){
   const plate=(x,y,w,h,d,c)=>{
    const tr=new T.Matrix4().makeScale(w,h,d).setPosition(x,y,z)
    parts.push({type:'round',m:'metal',c,tr,detail:false})
   }
   plate(4.163,.56,.026,.128,.091,0x8a6644)
   plate(4.141,.555,.016,.087,.058,0xeab774)
   animate(p=>near(p.tr.elements[12],4.141)&&near(p.tr.elements[14],z),[4.14,.596,z],
    t=>events.slice(0,3).reduce((a,k)=>a-(t<k?0:Math.abs(Math.sin((t-k)*14))*Math.exp(-(t-k)*(k>1?3:7))*2.36),0))
  }
  update=t=>{
   water(t);call(t)
   const past=t>=37.2&&t<164
   const blink=t>=36.44&&t<37.42&&Math.sin(t*32)>0
   disp(blink?-1:+past,(g,txt)=>{
    g.fillStyle='#141516';g.fillRect(0,0,1400,438)
    g.lineWidth=12;g.strokeStyle='#706150';g.strokeRect(8,8,1384,422)
    if(blink)return
    txt(past?'2006 . 07 . 14':'2026 . 07 . 14',162,173,'#fba957')
    txt(past?'暴雨停运     /     请撤离':'西河站     /     闭站清场',326,82,'#e9bc7b')
    g.fillStyle='#0006';for(let i=0;i<438;i+=7)g.fillRect(0,i,1400,2)
   })
   tag(t>=161,(g,txt)=>{
    g.fillStyle='#a6936f';g.fillRect(0,0,512,578)
    g.strokeStyle='#463423';g.lineWidth=9;g.strokeRect(21,21,470,536)
    txt('西 河 车 站',92,51,'#392d24');txt('沈  川',224,102,'#271f1a')
    txt(t>=161?'退休留念':'遗物登记',376,82,'#682619')
    txt(t>=161?'2026.07.14':'2006.07.14',487,52,'#3e3027')
   })
   const v=12*(1-ease(30.22,35.76,t))+ease(161,164,t)/60
   clock(Math.round(v*800),(g,txt)=>{
    g.translate(416,416);g.rotate(-PI/2);g.scale(-1,1);g.fillStyle='#d4be92';g.fillRect(-416,-416,832,832)
    g.strokeStyle='#332d24';g.lineWidth=7;g.beginPath();g.arc(0,0,388,0,PI*2);g.stroke()
    for(let i=0;i<60;i++){
     const d=PI*i/30;g.save();g.rotate(d);g.fillStyle='#312a23';g.fillRect(-4,-386,i%5?5:11,i%5?18:40);g.restore()
     if(i%5===0)txt(String(i/5||12),-293*Math.cos(d),73,'#30231c',600,293*Math.sin(d))
    }
    txt('西 河 站',141,32,'#382819',500,0)
    for(const [h,l,w,c] of [[(6.75+v)/12,193,26,'#302720'],[.75+v,314,16,'#28241f'],[v*4,350,5,'#9c2217']]){
     g.save();g.rotate(h*PI*2);g.fillStyle=c;g.fillRect(-w/2,-l,w,l+52);g.restore()
    }
    g.fillStyle='#3a2821';g.beginPath();g.arc(0,0,19,0,PI*2);g.fill()
   })
  }
 }else{
  const pane=windowInDoor(parts,mat,labels,scene)
  animate(p=>near(p.tr.elements[14],-11.62)&&near(p.tr.elements[13],1.08),[0,1.12,-11.62],
   t=>events.filter(e=>(e>=77&&e<88)||e>=157).reduce((v,k)=>v+(t<k?0:Math.abs(Math.sin((t-k)*34))*Math.exp(-8*(t-k))*.49),0),'x')
  sign('nine','09','BYPASS','#303b31')
  sign('other','06','PUMP','#272f32')
  sign('inlet','08  泵房','INLET   /   08','#621e14')
  sign('bypass','09  废线','BYPASS   /   09','#1d3937')
  const face=mat('gauge'),gauge=card(face,768,768,true);face.uniforms.lit.value=.18
  for(let z of [0,-4.31]){
   animate(p=>{let e=p.tr.elements;return near(e[12],2.38)&&near(e[13],1.298)&&near(e[14],z+.603)},[2.38,1.298,z+.603],
    t=>z===0?-.66*ease(101.45,103.6,t)+.09*ease(105.7,106.7,t):
    .21*Math.sin(13*t)*ease(126,127,t)*(1-ease(129,130,t))+.32*ease(137,140,t)+PI*5.14*ease(139,144.6,t))
  }
  update=t=>{
   pane(t)
   let level=.39+.16*ease(58,91,t)+.28*ease(97,101,t)+.15*ease(118,133,t)-.916*ease(144.16,146.53,t)+.007*Math.sin(t*37)
   gauge(Math.round(level*450),(g,txt)=>{
    g.translate(384,384);g.rotate(-PI/2);g.scale(-1,1);g.fillStyle='#9e947d';g.fillRect(-384,-384,768,768)
    for(let i=0;i<=50;i++){
     const a=-2.38+i*.0952;g.save();g.rotate(a);g.fillStyle=i>39?'#932819':'#2c241f';g.fillRect(-5,-345,10,i%5?28:63);g.restore()
     if(i%5===0)txt(String(i/5),-241*Math.cos(a),53,i>39?'#932819':'#27201f',600,241*Math.sin(a))
    }
    txt('BAR',151,45,'#3d2c21',600,0);g.rotate(level*4.76-2.38)
    g.fillStyle='#760f06';g.fillRect(-8,-300,16,369);g.fillStyle='#211d18';g.beginPath();g.arc(0,0,25,0,PI*2);g.fill()
   })
  }
 }
 return {rail,update:t=>{update(t);for(let fn of loose)fn(t)}}
}
export function direct(s,camera,t,c){
 s.update(t)
 const r=saturate((t-c.start)/(c.end-c.start)),a=r*.48+.52*r*r*(3-2*r)
 const mix=(p,q)=>vec(...p).lerp(vec(...q),a)
 const eye=mix(c.eye,c.move),focus=mix(c.aim,c.focus)
 const tap=events.reduce((x,e)=>x+(t<e?0:Math.exp(-(t-e)*12)),0)
 const strength=.002+c.shake*.018+tap*.009
 eye.y+=strength*Math.sin(19*t)
 focus.addScaledVector(vec(Math.sin(t*15.1),Math.cos(t*23.3),Math.cos(t*12.1)),strength*eye.distanceTo(focus)*.41)
 camera.position.copy(eye);camera.fov=c.fov
 const aim=focus.clone().addScaledVector(vec(Math.sin(t*2.1),Math.cos(1.65*t),0),.094*eye.distanceTo(focus))
 return {focus,aim,pulse:s.rail?1:.15+.84*Math.pow(.5+.5*Math.sin(t*(t>97?7.8:4.2)),2)}
}

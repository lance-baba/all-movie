import {buildGarage} from 'garage'
import * as T from 'three'
import {mesh,shader,flareTexture} from 'shared'
export const sets={
 tunnel:{walls:[4.5,1],wallAlbedo:[.27,.26,.244],power:20,skyPower:.52,title:'沿江明洞',lamp:[1,.48,.16],fog:[.059,.048,.044],span:8,top:4.65,side:3.28,weather:.85},
 garage:{walls:[4,4],wallAlbedo:[.38,.42,.39],power:12,skyPower:0,title:'地下车库',lamp:[.74,1,.897],fog:[.018,.031,.038],span:6,top:3.21,side:2.65,weather:0},
 bridge:{walls:[1,1],wallAlbedo:[.2,.22,.26],power:36,skyPower:1,title:'跨海高架',lamp:[.36,.71,1],fog:[.037,.075,.114],span:16,top:6.4,side:3.62,weather:1}
}
export function buildSet(scene,U,id){
 const {span,top,side,lamp}=sets[id],tunnel=id==='tunnel'
 const garage=id==='garage'
 const wall=shader(U,`
 void main(){
  vec2 p=vec2(P.z,P.y+P.x*1.2);
  float k=fb(p*vec2(2.3,2.)),stain=fb(p*vec2(6.,.83)),fine=n(p*89.);
  float seam=smoothstep(.011,.036,abs(mod(p.x+2.,4.)-2.));
  vec3 c=wallAlbedo*(.24+k*.63+fine*.46)*(.31+seam*.69)*(.43+stain)*(.8+.45*fb(p*20.))*(.55+.45*smoothstep(.0,.02,abs(mod(p.y,.84)-.42)));
  if(P.y<.7)c*=.29;
  if(P.y>1.14&&P.y<1.38)c*=vec3(2.,.91,.23);
  float z=P.z-drift;
  c*=skyFill(P,N)+direct(P,N,false)+indirect(P,N)+vec3(.35,.54,.76)*exp(-sq((z-5.)/5.)-P.y);
  gl_FragColor=vec4(mist(c),1.);
 }`)
 const metal=shader(U,`void main(){
 vec3 R=reflect(normalize(P-cameraPosition),normalize(N));
 vec3 c=(.19+.28*sat(R.y)+.1*n(P.yz*55.))*(direct(P,N,false)+indirect(P,N))+skyFill(P,N)*.27;
 gl_FragColor=vec4(mist(c),1.);}`)
 function lit(r,g,b){return new T.MeshBasicMaterial({color:new T.Color(r,g,b)})}
 const light=lit(...lamp.map(x=>x*13)),red=lit(3.8,.035,.007)
 const boxes=new Map(),shape=new T.BoxGeometry()
 function box(m,x,y,z,a,b,c,tilt=0){
  if(!boxes.has(m))boxes.set(m,[])
  let q=new T.Matrix4().makeRotationZ(tilt).scale(new T.Vector3(a,b,c)).setPosition(x,y,z)
  boxes.get(m).push(q)
 }
 let blur=flareTexture()
 function halo(x,y,z,w,h,col,power){
  let a=new T.Sprite(new T.SpriteMaterial({map:blur,color:new T.Color(...col),opacity:power,depthWrite:false,transparent:true,blending:T.AdditiveBlending}))
  a.position.set(x,y,z);a.scale.set(w,h,1);scene.add(a)
 }
 if(garage)buildGarage(U,box,wall,metal,lit)
 // Concrete coping, undercut receiver and self-lit rectangular road studs.
 const coping=shader(U,`
 void main(){
  vec3 albedo=vec3(.39,.406,.399)*(.62+.28*fb(P.xz*17.)+.19*n(P.xz*144.));
  vec3 fill=indirect(P,N),key=direct(P,N,false);
  vec3 c=albedo*(key+fill+skyFill(P,N));
  if(inspect>0.){gl_FragColor=vec4(inspect==1.?fill:key,1.);return;}
  gl_FragColor=vec4(mist(c),1.);
 }`)
 box(wall,-4.18,.45,0,.44,.9,360)
 box(coping,-3.98,1.,0,1.04,.20,360)
 const guide=lit(.82,.36,.12)
 for(let z=-128;z<=128;z+=4){
  box(metal,-3.451,1,z,.025,.14,.58)
  box(guide,-3.43,1,z,.023,.09,.48)
 }
 for(let s of [-1,1]){
  let x=1.45+s*5.7
  box(wall,x,.39,0,.56,.78,360)
  box(metal,x,.84,0,.56,.09,360)
  if(tunnel){
   if(s<0)box(wall,x,2.9,0,.42,5.8,360)
   else for(let z=-128;z<=128;z+=8){
    box(wall,x,2.37,z,.71,4.74,1.35)
    box(wall,x,4.21,z,.71,1.4,8)
    box(metal,x,1.24,z,.11,.12,8)
    box(red,x-.39,1.87,z,.05,.12,.14)
    halo(x-.44,1.87,z,1,1,[1,.08,.01],.39)
    box(metal,x+6,3,z+2,.16,6,.2)
    box(light,x+6,6,z+2,.3,.13,.4)
   }
   box(wall,x-s*.83,4.72,0,2.79,.46,360,-s*.8)
   if(s<0)for(let j=0;j<4;j++)box(metal,x-s*.31,2.44+j*.13,0,.12,.092,360)
  }
  for(let z=-128;z<=128;z+=4){
   if(s>0){
    box(metal,x-s*.3,.88,z,.1,.27,.13)
    box(red,x-s*.365,.905,z,.05,.08,.16)
   }
   if(tunnel&&s<0)box(metal,x-s*.42,2.63,z,.09,.68,.09)
   else box(metal,x,1.26,z,.09,.84,.12)
  }
  for(let z=-128;z<=128;z+=span){
   const l=s*side
   if(!tunnel&&!garage){
    box(metal,x,top*.5,z,.13,top,.14);box(metal,(x+l)/2,top+.06,z,Math.abs(x-l)+.3,.11,.12)
   }else box(metal,l,top+.41,z,.071,.88,.072)
   box(metal,l,top+.12,z,.51,.17,2.42)
   box(light,l,top,z,.41,.1,2.33)
   halo(l,top-.07,z,6,4,lamp,.47)
  }
 }
 if(garage)return flush()
 if(tunnel){
  box(wall,1.45,5.71,0,13,.38,360)
  for(let z=-120;z<=120;z+=8)box(metal,1.45,5.43,z,9,.19,.24)
 }else{
  for(let s of [-1,1]){
   for(let y of [1.1,1.58])box(metal,1.45+s*5.7,y,0,.091,.07,360)
   for(let z of [-80,-32,32,80]){
    box(wall,1.45+s*6.9,12,z,1.94,29,2.4,s*.059)
    for(let j=-7;j<=7;j++){
     if(!j)continue
     let part=mesh(scene,new T.CylinderGeometry(.061,.061,Math.hypot(17,3*j),8),metal,1.45+s*5.54,9.4,z+j*1.5)
     part.rotation.x=-Math.atan2(3*j,17)
    }
    box(red,1.45+s*6.06,26.5,z,.38,.34,.42)
   }
  }
  let seed=31,rnd=()=>((seed=seed*16807%2147483647)/2147483647)
  const city=lit(.013,.026,.039),windows=[lit(.86,.41,.16),lit(.25,.52,.72)]
  for(let i=0;i<150;i++){
   let x=(rnd()-.5)*185,z=(i%2?1:-1)*(64+32*rnd()),h=rnd()**3*24+2
   if(Math.abs(x)<10)continue
   box(city,x,h/2-1,z,4,h+2,4)
   for(let j=0;j<16;j++)box(windows[j%2],x+Math.floor(rnd()*4)-1.5,Math.floor(rnd()*h),z-Math.sign(z)*2.04,.5,.18,.06)
  }
 }
 flush()
 function flush(){
 for(const [mat,items] of boxes){
  const batch=new T.InstancedMesh(shape,mat,items.length)
  items.forEach((v,i)=>batch.setMatrixAt(i,v));scene.add(batch)
 }
}
}

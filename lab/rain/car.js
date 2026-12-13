import * as T from 'three'
import {mesh,shader} from 'shared'
const surface=`
uniform float id,newGlass,newCoat,captureEnv;
uniform samplerCube envMap04;
void main(){
 vec3 V=normalize(cameraPosition-P),A=normalize(N);
 if(dot(A,V)<0.)A=-A;
 vec3 R=reflect(-V,A),q=P-vec3(0.,0.,drift);
 float f=pow(1.-sat(dot(V,A)),4.);
 bool glass=id==1.,paint=id==11.,trim=id==10.,rubber=id==18.||id==19.;
 float chrome=float(id==21.||id==15.||id==17.);
 vec3 tint=paint?vec3(.295,.009,.004):trim?vec3(.023,.027,.033):vec3(.009,.012,.016);
 float grains=n(q.xz*940.+q.y*211.);
 float rough=rubber?.74:glass?.07:paint?.125:.33;
 vec3 key=direct(P,A,true),ambient=skyFill(P,A)+indirect(P,A);
 vec3 color=tint*(ambient+key)*(.87+.26*grains);
 float delta=top-P.y;
 vec3 roof=P+R*delta/max(.01,R.y);
 float u=abs(abs(roof.x)-side),v=abs(lampZ(roof.z));
 float stripe=exp(-sq(u/(.12+rough*1.45)))*exp(-sq(v/(1.25+rough*3.)));
 float band=exp(-sq(u/1.12)-sq(v/2.8));
 vec3 wall=P+R*((5.96-sign(R.x)*(P.x-1.45))/max(.001,abs(R.x)));
 float h=wall.y;
 vec3 sky=vec3(.098,.17,.28)*smoothstep(-.15,.12,R.y)*(.4+.6*smoothstep(0.,.25,R.y));
 vec3 env=sky*skyPower+lamp*(stripe*11.+band*1.5)*smoothstep(.01,.25,R.y);
 env+=vec3(.7,.86,1.)*exp(-sq((h-.81)/(.065+.39*rough)))*(.28+.6*sat(sin(wall.z*1.3)*3.));
 env+=lamp*exp(-sq((h-3.85)/.31))*exp(-sq(lampZ(wall.z)/2.2))*2.1;
 env+=vec3(.14,.27,.36)*exp(-sq((R.y-.19)/.09))*(.41+.59*sat(sin(R.x*25.)));
 float spec=glass?.145:paint?.133:rubber?.012:.055;
 color+=env*(spec+chrome*.62+f*(rubber?.09:.76))*mix(.99,.58,rough);
 if(rubber)color+=(.006+.012*step(.5,sin(119.*atan(q.y-.36,abs(q.z)-1.4))))*grains;
 color+=vec3(.64,.85,1.)*smoothstep(.89,.99,n(q.xy*230.+q.z*135.))*sat(A.y+.17)*.16;
 if((paint&&newCoat>.5)||(glass&&newGlass>.5)){
  // Intersect the reflected ray with the approximate local bounds of the bay.
  vec3 p=q-vec3(0.,.87,0.);
  vec3 limit=mix(vec3(-4.,-.87,-12.),vec3(6.84,top-.87,12.),step(vec3(0.),R));
  vec3 t=(limit-p)/(R+vec3(.00001));
  vec3 lookup=normalize(p+R*min(t.x,min(t.y,t.z)));
  vec3 local=mix(R,lookup,.86);
  float grime=fb(q.xz*17.+q.y*25.);
  float varnish=glass?.86:1.03+grime*.58;
  vec3 sharp=textureLod(envMap04,local,varnish).rgb*captureEnv;
  vec3 soft=textureLod(envMap04,local,3.6).rgb*captureEnv;
  float fres=pow(1.-sat(dot(V,A)),5.);
  vec3 incoming=mix(sharp,soft,.16)+.24*lamp*stripe*smoothstep(.05,.21,R.y);
  if(glass){
   vec3 interior=vec3(.006,.012,.014)*(.44+sat(A.y)*.72);
   color=mix(interior,incoming*vec3(.74,.88,.92),.066+.87*fres);
  }else{
   vec3 pigment=vec3(.293,.0074,.0055)*(.86+.27*grains);
   vec3 coatBase=pigment*(ambient+key*.89+soft*.56);
   color=coatBase*(1.-.6*fres)+incoming*(.056+.87*fres);
   color+=vec3(.028,.012,.007)*smoothstep(.83,.98,n(q.xy*280.+q.z*115.))*key;
  }
  color+=vec3(.19,.23,.25)*sat(A.y+.11)*weather*pow(n(q.xz*149.+q.y*123.),22.)*.41;
 }
 color*=smoothstep(-.025,.29,P.y);
 color=mix(tint*.46,color,coat);
 if(chrome>.5)color*=.48;
 if(id==14.)color=vec3(8.,13.,17.);
 if(id==13.)color=vec3(9.,.034,.01)*(1.+brake*3.);
 if(id==12.)color=vec3(.37,.012,.002);
 gl_FragColor=vec4(mist(color),1.);
}`
export function car(scene,U,data){
 const group=new T.Group();scene.add(group)
 const wheels=[],pivots=[]
 for(let i=0;i<4;i++){
  const part=new T.Group(),z=[1.48568,1.48397,-1.31406,-1.31406][i]
  part.position.set(0,.38376,z);group.add(part);wheels.push(part)
  pivots.push([i%2?-.98:.98,z])
 }
 let bottom=1
 for(let o=0;o<data.byteLength;){
  const [id,w,n,k]=new Int32Array(data,o,4);o+=16
  let g=new T.BufferGeometry()
  for(const name of ['position','normal']){
   let a=Float32Array.from(new Int16Array(data,o,n*3),x=>x/(name==='position'?10000:30000));o+=6*n
   g.setAttribute(name,new T.BufferAttribute(a,3))
  }
  g.setIndex(new T.BufferAttribute(new Uint32Array(data,o,k),1));o+=k*4
  if(id===19||id===18){g.computeBoundingBox();bottom=Math.min(bottom,g.boundingBox.min.y)}
  if(w>=0)g.translate(0,-.38376,-wheels[w].position.z)
  mesh(w>=0?wheels[w]:group,g,shader({...U,id:{value:id}},surface))
 }
 group.position.y=-bottom
 const radius=.38376-bottom
 return {group,pivots,radius,move(z){
  group.position.z=z
  for(const wheel of wheels)wheel.rotation.x=z/radius
 }}
}

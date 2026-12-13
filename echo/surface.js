import * as T from './three.js'
import {illumination} from './illumination.js'
import {ink} from './signs.js'
export async function maps(inputs){
 const maps={},loader=new T.TextureLoader()
 await Promise.all(Object.entries(inputs).map(async ([name,url])=>{
  let tex=await loader.loadAsync(url)
  tex.wrapS=tex.wrapT=T.RepeatWrapping;tex.anisotropy=4;maps[name]=tex
 }))
 return maps
}
const vertex=`
 varying vec3 P,N,C,Q,scale3;
 varying vec2 UV;
 uniform vec3 tint;
 void main(){
  mat4 M=modelMatrix;C=tint;
  #ifdef USE_INSTANCING
   M*=instanceMatrix;
  #endif
  #ifdef USE_INSTANCING_COLOR
   C=instanceColor;
  #endif
  Q=position;
  scale3=vec3(length(M[0].xyz),length(M[1].xyz),length(M[2].xyz));
  P=(M*vec4(position,1.)).xyz;
  N=normalize(transpose(inverse(mat3(M)))*normal);
  UV=uv;gl_Position=projectionMatrix*viewMatrix*vec4(P,1.);
 }`
const fragment=`
 varying vec3 P,N,C,Q,scale3;
 varying vec2 UV;
 uniform float clock,detail,wet,aging,kind,lit,indirectOnly,waterMotion,reflection,probePass;
 uniform vec2 size,leak;
 uniform sampler2D albedo,nr,mirror,grain;
 uniform samplerCube env;
 ${illumination}
 float sq(float x){return x*x;}
 float noise2(vec2 p){return texture2D(grain,(p+.5)/512.).r;}
 float fb(vec2 p){return noise2(p)*.49+noise2(p*2.17)*.24+noise2(p*5.1)*.17+noise2(p*12.4)*.1;}
 float seam(float v){return 1.-smoothstep(.004,.005+fwidth(v),abs(fract(v+.5)-.5));}
 vec3 lightBRDF(vec3 rho,vec3 n,vec3 v,vec3 l,float rough,vec3 f0){
  float ndl=max(0.,dot(n,l));
  vec3 h=normalize(l+v);
  float a2=pow(rough,4.);
  float D=a2/max(.00001,3.14159*sq(sq(max(0.,dot(n,h)))*(a2-1.)+1.));
  float k=sq(rough+1.)*.125;
  vec3 F=f0+(1.-f0)*pow(1.-clamp(dot(v,h),0.,1.),5.);
  return (rho+min(19.,D*.25/(mix(max(dot(n,v),0.),1.,k)*mix(ndl,1.,k)))*F)*ndl;
 }
 float rings(vec2 p,float t){
  vec2 cell=floor(p);
  float h=noise2(cell);
  float life=fract(t+h*22.);
  float dist=length(fract(p)-.5)-life*.46;
  return sin(dist*88.)*exp(-sq(dist/.1))*smoothstep(.0,.18,life)*(1.-life)*step(.39,h);
 }
 void main(){
  vec3 n=normalize(N),v=normalize(cameraPosition-P);
  if(dot(v,n)<0.)n=-n;
  float rail=float(sceneID<.5),fuel=float(sceneID>.5&&sceneID<1.5),works=float(sceneID>1.5);
  if(kind==7.){
   float s=works>.5&&length(source[0]-P)<.42?pulse:1.;
   gl_FragColor=vec4(C*8.*s,1.);return;
  }
  vec3 a=abs(n);
  vec3 T=a.y>.65?vec3(1,0,0):normalize(cross(vec3(0,1,0),n));
  vec3 B=normalize(cross(n,T));
  vec2 uv=vec2(dot(P,T),dot(P,B));
  vec2 world=P.xz+vec2(.25*P.y,P.y);
  float coarse=fb(world*.81);
  if(kind==6.){
   float panel=noise2(floor(vec2(P.y*1.3,(P.z+P.x)*1.49))*13.);
   float cover=smoothstep(.29,.77,fb(uv*3.1)+.17*sin(P.z+P.y*.71));
   vec3 col=key*(.22+panel)*(.24+cover*.96)+sky;
   gl_FragColor=vec4(col,1.);return;
  }
  float pit=noise2(world*131.)*.28+fb(world*18.)*.72;
  vec2 U=uv/(kind==1.?4.87:3.64);
  U+=.056*vec2(coarse-.5,fb(world*.6-8.)-.5);
  if(kind==5.)U=UV;
  vec3 base=texture2D(albedo,U).rgb,data=texture2D(nr,U).rgb;
  if(kind==3.||kind==10.){
   vec3 W=pow(a,vec3(5.));W/=dot(W,vec3(1.));
   base=texture2D(albedo,P.zy*.72).rgb*W.x+texture2D(albedo,P.xz*.72).rgb*W.y+texture2D(albedo,P.xy*.72).rgb*W.z;
   data=texture2D(nr,P.zy*.72).rgb*W.x+texture2D(nr,P.xz*.72).rgb*W.y+texture2D(nr,P.xy*.72).rgb*W.z;
  }
  vec2 xy=clamp(data.xy*2.-1.,-.65,.65);
  vec3 rho=C;
  float rough=.64,metal=0.,pool=0.;
  vec3 q=abs(Q);
  vec3 inset=abs(.5-q)*scale3;
  float edge=min(max(inset.x,inset.y),min(max(inset.y,inset.z),max(inset.x,inset.z)));
  float rim=1.-smoothstep(.001,.018,edge);
  float vertical=fb(vec2((P.x+P.z)*16.+pit*.41,P.y*.51));
  float runs=smoothstep(.49,.75,vertical+.17*(pit-.5));
  float tide=1.-smoothstep(.04,.67,P.y-.32*(coarse-.5));
  float old=aging*(1.-fuel*.72);
  float blotch=coarse*.39+pit*.31+vertical*.30;
  float corrode=old*smoothstep(.511,.691,blotch+.11*rim+.12*tide);
  if(kind==0.||kind==2.){
   rho*=mix(vec3(.78),base*base*2.07,detail);
   rho*=1.-old*(.47*tide+.19*runs+.15*coarse);
   if(kind==2.){
    float seams=max(seam((P.x+P.z)*2.72),seam(P.y*4.2));
    rho*=1.-seams*.58;rough=.42;
   }
   rho=mix(rho,vec3(.064,.036,.016),corrode*.55);
   rho=mix(rho,vec3(.091,.103,.032),old*tide*smoothstep(.37,.64,coarse)*.79);
  }else if(kind==1.){
   float stain=fb(P.xz*2.76)*.25+coarse*.47+base.g*.22+pit*.095;
   float width=rail>.5?1.48:2.18;
   float joints=max(seam(P.z/width),seam(P.x/width));
   float lane=works>.5?1.-smoothstep(.034,.051,abs(abs(P.x)-1.44)):fuel>.5?1.-smoothstep(.034,.067,abs(abs(P.x-1.04)-1.74)):0.;
   rho=mix(C,mix(C*.33,base*base*1.19,.8),detail);
   rho=mix(rho,vec3(.56,.414,.116),lane*smoothstep(.34,.59,pit)*.91);
   rho*=1.-.73*joints*(1.-fuel);
   float depth=clamp((stain-.421+.09*fuel+.04*works+.09*exp(-length(P.xz-leak)*1.4))*78.,0.,18.);
   pool=wet*smoothstep(.05,5.,depth);
   rho*=mix(vec3(1.),exp(-depth*vec3(.093,.066,.043)),wet);
   rough=mix(.81,.144,pool);xy*=1.27*(1.-pool*.887);
  }else if(kind==3.||kind==10.){
   float worn=corrode*.88;
   metal=.38;rough=.34+.31*worn;
   rho*=.97+.38*(pit-.5)+.54*(base.r-.5);
   rho=mix(rho,vec3(.32,.25,.171),old*rim*step(.56,pit)*.64);
   rho=mix(rho,vec3(.19,.051,.014)*(.26+1.42*pit),worn);
   rho*=1.-old*runs*.28;
   // Paint breaks at exposed edges and runoff follows gravity below the flange.
   float bearing=atan(Q.x,Q.z)*1.27324;
   float line=1.-smoothstep(.03,.122,abs(fract(bearing+.5)-.5));
   float track=works*line*step(.78,length(Q.xz))*step(.1,P.y)*step(P.y,2.16);
   float oxidation=smoothstep(.52,.718,blotch+track*.135+.051*tide);
   rho=mix(rho,vec3(.153,.042,.011)*(.1+pit*1.3),oxidation*old*.81);
   rough+=old*oxidation*.196;
   xy*=.31+.72*worn;
  }else if(kind==4.){
   float lines=fb(vec2(P.z*1.71,P.y*97.+P.x*33.)+coarse*1.5);
   rho*=.57+.79*lines;rho=mix(rho,vec3(.25,.155,.085),old*rim*.48);
   xy*=.21;rough=.46;
  }else if(kind==5.){
   rho=pow(base,vec3(2.2))*(1.-old*.72*smoothstep(.53,.73,blotch+.12*rim));
   xy*=.13;
  }else if(kind==8.){
   gl_FragColor=vec4(vec3(.02,.076,.104)+.021*runs,.17+.48*pow(1.-max(dot(v,n),0.),3.)+.077*runs);return;
  }else if(kind>=11.&&kind<=14.){
   rough=kind==11.?.13:kind==12.?.078:kind==13.?.29:.76;
   xy*=.012;
  }else{
   rough=kind==9.?.81:.28;
   rho*=.73+.4*pit;xy*=.16;
  }
  vec3 g=normalize(n+detail*(xy.x*T+xy.y*B));
  rough=clamp(rough+detail*(data.b-.55)*.15,.1,.95);
  vec3 f0=mix(vec3(.04),rho,metal);
  vec3 flux=bounce(P,g);
  if(indirectOnly>.5){gl_FragColor=vec4(flux,1.);return;}
  vec3 ambient=sky*(.58+.31*g.y+.13*g.x);
  if(kind==1.)rho*=albedoScale;
  vec3 col=rho*(ambient+flux);
  if(kind!=1.)col*=mix(.46,1.,smoothstep(-.1,.43,P.y));
  if(probePass>.5){gl_FragColor=vec4(rho*flux+vec3(.012,.015,.018),1.);return;}
  float sv=visibleAt(sunMap,sunMatrix*vec4(P+n*.023,1.),.00038,.00048);
  col+=key*sv*lightBRDF(rho,g,v,sun,rough,f0);
  vec3 ray=spotPos-P;
  float spot=spotCone(-normalize(ray));
  if(spot>.001)col+=vec3(.86,.948,1.)*spot*visibleAt(spotMap,spotMatrix*vec4(P+n*.017,1.),.00022,.001)*lightBRDF(rho,g,v,normalize(ray),rough,f0)*36./(2.45+dot(ray,ray));
  for(int i=0;i<3;i++){
   vec3 L=source[i]-P;
   float falloff=(i==0?pulse:1.)/(.48+dot(L,L));
   if(L.y<0.||falloff<.00012)continue;
   vec4 q=vec4(P+n*.018,1.);
   float vis=i==0?visibleAt(localA,L0*q,.00051,.001):i==1?visibleAt(localB,L1*q,.00051,.001):visibleAt(localC,L2*q,.00051,.001);
   col+=watt[i]*vis*falloff*lightBRDF(rho,g,v,normalize(L),rough,f0);
  }
  if(kind==5.)col+=rho*lit*1.3;
  if(kind==1.){
   vec2 screen=gl_FragCoord.xy/size;screen.y=1.-screen.y;
   float t=clock*waterMotion;
   vec2 delta=P.xz-leak;
   float life=fract(t*.73),dist=length(delta)-life*1.18;
   float ripple=sin(dist*110.)*exp(-sq(dist/.113))*(1.-life)*smoothstep(.0,.16,life);
   screen+=normalize(delta+vec2(.0001))*.019*ripple;
   float wave=sin(P.z*33.+t*1.61)*.017+sin(P.x*44.+t)*.021;
   if(fuel>.5&&(abs(P.z)>4.47||abs(P.x)>6.88))wave+=.152*(rings(P.xz*1.96,t*1.41)+rings(P.zx*2.82,t*1.782));
   screen+=vec2(xy.x,xy.y*1.48+wave)*.071;
   vec2 spread=vec2(.0018,.0071)*rough;
   vec3 refl=texture2D(mirror,screen).rgb*.44+.28*(texture2D(mirror,screen+spread).rgb+texture2D(mirror,screen-spread).rgb);
   float fres=.083+.89*pow(1.-clamp(dot(v,n),0.,1.),3.45);
   col=mix(col,refl,pool*fres*reflection);
   if(fuel>.5)col*=1.-.85*exp(-pow(abs((P.x-.9)*.82),4.)-pow(abs((P.z-.36)*.423),4.));
  }
  if(kind>=11.&&kind<=14.){
   vec3 dir=reflect(-v,n);
   vec3 spec=textureLod(env,dir,1.+rough*4.).rgb;
   float f=pow(1.-clamp(dot(n,v),0.,1.),4.);
   col+=spec*(kind==13.?.47:kind==14.?.009:.063+.91*f)*reflection;
  }
  gl_FragColor=vec4(col,1.);
 }`
export function material(m,U,maps,sign,tint=0xffffff){
 const kind=sign?5:({stone:0,floor:1,tile:2,metal:3,timber:4,window:6,lamp:7,glass:8,paper:9,paint:10,finish:11,carGlass:12,chrome:13,tire:14,ceramic:15})[m]
 if(kind===undefined)throw Error(m)
 const base=kind===0?'lime':kind===1?'floor':kind===2?'blue':'iron'
 return new T.ShaderMaterial({uniforms:{...U,tint:{value:new T.Color(tint)},kind:{value:kind},lit:{value:+!!sign?.backlit},albedo:{value:sign?ink(sign):maps[base]},nr:{value:maps[base+'-nr']}},vertexShader:vertex,fragmentShader:fragment,side:T.DoubleSide,transparent:m==='glass',depthWrite:m!=='glass'})
}

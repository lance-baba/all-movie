import * as T from 'three'
import {illumination} from 'illumination'
export async function maps(data){
 const loader=new T.TextureLoader(),out={}
 await Promise.all(Object.entries(data).map(async ([key,url])=>{
  const tex=await loader.loadAsync(url)
  tex.wrapS=tex.wrapT=T.RepeatWrapping;tex.anisotropy=4
  out[key]=tex
 }))
 return out
}
const vertex=`varying vec3 P,N,C;
varying vec2 UV;
void main(){
 mat4 M=modelMatrix;C=vec3(1.);
 #ifdef USE_INSTANCING
 M*=instanceMatrix;
 #endif
 #ifdef USE_INSTANCING_COLOR
 C=instanceColor;
 #endif
 P=(M*vec4(position,1.)).xyz;N=normalize(transpose(inverse(mat3(M)))*normal);
 UV=uv;gl_Position=projectionMatrix*viewMatrix*vec4(P,1.);
}`
export function finish(U,maps,kind,mark=null){
 const base=kind==='stone'?'lime':kind==='floor'?'floor':kind==='tile'?'blue':'iron'
 return new T.ShaderMaterial({side:T.DoubleSide,uniforms:{...U,albedo:{value:mark||maps[base]},nr:{value:maps[base+'-nr']}},
 defines:{[kind.toUpperCase()]:1},vertexShader:vertex,fragmentShader:`
 varying vec3 P,N,C; varying vec2 UV;
 uniform float clock,detail,wet,weathering;
 uniform vec2 size;
 uniform sampler2D albedo,nr,mirror,grain;
 ${illumination}
 float sq(float x){return x*x;}
 float noise2(vec2 p){return texture2D(grain,(p+.5)/512.).r;}
 float axis(float v){return 1.-smoothstep(.005,.005+fwidth(v)*.9,abs(fract(v+.5)-.5));}
 float spec(vec3 l,vec3 v,vec3 n,float rough){
  vec3 h=normalize(l+v);
  float a2=pow(rough,4.);
  float D=a2/max(.00001,3.14159*sq(sq(max(0.,dot(n,h)))*(a2-1.)+1.));
  float k=sq(rough+1.)*.125;
  return min(14.,D*.25/(mix(max(dot(n,v),0.),1.,k)*mix(max(dot(n,l),0.),1.,k)));
 }
 vec3 illuminate(vec3 rho,vec3 n,vec3 v,vec3 l,float r,vec3 f0){
  float ndl=max(0.,dot(n,l));
  vec3 F=f0+(1.-f0)*pow(1.-max(0.,dot(v,normalize(l+v))),5.);
  return (rho+spec(l,v,n,r)*F)*ndl;
 }
 void main(){
  vec3 n=normalize(N),v=normalize(cameraPosition-P);
  if(dot(v,n)<0.)n=-n;
  vec3 a=abs(n);
  vec3 T=a.y>.65?vec3(1,0,0):normalize(cross(vec3(0,1,0),n));
  vec3 B=normalize(cross(n,T));
  vec2 uv=vec2(dot(P,T),dot(P,B));
  vec2 world=P.xz+vec2(P.y*.01,P.y*.4);
  float macro=noise2(world*.45)*.6+noise2(world*1.37)*.4;
  #ifdef WINDOW
   float pane=noise2(floor(vec2(P.y*1.45,P.z*1.53))*23.);
   float grime=.5*noise2(uv*6.)+.5*noise2(uv*27.);
   float leaf=noise2(uv*2.)*.5+noise2(uv*8.)*.4+noise2(uv*29.)*.1;
   float cover=smoothstep(.46,.69,leaf-.11*sin(P.z*.84));
   vec3 glass=mix(vec3(.9,1.,1.),vec3(.35,.44,.4),smoothstep(.28,.7,macro+.23*grime));
   gl_FragColor=vec4(key*(.52+.68*grime)*glass*(.48+pane)*(1.-.94*cover)+sky*.7,1.);return;
  #endif
  #ifdef BULB
   gl_FragColor=vec4(C*9.,1.);return;
  #endif
  #ifdef LABEL
   uv=UV;
  #elif defined(FLOOR)
   uv=uv/4.6;
  #elif defined(STONE)
   uv/=3.65;
  #elif defined(TILE)
   uv/=2.8;
  #else
   uv/=1.9;
  #endif
  vec3 base=texture2D(albedo,uv).rgb;
  vec3 data=texture2D(nr,uv).rgb;
  #ifdef IRON
   vec3 W=pow(a,vec3(5.));W/=dot(W,vec3(1.));
   base=texture2D(albedo,P.zy*.82).rgb*W.x+texture2D(albedo,P.xz*.82).rgb*W.y+texture2D(albedo,P.xy*.82).rgb*W.z;
   data=texture2D(nr,P.zy*.82).rgb*W.x+texture2D(nr,P.xz*.82).rgb*W.y+texture2D(nr,P.xy*.82).rgb*W.z;
   #endif
   vec2 xy=clamp(data.xy*2.-1.,-.68,.68);
  vec3 rho=C;float r=.74,metal=0.,pool=0.;
  float streak=noise2(vec2((P.x+P.z)*17.,P.y*.61));
  float weather=clamp((macro-.48)*1.7+(streak-.5)*.42+.5,0.,1.)*weathering;
  #if defined(STONE) || defined(TILE)
   rho*=mix(vec3(.84),pow(base,vec3(2.1))*2.65,detail);
   rho*=1.-weather*.52;
   #ifdef TILE
    float seams=max(axis((P.x+P.z)*2.8),axis(P.y*4.));
    rho*=1.-seams*.62;
    r=.42;
   #endif
   rho*=mix(.47,1.,smoothstep(.02,.94,P.y-.34*weather));
  #elif defined(FLOOR)
   float stain=noise2(uv*9.)*.29+macro*.61+base.r*.23;
   float rim=1.-smoothstep(.02,.14,abs(abs(P.x)-2.38));
   float chip=smoothstep(.13,.35,base.g-.05*(streak-.5));
   rho=mix(C,mix(C*.31,base*base*1.16,.85),detail);
   rho=mix(rho,vec3(.51,.3,.054),rim*chip*.85);
   rho*=1.-.66*max(axis(P.z*.346),axis(P.x*.346));
   pool=wet*smoothstep(.446,.65,stain+.049*pump);
   rho*=1.-pool*.57;
   r=mix(.77,.142,pool);
   xy*=1.22*(1.-pool*.83);
  #elif defined(CERAMIC)
   rho=C*.47;xy*=.04;r=.34;
  #elif defined(LABEL)
   rho=pow(base,vec3(2.2))*(1.-.52*weather);
   xy*=.21;
  #else
   metal=.43;
   float pit=noise2(world*45.+P.y*84.)*.26+noise2(world*154.+P.y*103.)*.17;
   float rust=weathering*smoothstep(.68,.96,weather*.53+pit+.17*(1.-base.r)+.14*streak);
   rho=mix(C*(.56+base.r)*(.63+1.6*pit),vec3(.165,.052,.012)*(.15+base.r),rust);
   r=.36+.41*rust;
   xy*=.45;
  #endif
  vec3 g=normalize(n+detail*(xy.x*T+xy.y*B));
  float rough=clamp(r+detail*(data.b-.6)*.22,.12,.95);
  vec3 f0=mix(vec3(.035),rho,metal);
  vec3 flux=bounce(P,g);
  float edge=min(roomSize.x*.5-abs(P.x),roomSize.z*.5-abs(P.z));
  float ao=mix(.44,1.,smoothstep(-.1,.64,edge+abs(n.x)+abs(n.z)))*mix(.48,1.,smoothstep(0.,.45,P.y+abs(n.y)));
  vec3 ambient=sky*(.51+.32*g.y+.2*g.x)*mix(1.,.58,smoothstep(-3.,5.,P.x));
  vec3 col=rho*(ambient+flux)*ao;
  float sunvis=visibleAt(sunMap,sunMatrix*vec4(P+n*.018,1.),.00033,.00048);
  col+=key*sunvis*illuminate(rho,g,v,sun,rough,f0);
  vec3 ray=spotPos-P;
  float spot=spotCone(-normalize(ray));
  if(spot>.001)col+=vec3(1.,.988,.94)*spot*visibleAt(spotMap,spotMatrix*vec4(P+n*.012,1.),.00022,.001)*illuminate(rho,g,v,normalize(ray),rough,f0)*57./(2.+dot(ray,ray));
  vec3 light=practical-P;
  col+=vec3(1.,.29,.058)*illuminate(rho,g,v,normalize(light),rough,f0)*1.59/(.28+dot(light,light));
  #ifdef FLOOR
   vec2 screen=gl_FragCoord.xy/size;screen.y=1.-screen.y;
   float waves=sin(P.x*22.+clock*1.8+P.z)*.13+sin(P.z*39.+clock*.96)*.12;
   vec2 leak=P.xz-(pump>.5?vec2(.72,-1.64):vec2(-1.97,3.18));
   float age=fract(clock*.64),dist=length(leak)-age*.94;
   float ripple=sin(dist*95.)*exp(-sq(dist/.136))*(1.-age)*smoothstep(.0,.18,age);
   screen+=normalize(leak+vec2(.00001))*.009*ripple;
   screen+=vec2(xy.x,xy.y*1.5+waves*.21*pump)*.084;
   vec3 refl=texture2D(mirror,clamp(screen,.002,.998)).rgb;
   float fres=.06+.89*pow(1.-clamp(dot(v,n),0.,1.),4.);
   col=mix(col,refl,pool*fres);
  #endif
  gl_FragColor=vec4(col,1.);
 }`})
}

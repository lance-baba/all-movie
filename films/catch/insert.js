// Shared WebGL/EGL shader extensions. K20 is the rubber ball, K21–26 spray.
const props=`
uniform vec3 ball;
uniform float spin;
vec3 origin(float j){
 return j==0.?vec3(1.1,.2,.25):j==1.?vec3(0.,9.9,-1.25):vec3(-.31,13.72,-1.19);
}
mat2 turn(float h){return mat2(cos(h),sin(h),-sin(h),cos(h));}
float footprint(vec2 p){
 float f=length((p-vec2(.002,-.072))*vec2(1.13,1.))-.031;
 f=min(f,length((p-vec2(.019,-.023))*vec2(1.33,.59))-.028);
 f=min(f,length((p-vec2(.001,.018))*vec2(.76,.83))-.034);
 for(int i=0;i<5;i++){
  float j=float(i);
  f=min(f,length(p-vec2(-.031+.018*j,.089-.002*j*j))-(.0135-.0017*j));
 }
 return f;
}
float prints(vec2 p){
 float stepNo=clamp(floor((p.y+4.38)/.52+.5),0.,7.);
 float age=time-17.67-.49*stepNo;
 float s=mod(stepNo,2.)*2.-1.;
 vec2 local=p-vec2(5.36+.092*s,-4.38+.52*stepNo);
 local.x*=s;
 local=turn(.11+.06*cos(stepNo))*local;
 float fuzz=.004*(N(p*9.)-.5);
 float d=footprint(local*.90);
 return (1.-smoothstep(-.002,.002,d+fuzz))*smoothstep(0.,.084,age-.39*local.y);
}
float projected(vec3 p){
 vec3 l=ball-p;
 float h=dot(l,sun),w=length(l-h*sun);
 return smoothstep(.0,.052,h)*(1.-smoothstep(.145,.172+.018*h,w));
}
`
const moving=`
 if(m==20.)P=ball+.16*xyz;
 if(m>=21.){
  float k=mod(m-21.,3.);
  vec3 o=origin(k);
  float t=time-o.y,force=k==2.?.48:1.;
  if(m<24.){
   t-=c.z*.097;
   float a=c.x*6.283185;
   float radius=.092+(.23+1.65*c.z)*t;
   float h=(1.04+3.31*c.y)*force*t-4.905*t*t;
   P=vec3(o.x+radius*cos(a),h,o.z+radius*sin(a))+xyz*vec3(.76,1.49,.76)*(.002+.005*fract(c.y*17.));
  }else{
   float r=.105+t*(.81+.54*xyz.y);
   float h=t*(1.92+.58*sin(xyz.x*37.)+.39*sin(xyz.z*29.))*force-4.905*t*t;
   P=vec3(o.x+r*xyz.x,h*xyz.y,o.z+r*xyz.z);
  }
  if(t<=0.||t>.96||P.y<-.01)P=vec3(o.x,-.51,o.z);
 }
`
const hero=`
 if(K==20.){
  vec3 u=n;
  u.xz=turn(.36)*u.xz;
  u.yz=turn(spin)*u.yz;
  vec2 st=vec2(atan(u.x,u.z),asin(clamp(u.y,-1.,1.)));
  float scuff=N(st*.93)+.21*N(st*4.3);
  float a=atan(u.x,u.y)+.09;
  float d=length(u.xy)*cos(abs(mod(a+.628319,1.256637)-.628319)-.95993);
  float mark=1.-smoothstep(.299,.315,d+.027*(scuff-.56));
  float bands=1.-smoothstep(.024,.03,abs(abs(u.x)-.706));
  float seam=smoothstep(.005,.016,abs(u.x-.81));
  float worn=smoothstep(.281,.47,scuff+.15*(N(st*16.)-.5));
  vec3 pigment=mix(vec3(.67,.012,.005),vec3(.94,.745,.495),max(bands,mark)*worn);
  pigment*=(.39+.67*scuff+.13*N(st*12.))*(.36+.64*seam)*(.72+.26*worn);
  n=normalize(n+.026*(texture(grain,st*3.).rgb-.5));
  vec3 rayDir=reflect(-v,n);
  float sky=smoothstep(.21,.96,dot(rayDir,normalize(vec3(-1.,.47,-.22))));
  vec3 fill=vec3(.27,.248,.21)*(.64+.33*n.y)+vec3(.037,.078,.096)*max(0.,n.y);
  float edge=pow(1.-sat(dot(v,n)),3.);
  float key=sat(dot(n,sun));
  float shadow=vis(P+.021*n);
  vec3 c=fill*pigment+vec3(2.2,1.37,.93)*key*pigment*(.32+.68*shadow);
  c+=vec3(.94,.82,.67)*(.081*edge+.21*pow(sky,6.)+.69*pow(sat(dot(n,normalize(v+sun))),96.));
  c*=.51+.49*smoothstep(-1.,-.51,n.y);
  outColor=enc(air(c,-v,r));return;
 }
 if(K>=21.){
  if(P.y<.001)discard;
  float grainy=N(P.xy*1.3+P.z*.51)+N(P.zy*6.6)*.42;
  if(K>=24.&&grainy>.74)discard;
  outColor=enc(vec3(.89,.91,.88)*(K>=24.?.025+.21*grainy*grainy+.33*smoothstep(.69,.74,grainy):.039+.69*C.y*C.y));return;
 }
`
const shadows=`
 if(K==14.&&P.y>1.635){
  float well=exp(-9.*max(0.,ball.y-1.80));
  color*=1.-.89*well*exp(-31.*dot(P.xz-ball.xz,P.xz-ball.xz));
  if(P.x>4.8&&P.x<5.99&&P.z<.1&&P.z> -4.8&&time>17.5){
   float wetPrint=prints(P.xz);
   color=mix(color,color*.041+vec3(.004,.007,.007)+(.13*vec3(.85,.74,.51))*(1.-smoothstep(.018,.11,color.r)),wetPrint);
   color+=vec3(.45,.32,.195)*max(prints(P.xz+vec2(.0027,.0035))-wetPrint,0.);
  }
 }
`
const waves=`
 float crest=0.;
 for(int j=0;j<3;j++){
  vec3 o=origin(float(j));
  float t=time-o.y;
  vec2 u=P.xz-o.xz;
  float r0=length(u);
  if(t<0.||t>5.)continue;
  float d=r0-t*1.26+(.22*a.x+.13*b.y+.064*c.x)*min(1.,t*1.9);
  float amp=exp(-abs(d)*3.28-t*.77);
  crest+=amp;
  ripple+=u/max(r0,.01)*amp*.32*cos(31.*d);
 }
`

// GLSL ES 3.0 shared between both sets. Store sqrt(linear radiance) / 3 in RGBA8.
const prolog=`#version 300 es
precision highp float;
precision highp sampler2DShadow;
uniform mat3 cam,light;
uniform vec3 eye,center,sun;
uniform float span,time,focal,aspect,side,dusk,detail,shafts;
uniform vec2 res;
uniform sampler2D grain,mirrorTex,viewTex,depthTex,shore;
uniform sampler2DShadow shadowTex;
const vec3 Y=vec3(0,1,0),lamp=vec3(4.,18.13,-14.);
const float near=.09,far=264.;
float sat(float x){return clamp(x,0.,1.);}
float sq(float x){return x*x;}
vec3 lin(vec3 c){return c*c*9.;}
vec4 enc(vec3 c){return vec4(sqrt(max(c,vec3(0)))/3.,1.);}
vec3 ray(vec2 p){return cam*vec3((p*2.-1.)*vec2(aspect,1.)/focal,1.);}
vec3 lightPos(vec3 p){vec3 v=(p-center)*light;return .5+v*vec3(.5/span,.5/span,-.006);}
vec4 project(vec3 p){
 vec3 v=(p-eye)*cam;
 return vec4(v.xy*vec2(focal/aspect,focal),v.z*(far+near)/(far-near)-2.*far*near/(far-near),v.z);
}
float N(vec2 uv){return texture(grain,uv).r;}
float hash(vec2 v){
 vec3 h=fract(vec3(v.xyx)*.1031);h+=dot(h,h.yzx+33.33);
 return fract((h.x+h.y)*h.z);
}
vec3 solar(){return mix(vec3(6.2,3.29,1.22),vec3(5.7,2.29,.74),dusk);}
float vis(vec3 p){
 vec3 q=lightPos(p);q.z-=.00022;
 if(max(abs(q.x-.5),abs(q.y-.5))>.499)return 1.;
 return texture(shadowTex,q);
}
vec3 clouds(vec3 d){
 float mu=sat(dot(d,sun)),y=max(.001,d.y);
 vec3 low=mix(vec3(1.81,1.72,1.33),vec3(1.51,.637,.27),dusk);
 vec3 high=mix(vec3(.15,.42,.61),vec3(.038,.098,.18),dusk);
 vec3 c=mix(low,high,1.-exp(-y*3.89));
 vec2 uv=d.xz/(y+.129)*vec2(.085,.105)+vec2(.0016*time,.021);
 float ch=N(uv)*.8+.27*N(uv*2.7);
 float a=smoothstep(.37,.64,ch)*smoothstep(.005,.126,y);
 c=mix(c,mix(vec3(.95,.86,.69),vec3(.027,.046,.079),.47+.52*dusk)*(.31+2.*sat(1.-ch)),a);
 c+=solar()*((.095*pow(mu,8.)+.41*pow(mu,82.)+1.32*pow(mu,401.))*(1.-.83*a)+sat((mu-.99972)*5500.)*3.);
 return c;
}
vec3 air(vec3 c,vec3 d,float dist){
 vec3 mist=mix(vec3(.16,.23,.263),vec3(.105,.133,.18),dusk);
 mist+=solar()*(.046+.009*dusk)*pow(sat(dot(sun,d)),8.);
 return mix(c,mist,1.-exp(-dist*mix(.008,.011,dusk)*(1.+.55*dusk*exp(-abs(d.y)*9.))));
}
`
const screen=`
out vec2 uv;
void main(){uv=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(2.*uv-1.,0,1);}`
const solid=`
layout(location=0)in vec3 xyz;
layout(location=1)in vec3 n;
layout(location=2)in vec3 c;
layout(location=3)in float m;
out vec3 P,B,C;flat out float K;
void main(){
 P=xyz;B=n;C=c;K=m;
 if(m==1.)P.x+=.032*sin(time*1.62+xyz.y*1.2+xyz.z)*sin(xyz.x*9.+xyz.y*3.);
 if(m==6.){
  float j=floor(xyz.y/3.);
  vec3 q=vec3(-9.+1.15*time+2.74*cos(j*1.2)+.38*j,10.45+.5*j+.75*sin(time*.65+j*7.94),-11.+2.86*sin(j*1.91));
  P=q+vec3(xyz.x,(xyz.y-3.*j)+abs(xyz.z)*.97*sin(time*3.85+j*2.),xyz.z);
 }
 if(m==5.)P.z+=.081*sin(xyz.y*1.7+time*1.58+xyz.x*.7);
 gl_Position=project(P);
}`
const fs=`in vec2 uv;out vec4 outColor;\n`
const surface=`
in vec3 P,B,C;flat in float K;out vec4 outColor;
void main(){
 if(side<0.&&P.y<-.02)discard;
 vec3 n=normalize(B);vec3 a=abs(n),v=eye-P;float r=length(v);v/=r;
 if(dot(v,n)<0.)n=-n;
 vec2 uv=a.y>max(a.x,a.z)?P.xz:vec2(a.z>a.x?P.x:P.z,P.y);
 if(K==2.)uv=vec2(P.x+P.z*.68,P.y+.23*P.z);
 vec2 w=uv*.176+vec2(.163,.223);
 vec4 tex=texture(grain,w);
 float stains=N(uv*vec2(.129,.024)+.428);
 vec4 fine=texture(grain,w*7.6);
 float m=tex.r+.73*(fine.r-.5);
 float moss=smoothstep(.53,.79,m*.56+.5*stains+.105*exp(-abs(P.y)*.74));
 vec3 base=C;
 vec2 brick=uv*vec2(.79,1.72);
 brick.x+=.5*mod(floor(brick.y),2.);
 vec2 crack=abs(fract(brick+.033*vec2(tex.g,fine.g))-.5);
 float joint=smoothstep(.46,.51,max(crack.x,crack.y));
 if(K==0.&&a.y<.61)base*=1.-.81*joint*detail;
 if(K==2.){
  float f=P.y*1.37+P.x*.29+P.z*.27+tex.r*.93+fine.r*.12;
  float layers=smoothstep(-.97,-.31,sin(6.28*f));
  base*=.39+.54*layers;
  base*=.57+tex.r*.56+fine.r*.33;
  base+=vec3(.12,.091,.056)*smoothstep(.6,.78,m)*layers;
  base+=vec3(.074,.075,.064)*smoothstep(.5,.71,fine.r)*exp(-abs(P.y-.66));
  base*=mix(vec3(1),vec3(.43,.52,.25),moss*smoothstep(.31,.74,n.y));
 }
 if(K==3.)base*=.94-.81*smoothstep(.47,.71,stains*.58+.42*m);
 base=mix(base,vec3(.074,.122,.029),moss*detail*(K==0.?.85:.0));
 if(K==5.)base*=.67+1.03*m;
 if(K==1.)base*=vec3(.78,1.,.59);
 float wet=exp(-abs(P.y)*(dusk>.5?.81:3.4));
 vec3 albedo=mix(C,base*(.15+1.27*m+.39*(stains-.5)+.46*(fine.g-.5)),detail);
 albedo*=1.-.61*wet;
 vec3 bump=vec3(tex.gb-.5,fine.b-.5)+.67*(fine.gbr-.5);
 n=normalize(n+bump*detail*(K==2.?.73:.39));
 float nl=dot(n,sun),nh=sat(dot(n,normalize(v+sun)));
 vec3 q=P+n*.029;
 float lit=vis(q)*.4;
 vec3 t=light[0]*span*.00086,u=light[1]*span*.00086;
 lit+=.15*(vis(q+t)+vis(q-t)+vis(q+u)+vis(q-u));
 vec3 skylight=mix(vec3(.086,.145,.18),vec3(.142,.203,.305),dusk)*(.54+.45*n.y);
 skylight+=vec3(.041,.026,.015)*(.5-.5*n.y);
 skylight*=.5+.5*smoothstep(-.4,1.1,P.y);
 vec3 color=albedo*skylight;
 float glossy=pow(nh,26.+wet*99.)*(.034+wet*.49);
 color+=solar()*lit*(albedo*(K==1.?.43*abs(nl)+.2:sat(nl))+glossy);
 if(K==6.){
  float a=sin(2.7*time+1.7*P.z);
  color=vec3(.005,.007,.009)+.002*a*a;
 }
 if(K==4.)color=C*vec3(11.,7.,3.);
 color=air(color,-v,r);
 outColor=enc(color);
}`
const waterVS=`
out vec3 P;
void main(){
 int i=gl_VertexID/6,k=gl_VertexID%6;
 vec2 q=(vec2(i%180,i/180)+vec2(k==1||k==4||k==5?1.:0.,k==2||k==3||k==5?1.:0.))/90.-1.;
 q=q*25.+pow(abs(q),vec2(7.))*sign(q)*249.;
 float y=.114*sin(1.75*q.y+.7*q.x+time*1.47)+.061*sin(-1.6*q.x+q.y+time*1.84)+.033*sin(3.52*q.y+q.x-time*2.13);
 P=vec3(q.x,y*dusk,q.y);gl_Position=project(P);
}`
const water=`
in vec3 P;
out vec4 outColor;
void main(){
 vec3 rd=normalize(P-eye);float r=length(P-eye);
 vec2 q=P.xz*mix(.44,.27,dusk);
 vec2 a=texture(grain,q*vec2(.18,.63)+time*vec2(.026,-.083)).gb-.5;
 vec2 b=texture(grain,q*vec2(.38,1.27)+time*vec2(-.091,-.17)+a*.067).gb-.5;
 vec2 c=texture(grain,q*vec2(.061,.134)+time*.018).gb-.5;
 vec2 ripple=(a*.48+b*.33+c*.88)*vec2(.6,1.);
 ripple.y+=.06*sin(q.y*16.+q.x*1.2-time*2.28+3.*c.x);
 vec3 n=normalize(vec3(ripple.x,1.,ripple.y)*vec3(.22+1.28*dusk,1.,.21+1.14*dusk));
 vec2 st=gl_FragCoord.xy/res;
 vec2 uv=st+ripple*vec2(.038,.129)*(.46+1.65*dusk)*min(1.,13./r);
 vec3 reflected=lin(texture(mirrorTex,uv).rgb);
 vec3 murk=mix(vec3(.008,.039,.031),vec3(.012,.041,.061),dusk);
 float f=.21+.73*pow(sat(1.+dot(n,rd)),2.);
 vec3 color=mix(murk,reflected,f);
 vec3 l=reflect(rd,n);
 float spec=pow(sat(dot(l,sun)),457.);
 color+=solar()*vis(P)*(.007+spec*1.57)*(1.+.72*dusk);
 if(dusk>.5){
  float gl=length(normalize(rd.xz)-normalize(lamp.xz-eye.xz));
  color+=vec3(1.61,.53,.104)*exp(-gl*22.)*smoothstep(.066,.43,ripple.y);
  float dist=texture(shore,P.xz/84.+.5).r*3.81;
  float foam=0.;
  for(int i=0;i<3;i++)foam+=1.-vis(P+vec3(.05,float(i)*.24,0.));
  float crest=sin(8.*dist+time*2.84+8.*a.x+6.*c.y);
  float spray=exp(-dist*1.7)*smoothstep(.21,.88,.43+crest*.32+ripple.x+a.y+P.y);
  color+=vec3(.59,.74,.83)*(spray*(1.-.21*foam)+smoothstep(.32,.53,ripple.y)*.24);
  color+=vec3(.013,.032,.045)*smoothstep(.03,.28,P.y);
 }
 outColor=enc(air(color,rd,r*.53));
}`
const post=fs+`
float depth(vec2 u){return near*far/(far-texture(depthTex,u).r*(far-near));}
void main(){
 vec3 color=lin(texture(viewTex,uv).rgb);
 vec3 v=ray(uv);float z=depth(uv),r=z*length(v);vec3 rd=normalize(v);
 float noise=hash(gl_FragCoord.xy);
 vec3 P=eye+z*v;
 float lengthRay=min(r,mix(31.,73.,dusk)),h=lengthRay/60.;
 float density=0.,cone=0.;
 vec3 sweep=vec3(cos(time*.71),-.063,sin(time*.71));
 if(shafts>.5)for(int i=0;i<60;i++){
  float s=(float(i)+noise)*h;
  vec3 p=eye+rd*s;
  float m=vis(p);
  float dust=.38+.68*textureLod(grain,p.xy*.145+.08*p.z+time*.009,1.).r;
  density+=m*h*dust*exp(-.034*s);
  if(dusk>.5){
   vec3 l=p-lamp;
   float d=abs(dot(l,sweep));
   float w=.24+.093*d;
   cone+=h*exp(-.5*dot(l-sweep*dot(l,sweep),l-sweep*dot(l,sweep))/(w*w)-.095*d);
  }
 }
 float mu=sat(dot(rd,sun));
 color+=density*solar()*(.0013+.059*pow(mu,3.))*mix(1.,.037,dusk);
 if(dusk>.5){
  vec3 l=lamp-eye;
  float angle=length(normalize(l)-rd);
  color+=vec3(1.,.446,.122)*(cone*.49+2.9*exp(-angle*77.)*step(length(l)-1.59,r));
 }
 vec3 bloom=vec3(0);float ao=0.;
 for(int i=0;i<14;i++){
  float j=float(i)+.5,theta=j*2.39996+noise*.51;
  vec2 dir=vec2(cos(theta),sin(theta))*vec2(1./aspect,1.);
  float dz=z-depth(uv+dir*(.002+.0031*j));
  ao+=smoothstep(.03,.23,dz)*(1.-smoothstep(.24,2.,dz));
  vec3 b=lin(texture(viewTex,uv+dir*.00049*j*j).rgb);
  bloom+=max(vec3(0),b-.78);
 }
 color*=1.-.71*ao/14.;
 color+=bloom*.007;
 color*=mix(1.04,.92,dusk)*(1.-.32*dot(uv-.5,uv-.5)*2.);
 color=max(vec3(0),color-.009);
 vec3 t=clamp(color*(2.51*color+.03)/(color*(2.43*color+.59)+.14),0.,1.);
 t=pow(t,vec3(.48));
 t+=vec3(-.009,.019,.032)*(1.-t.r);
 t+=.026*(hash(gl_FragCoord.xy+floor(time*24.))-.5);
 outColor=vec4(t,1.);
}`
const dustVS=`
out float power;
void main(){
 float i=float(gl_VertexID);
 vec3 p=vec3(9.,7.,21.)*(vec3(hash(vec2(i,2)),hash(vec2(i,3)),hash(vec2(i,4)))-vec3(.5,0,.5));
 p+=vec3(.27*sin(time*.87+i),.31*sin(time*.23+i)+.07*time,.4*cos(time*.75+5.*i));
 power=vis(p)*(.29+.7*sq(sin(i*1.36+time)))+.06;
 gl_Position=project(p);gl_PointSize=clamp(res.x*.018/gl_Position.w,1.,5.);
}`
const dustFS=`
in float power;out vec4 outColor;
void main(){float a=smoothstep(.0,.51,.51-length(gl_PointCoord-.5));outColor=vec4(vec3(.78,.54,.22)*power*a,1.);}`

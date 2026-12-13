const pre=`
uniform mat3 cam,light;
uniform vec3 eye,sun,center;
uniform float span,focal,time,night,flip;
uniform vec2 res;
uniform sampler2D grain,mirrorTex,viewTex;
uniform sampler2DShadow shadeMap;
const float PI=3.14159265;
const vec3 Y=vec3(0.,1.,0.);
float sat(float x){return clamp(x,0.,1.);}
float sq(float x){return x*x;}
float H(vec2 p){
 vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);
}
float N(vec2 p){return texture(grain,p).r;}
vec3 lin(vec3 p){return p*p*12.;}
vec4 packRGB(vec3 p){return vec4(sqrt(max(vec3(0.),p)/12.),1.);}
vec3 shadowCoord(vec3 p){return (p-center)*light*vec3(.5/span,.5/span,-.000227)+.5;}
vec4 project(vec3 p){
 vec3 v=(p-eye)*cam;
 return vec4(v.xy*focal*vec2(.5,1.),v.z*1.000152-.59997,v.z);
}
float shadow(vec3 p,vec3 n){
 vec3 u=shadowCoord(p+n*(.071+.00078*span));
 if(any(greaterThan(abs(u.xy-.5),vec2(.499))))return .91;
 u.z-=.000086;
 vec2 of=vec2(.000224,.000107);
 return .25*(texture(shadeMap,u+vec3(of,0.))+texture(shadeMap,u-vec3(of,0.))+texture(shadeMap,u+vec3(of.y,-of.x,0.))+texture(shadeMap,u-vec3(of.y,-of.x,0.)));
}
float noon(){return smoothstep(.06,.48,sun.y);}
vec3 sunlight(){
 return mix(vec3(3.36,1.71,.68),vec3(2.91,2.53,2.19),noon())*(1.-.998*night);
}
vec3 hazeColor(float m){
 vec3 warm=mix(vec3(.46,.323,.231),vec3(.406,.594,.729),noon());
 warm+=mix(vec3(.432,.227,.093),vec3(.19,.124,.069),noon())*pow(m,6.);
 return mix(warm,vec3(.025,.052,.099)+vec3(.162,.056,.023)*pow(m,3.),night);
}
vec3 sky(vec3 d,bool fine){
 float mu=sat(dot(d,sun)),h=max(.0,d.y),day=noon();
 vec3 up=mix(vec3(.048,.126,.257),vec3(.023,.146,.416),day);
 up=mix(up,vec3(.001,.009,.037),night);
 vec3 c=mix(hazeColor(mu)*1.58,up,1.-exp(-h*5.8));
 vec2 q=d.xz/(h+.072)*vec2(.095,.184)+vec2(.134+.0014*time,.319);
 float b=N(q*.67)+.58*N(q*1.8)+.178*N(q*5.);
 float coverage=smoothstep(.78,1.086,b);
 if(fine){
  vec2 w=q+vec2(N(q*2.3),N(q*.714))*.064;
  float e=N(2.49*w)+.45*N(6.1*w)+.21*N(w*18.6)+.116*N(w*41.41)-.89;
  float g=b+.243*e;
  coverage=smoothstep(.849,1.076,g);
  float cis=smoothstep(.65,.968,N(w*vec2(.53,7.32))+.173*N(w*11.61));
  c+=.15*cis*(1.-night);
 }
 float lit=sat(1.-N(q*.67+sun.xz*.044)*1.13);
 vec3 cloud=mix(vec3(.373,.297,.266),vec3(.541,.682,.795),day);
 cloud+=sunlight()*(.072+.33*pow(mu,4.)+.31*lit);
 cloud=mix(cloud,vec3(.018,.038,.079)+vec3(.16,.083,.055)*pow(mu,5.),night);
 float opacity=.732*coverage*smoothstep(.007,.096,h);
 c=mix(c,cloud,opacity);
 c+=sunlight()*(.061*pow(mu,7.)+.389*pow(mu,67.)+1.3*pow(mu,474.)+4.25*pow(mu,2730.)+16.*smoothstep(.99978,.99984,mu))*(1.-opacity*.72);
 return c;
}
${atmosphere08}
vec3 air(vec3 c,vec3 p){
 vec3 d=p-eye;
 float r=length(d),m=sat(dot(normalize(d),sun));
 float density=mix(.000577,.00043,noon())*(1.-night*.397);
 float f=1.-exp(-pow(density*max(r-66.,0.),1.552)*(.57+.67*exp(-.006*max(0.,p.y))));
 return mix(c,hazeColor(m),f)+scatter(normalize(d),r,1050.,.32*(1.-noon())*(1.-night));
}
`
const screen=`out vec2 uv;void main(){uv=vec2((gl_VertexID<<1)&2,gl_VertexID&2);gl_Position=vec4(uv*2.-1.,0.,1.);}`
const frag=`in vec2 uv;out vec4 result;`
const heavens=frag+`
void main(){
 vec3 rd=normalize(cam*vec3((uv*2.-1.)*vec2(2.,1.)/focal,1.));
 result=packRGB(sky(rd,true));
}`
const inputs=`
layout(location=0)in vec3 xyz;
layout(location=1)in vec3 normal;
layout(location=2)in vec2 uvIn;
layout(location=3)in vec3 tint;
layout(location=4)in float material;`
const caster=inputs+`
out vec2 st;flat out float K;
void main(){
 st=uvIn;K=material;vec3 pos=xyz;
 if(K==14.)pos.z+=320.-time*19.;
 if(K==15.)pos.z+=sign(xyz.x-482.)*14.*(mod(time,3.)-1.5);
 gl_Position=vec4(2.*shadowCoord(pos)-1.,1.);
 if(K==11.||K==16.||(K==14.||K==15.)&&(time<18.||time>=21.)||K>=20.)gl_Position=vec4(2.,0.,0.,1.);
}`
const depthOnly=`in vec2 st;flat in float K; void main(){if(K==6.&&dot(st,st)>.72)discard;}`
const solid=inputs+`
out vec3 P,B,C;out vec2 st;flat out float K;
void main(){
 P=xyz;B=normal;C=tint;st=uvIn;K=material;
 if(K==11.)P.x+=time*6.3;
 if(K==14.)P.z+=320.-time*19.;
 if(K==15.)P.z+=sign(xyz.x-482.)*14.*(mod(time,3.)-1.5);
 if(K==17.||K==19.){
  vec2 v=xyz.xy-vec2(-451.,84.);
  float a=time*.016;
  vec2 pivot=v;
  if(K==19.){
   float t=floor(atan(v.y,v.x)*5.092958+.5)*.19634954;
   pivot=73.69*vec2(cos(t),sin(t));
  }
  P.xy+=mat2(cos(a),sin(a),-sin(a),cos(a))*pivot-pivot;
 }
 if(K==16.){
  float h=abs(xyz.z-tint.x);
  P.y+=sin(time*5.2+tint.y*4.17)*h*.43+sin(time*1.6+tint.y)*1.8;
  P.x+=time*9.2;P.z+=2.3*time;C=vec3(.74,.73,.71);
 }
 if(K==20.){
  float h=abs(xyz.x-tint.x);
  P.y+=sin(time*6.4+tint.y*4.17)*h*.48+sin(time*1.6+tint.y)*1.8+time*5.2;
  P.x+=time*2.4;P.z-=time*9.2;C=mix(vec3(.86),vec3(.067),smoothstep(.64,.934,h));
 }
 if(K==21.)P.x+=time*6.3;
 gl_Position=project(P);
 if((time<3.&&K==16.)||(time>=3.&&K>=20.))gl_Position=vec4(2.,0.,0.,1.);
}`
const surface=`
in vec3 P,B,C;in vec2 st;flat in float K;out vec4 result;
void main(){
 if(flip<0.&&P.y<.03)discard;
 vec3 v=eye-P;float r=length(v);v/=r;
 vec3 n=normalize(B);if(dot(v,n)<0.)n=-n;
 vec3 base=C;
 if(K==6.){
  float g=N(st*.452+P.xz*.014)+.62*N(st*2.7)+.36*N(st*11.3);
  float rad=dot(st,st);
  if(rad>.572+.934*(g-.931)+.391*(H(floor(P.xy*6.+P.z))-.5))discard;
  n=normalize(vec3(B.z*st.x,st.y,-B.x*st.x)+B*sign(dot(B,v))*.64);
  vec2 leaf=texture(grain,P.xy*.76+P.z*.12).gb;
  n=normalize(n+vec3(leaf-.5,g-.93)*1.41);
  base*=max(.09,.53+.46*st.y+.96*(g-.65));
 }
 float lit=shadow(P,n),nl=sat(dot(n,sun)),f=pow(1.-sat(dot(n,v)),4.);
 vec3 skyfill=mix(vec3(.218,.282,.366),vec3(.276,.402,.539),noon())*(1.-.933*night);
 float open=smoothstep(2.,92.,P.y);
 vec4 field=irradiance(P,n);
 vec3 bounce=field.rgb*vec3(.36,.49,.68)*(1.-.93*night);
 skyfill*=.24+.76*field.a;
 if(K==0.||K==7.||K==10.||K==12.)base=weather(base,P.xz+P.y*.79,.79);
 vec3 c=base*(bounce+skyfill*(.43+.44*n.y+.34*open)+sunlight()*lit*nl);
 if(K>0.&&K<6.&&abs(n.y)<.8){
  vec2 grid=st/vec2(K==3.?2.39:1.82,K==4.?3.47:4.075);
  vec2 key=floor(grid);
  vec2 edge=abs(fract(grid)-.5);
  vec2 aa=clamp(fwidth(grid)*.53,.003,.48);
  float seed=dot(C,vec3(43.9,8.3,63.7));
  float room=H(key+seed),flooring=H(vec2(key.y,seed));
  float block=H(vec2(floor(key.x/3.),key.y)+seed);
  vec2 panes=smoothstep(vec2(.448,K==5.?.255:.381)-aa,vec2(.499,.466)+aa,edge);
  float rib=max(panes.x,panes.y);
  vec3 N2=normalize(n+vec3(.009*(flooring-.5),.011*(room-.5),.012*(block-.5)));
  vec3 ref=reflect(-v,N2);
  float x=atan(ref.z,ref.x)*22.+P.x*.009+P.z*.014;
  float horizon=.048+.44*H(vec2(floor(x),1.))-.00162*P.y;
  float mask=smoothstep(horizon-.017,horizon+.028,ref.y);
  vec3 env=mix(vec3(.108,.172,.203)*(.44+.578*H(vec2(floor(x),floor(40.*ref.y))))*(1.-night*.97),sky(ref,false),mask);
  float curtain=smoothstep(.43,.58,room)*smoothstep(.31,.69,block)*.31;
  vec3 pane=(C*.29+vec3(curtain))*(.11*skyfill+.186*sunlight()*nl*lit);
  pane+=env*(.32+.45*f)*C*3.15*(.21+.74*lit+.139*room);
  pane+=sunlight()*lit*.11*pow(sat(dot(ref,sun)),85.);
  float activity=smoothstep(.55,.76,.51*block+.49*flooring+.29*(room-.5));
  vec3 light=mix(vec3(1.23,.55,.163),vec3(.514,.715,1.),smoothstep(.23,.86,flooring));
  pane+=light*(.034+night*.83)*activity*(.27+.76*room);
  vec3 frame=(K==3.?vec3(.64,.521,.394):K==5.?vec3(.523,.565,.573):vec3(.073,.081,.088))*(skyfill*.77+sunlight()*.76*lit*nl);
  float streak=N(vec2(P.x+P.z,P.y*.086)*.13);
  pane=mix(pane,pane*(.82+.26*streak)+bounce*.12,fx.z);
  c=mix(pane,frame,rib*.86)+bounce*.083;
  float seam=1.-smoothstep(.025,.043+fwidth(P.y)*.12,abs(fract(P.y/29.)-.5));
  c*=1.-.48*seam*fx.z;
  if(K==2.||K==5.){
   float strips=1.-smoothstep(.04,.09+aa.x,abs(fract(grid.x*.25)-.5));
   c=mix(c,frame*.91,strips*fx.z*.62);
  }
  if(K==4.||K==2.)c*=.59+.41*smoothstep(.0,.27,fract(grid.y));
  c*=.52+.48*open;
  c+=night*vec3(.004,.012,.044)*(.73+room)*(.3+.7*open);
  if(K==1.||K==3.){
   float t=P.y*.071+P.x*.005-time*1.1;
   vec3 colors=mix(vec3(.075,.614,.969),vec3(.964,.196,.094),.5+.5*sin(t*.5+seed));
   c+=night*colors*(.024+.64*pow(.5+.5*sin(t),8.))*(1.-rib)*smoothstep(76.,142.,P.y);
  }
 }
 if(K==6.)c+=base*skyfill*.19+base*vec3(.726,.862,.218)*pow(sat(dot(-v,sun)),4.)*lit*(1.-night);
 if(K==7.){
  float line=abs(fract(st.x/3.7)-.5);
  c*=.41+.91*smoothstep(.46,.486,line)*step(.37,fract(st.y*.12));
 }
 if(K==8.||K==13.||K==17.||K==19.){
  vec3 wall=K==13.?vec3(.59,.784,.996):K==17.?vec3(1.,.526,.171):C;
  c+=wall*(.036+night*2.34);
 }
 if(K==12.)c*=.79+.39*N(P.xz*.078+P.y*.097);
 if(K==0.&&abs(n.y)>.99&&P.y<4.26)c*=.61+.38*N(P.xz*.08);
 if(K==10.){
  float g=N(P.xz*.014)+.47*N(P.xz*.14)+.25*N(P.xz*1.2);
  c*=.17+.57*g+.17*N(P.xz*.34);
  c*=vec3(.65,.68,.84);
 }
 if(K==11.||K==14.||K==15.){
  c+=C*(.17+.42*night);
  if(C.r>1.)c+=C*2.*night;
 }
 if(K==16.)c+=vec3(.18,.17,.158)*(1.-night);
 if(K==20.)c+=C*vec3(.28,.27,.21);
 if(K==10.||K==12.||K==0.||K==7.){
  if(abs(n.y)>.92&&P.y<6.){
   vec2 t=P.xz/vec2(1.74,1.21);
   if(K!=10.)c*=1.-fx.z*.22*(1.-smoothstep(.01,.052+length(fwidth(t)),min(abs(fract(t.x)-.5),abs(fract(t.y)-.5))));
   c*=.64+.36*field.a;
  }
  if(K==0.&&P.y<5.)c*=1.-fx.z*.63*exp(-.62*abs(P.y-1.04))*(.46+N(P.xz*.109));
 }
 if(K==18.)c=base*.31*(1.-night);
 if(P.y<4.24)c*=.71+.29*smoothstep(.2,3.78,P.y);
 result=packRGB(air(c,P));
}`
const riverVS=`
out vec3 P;
void main(){
 int i=gl_VertexID%6,j=gl_VertexID/6;
 vec2 u=vec2(j%80,j/80)+vec2(i==1||i==2||i==4?1.:0.,i==2||i==4||i==5?1.:0.);
 P=vec3((u.x/80.-.5)*6000.,0.,(u.y/20.-.5)*1200.);
 gl_Position=project(P);
}`
const water=`in vec3 P;out vec4 result;
void main(){
 vec3 rd=normalize(P-eye);
 float r=length(P-eye);
 vec2 uv=gl_FragCoord.xy/res;
 vec2 q=P.xz+time*vec2(-.29,.14);
 vec2 a=texture(grain,q*vec2(.027,.043)).gb-.5;
 vec2 b=texture(grain,q*vec2(.173,.561)+a*.04+time*.024).gb-.5;
 vec2 k=texture(grain,q*vec2(.52,1.36)+.065*b-time*.051).gb-.5;
 vec2 slope=.048*a+.056*b+.042*k;
 slope+=vec2(.008*sin(q.y*.801+time+.3*q.x),.013*cos(q.y*.811+.13*q.x+time));
 float foam=0.;
 for(int j=0;j<3;j++){
  vec2 p=P.xz-vec2(-370.+float(j)*271.+time*6.3,-72.+76.*float(j));
  float along=16.-p.x;
  float dist=abs(p.y)-4.67-along*.241;
  float w=smoothstep(-2.,7.,along)*exp(-abs(dist)*.7-.013*abs(along));
  float churn=smoothstep(25.,48.,along)*exp(-.023*abs(along)-.17*abs(p.y));
  foam+=(w+3.*churn)*(.41+.66*N(q*.53));
  slope.y+=.11*w*cos(dist*3.);
 }
 vec3 n=normalize(vec3(slope.x,1.,slope.y));
 vec2 duv=vec2(dot(n.xz,cam[0].xz),dot(n.xz,cam[2].xz));
 vec2 offset=duv*vec2(.22,1.42)*(.34+.71*exp(-r*.0025));
 vec2 st=uv+offset;
 vec3 refl=lin(texture(mirrorTex,st).rgb)*.72+.14*(lin(texture(mirrorTex,st+.002).rgb)+lin(texture(mirrorTex,st-.002).rgb));
 float f=.26+.716*pow(sat(1.+dot(rd,n)),2.95);
 float s=shadow(P,Y);
 vec3 lake=vec3(.023,.101,.095)*(.37+.63*s);
 if(P.z>210.)lake=vec3(.024,.084,.062);
 vec3 c=mix(lake*(1.-.96*night),refl,f*.917);
 vec3 l=reflect(rd,n);
 c+=sunlight()*s*(3.9*pow(sat(dot(l,sun)),2581.)+.29*pow(sat(dot(l,sun)),176.));
 c+=vec3(.751,.851,.81)*foam*(.25+.75*s)*(1.-night*.921);
 result=packRGB(air(c,eye+(P-eye)*.49));
}`
const post=frag+`
void main(){
 vec3 x=lin(textureLod(viewTex,uv,0.).rgb);
 vec3 level=lin(textureLod(viewTex,uv,1.).rgb);
 vec3 c=mix(x,level,.145);
 for(int j=2;j<=5;j++){
  vec3 b=lin(textureLod(viewTex,uv,float(j)).rgb);
  c+=max(vec3(0.),b-.38)*.073+b*(night*.042);
 }
 c*=mix(.88,.685,noon())*(1.+.38*night);
 c=max(vec3(0.),c-mix(.019,.004,night));
 c*=vec3(1.054,1.014,.971);
 c*=1.-.46*dot(uv-.5,uv-.5);
 vec3 film=c*(2.51*c+.03)/(c*(2.43*c+.59)+.14);
 film=mix(vec3(dot(film,vec3(.265,.64,.095))),film,.784);
 film=pow(max(vec3(0.),film),vec3(.481));
 film+=vec3(.011,.028,.041)*(1.-film);
 film+=(H(gl_FragCoord.xy+floor(time*24.))-.5)*.012;
 result=vec4(film,1.);
}`

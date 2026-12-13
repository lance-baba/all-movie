// GLSL ES 3.0 shared between both sets. Store sqrt(linear radiance) / 3 in RGBA8.
const prolog=`#version 300 es
precision highp float;
precision highp sampler2DShadow;
uniform highp sampler3D volume;
uniform float bounce;
uniform mat3 cam,light;
uniform vec3 eye,center,sun;
uniform float setId,span,time,focal,aspect,side,dusk,detail,shafts;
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
// Height, dH/dx, dH/dz. Phase velocity follows deep water dispersion.
vec3 train(vec2 q,vec2 axis,float amplitude,float phase){
 float f=dot(q,axis)+phase-sqrt(9.81*length(axis))*time;
 return amplitude*vec3(sin(f)-.091*cos(2.*f),axis*(cos(f)+.182*sin(2.*f)));
}
vec3 swell(vec2 q){
 return train(q,vec2(.41,.77),.148,.2)+train(q,vec2(-.99,.63),.089,3.9)
       +train(q,vec2(.315,1.66),.067,2.54)+train(q,vec2(1.84,-.282),.039,4.61)
       +train(q,vec2(-1.86,2.72),.038,3.47)+train(q,vec2(2.91,2.44),.022,1.52);
}

vec3 solar(){return mix(vec3(6.2,3.29,1.22),vec3(5.7,2.29,.74),dusk);}
vec3 realDir(vec3 d){return vec3(d.x,d.y*side,d.z);}
vec3 torch(){return realDir(eye+cam*vec3(.21,-.22,.09))+Y*(1.-side)*.0155;}
vec4 conePos(vec3 p){
 vec3 v=realDir(p-torch())*cam;
 return vec4(v.xy*.97,v.z*1.006-.126,v.z);
}
float beam(vec3 d){
 vec2 u=(realDir(d)*cam).xy/max(.01,dot(cam[2],realDir(d)));
 vec2 centerBeam=vec2(.244*sin(time*1.49-1.9),-.046+.128*cos(time*2.13));
 float a=length(u-centerBeam);
 return .78*exp(-7.*a*a)+.39*(1.-smoothstep(.235,.352,a))+.088*exp(-66.*abs(a-.288));
}
float vis(vec3 p){
 if(setId==3.){
  vec4 c=conePos(p);vec3 s=c.xyz/c.w*.5+.5;
  if(c.w<=.02||any(greaterThan(abs(s.xy-.5),vec2(.5))))return 0.;
  return texture(shadowTex,s-vec3(0.,0.,.000028));
 }
 vec3 q=lightPos(p);q.z-=.00022;
 if(max(abs(q.x-.5),abs(q.y-.5))>.499)return 1.;
 return texture(shadowTex,q);
}
vec4 probe(vec3 pos){
 vec3 uv=(pos/(setId==3.?.27:mix(.38,.65,dusk))+vec3(32.,3.,40.+11.*dusk))/vec3(64,40,80);
 vec3 f=smoothstep(vec3(.405),vec3(.5),abs(uv-.5));
 vec4 p=texture(volume,uv);
 return mix(vec4(p.rgb*p.rgb,p.a),vec4(.011,.016,.023,.84),max(f.x,max(f.y,f.z)));
}
vec3 clouds(vec3 d){
 if(setId==2.)return vec3(6.9,5.41,3.37)*(.67+.32*d.y);
 if(setId==3.)return vec3(0);
 float mu=sat(dot(d,sun)),y=max(.001,d.y);
 vec3 low=mix(vec3(1.81,1.72,1.33),vec3(1.82,.56,.152),dusk);
 vec3 high=mix(vec3(.15,.42,.61),vec3(.012,.056,.107),dusk);
 vec3 c=mix(low,high,1.-exp(-y*5.9));
 vec2 uv=d.xz/(y+.104)*vec2(.098,.185)+vec2(.0016*time,.021);
 vec2 dir=normalize(sun.xz);
 // Slanted cumulus deck: extinction and front-to-back in-scattering.
 float clear=1.;vec3 fog=vec3(0);
 vec2 w=uv+vec2(N(uv*.47),N(.37*uv+vec2(.4,.72)))*.085;
 float edge=.081*N(w*3.14)+.099*N(w*8.)+.04*N(w*17.);
 edge+=.05*(N(w*44.)-.48);
 for(int i=0;i<7;i++){
  float z=float(i)/6.;
  vec2 p=w*(1.+z*.123)+z*.034;
  float g=N(p*.78)+.42*N(p*2.12)+edge+.137*(N(p*6.785)-.5);
  float rho=smoothstep(.598,.84,g-.73*sq(z-.5))*smoothstep(.007,.135,y);
  float shade=N(.78*p+dir*.019)+.42*N(p*2.12+dir*.054)+edge;
  float transmit=exp(-8.*max(0.,shade-.62));
  vec3 cold=mix(vec3(.006,.017,.033),vec3(.081,.119,.177),z);
  vec3 hot=vec3(1.,.369,.106)*(.12+1.72*pow(mu,12.))*(.071+transmit)*(.96-z*.64);
  fog+=clear*rho*(cold+hot)*mix(4.,.79,dusk);
  clear*=1.-rho;
 }
 c=c*clear+fog;
 float cirrus=N(w*vec2(7.,33.)+time*.003);
 c*=.91+.134*cirrus;
 c=mix(c,low,smoothstep(.97,1.,1.-y)*.39);
 c+=solar()*((.065*pow(mu,7.)+.48*pow(mu,80.)+2.5*pow(mu,939.))*(.109+.89*clear)+sat((mu-.99978)*8800.)*6.);
 return c;
}
vec3 air(vec3 c,vec3 d,float dist){
 if(setId==3.)return c*exp(-.027*dist)+vec3(.007,.013,.024)*(1.-exp(-.14*dist));
 vec3 mist=mix(vec3(.127,.211,.244),vec3(.038,.078,.114),dusk);
 mist+=solar()*(.047-.025*dusk)*pow(sat(dot(sun,d)),8.);
 float bank=exp(-abs(d.y)*9.5);
 float depthFog=dist*mix(.008,.009,dusk)*(1.+dusk*bank*.48);
 depthFog+=dusk*smoothstep(35.,98.,dist)*(.27+bank*.43);
 depthFog+=dusk*bank*smoothstep(15.,48.,dist)*(.08+.81*N(d.xy*vec2(.81,3.31)+.003*time));
 mist+=vec3(.024,.018,.012)*dusk*smoothstep(37.,95.,dist);
 mist+=vec3(.215,.119,.036)*dusk*pow(sat(dot(sun,d)),18.)*smoothstep(22.,115.,dist);
 float high=eye.y+d.y*dist;
 depthFog+=dusk*.71*exp(-max(0.,high)*.42)*smoothstep(14.,45.,dist);
 return mix(c,mist,1.-exp(-depthFog));
}
`
const caster=`layout(location=0) in vec3 xyz;
void main(){gl_Position=setId==3.?conePos(xyz):vec4(2.*lightPos(xyz)-1.,1.);}`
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
 if(m==1.||m==8.)P.x+=.032*sin(time*1.62+xyz.y*1.2+xyz.z)*sin(xyz.x*9.+xyz.y*3.);
 if(m==6.){
  float j=floor(xyz.y/3.+.14);
  vec3 q=vec3(-9.+1.15*time+2.74*cos(j*1.2)+.38*j,10.45+.5*j+.75*sin(time*.65+j*7.94),-11.+2.86*sin(j*1.91));
  float flap=sin(time*4.38+j*1.82)*(.49+.38*sin(j+time*1.97));
  float u=abs(xyz.z);
  float tilt=flap-.67*max(0.,u-.41)*sin(time*4.38+j*1.82+1.3);
  P=q+vec3(xyz.x+.21*xyz.z,(xyz.y-3.*j)+u*sin(tilt)+.27*xyz.z,xyz.z*cos(tilt));
 }
 if(m==5.)P.z+=.081*sin(xyz.y*1.7+time*1.58+xyz.x*.7);
 gl_Position=project(P);
}`
const fs=`in vec2 uv;out vec4 outColor;\n`
const surface=`
uniform sampler2D deckTex;
in vec3 P,B,C;flat in float K;out vec4 outColor;
void main(){
#ifdef DECK_PASS
 if(P.y<(setId==2.?1.644:.02))discard;
#else
 if(side<0.&&P.y<-.02)discard;
#endif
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
 float mineral=N(uv*vec2(.77,.21)+tex.r*.09);
 float pits=smoothstep(.49,.74,.56*fine.r+.31*tex.r+.24*N(uv*3.61));
 float drips=N(uv*vec2(1.316,.089)+.018*fine.gb);
 float oxide=stains*.49+drips*.31+tex.r*.20;
 vec3 geoN=n;
 vec2 brick=uv*vec2(.79,1.72);
 brick.x+=.5*mod(floor(brick.y),2.);
 vec2 crack=abs(fract(brick+.033*vec2(tex.g,fine.g))-.5);
 float joint=smoothstep(.46,.51,max(crack.x,crack.y));
 if(K==0.){
  float salt=smoothstep(.35,.73,mineral*.41+oxide*.61);
  base*=vec3(1.08,.973,.82)*(.55+.61*salt+.29*mineral);
  base=mix(base,vec3(.077,.073,.058),.83*pits);
  if(a.y<.61)base*=1.-.83*joint;
  base*=1.-.7*smoothstep(.54,.69,oxide);
  vec2 guv=fract(brick+.033*vec2(tex.g,fine.g))-.5;
  vec2 bevel=sign(guv)*smoothstep(vec2(.4),vec2(.499),abs(guv));
  n=normalize(n+detail*.21*vec3(bevel.x*abs(n.z),bevel.y,bevel.x*abs(n.x)));
 }
 if(K==2.){
  float f=P.y*2.31+P.x*.54+P.z*.46+tex.r*1.75+mineral*.22+fine.r*.12;
  float shale=smoothstep(.41,.66,oxide+.31*(mineral-.5));
  base=mix(vec3(.055,.071,.086),vec3(.197,.172,.14),shale)*(.58+.41*min(C.r*8.,1.));
  base*=.75+.38*mineral+.24*fine.g;
  base+=vec3(.14,.128,.081)*smoothstep(.76,.84,tex.r*.6+mineral*.48);
  n.y+=.21*sin(6.28*f)*detail;
  float layers=smoothstep(-.97,-.46,sin(6.28*f+1.3*tex.r+.69*fine.g));
  base*=.32+.46*layers;
  base*=.62+.64*mineral;
  base*=1.-.41*smoothstep(.53,.65,drips);
  base+=vec3(.053,.042,.031)*smoothstep(.55,.76,m)*smoothstep(.14,.39,n.y);
  base*=1.-.49*smoothstep(.57,.75,tex.r+.31*fine.r);
  base*=.57+tex.r*.56+fine.r*.33;
  base+=vec3(.12,.091,.056)*smoothstep(.6,.78,m)*layers;
  base+=vec3(.074,.075,.064)*smoothstep(.5,.71,fine.r)*exp(-abs(P.y-.66));
  base*=mix(vec3(1),vec3(.43,.52,.25),moss*smoothstep(.31,.74,n.y));
 }
 if(K==3.){
  base*=1.28-.48*smoothstep(.43,.66,oxide);
  base=mix(base,vec3(.132,.075,.042),smoothstep(.637,.729,oxide+.16*(fine.g-.4)));
  base*=1.-.32*joint;
 }
 if(K==7.)base*=vec3(1.,.86,.61)*(.55+mineral);
 if(K==8.)base*=vec3(.55,.89,.62);
 base=mix(base,vec3(.074,.122,.029),moss*detail*(K==0.?.85:.0));
 if(K==5.){
  float x=abs(P.x);float z=P.z;
  vec2 b=vec2(x-(z< -7.?3.6:z<0.?3.79:4.21),P.y-(z< -7.?5.82:z<0.?5.264:6.04));
  float l=length(b),a=atan(b.y,b.x);
  float annulus=abs(l-.222);
  float rune=min(abs(l-.306),min(annulus,abs(l-.152-.11*pow(abs(cos(6.*a)),10.))));
  if((rune<.016||abs(b.x)<.015&&abs(b.y)<.94||l<.081)&&m>.27)base=vec3(.79,.441,.134);
  base*=.55+1.08*m;
 }
 if(K==1.)base*=vec3(.78,1.,.59);
 // Material discontinuities in metres. Grout and failing glaze share the same grid.
 float puddle=0.,rust=0.,coat=0.;
 float scaleField=N(uv*.071+tex.gb*.025);
 float seep=.35*scaleField+.21*stains+.13*mineral+.16*drips+.15*fine.r;
 float streak=smoothstep(.48,.68,seep+.16*(drips-.5));
 float crust=smoothstep(.55,.589,seep+.111*(fine.g-.5));
 float tide=exp(-abs(P.y-.32-.034*tex.r-.019*fine.r)*8.);
 if(K==10.||K==14.){
  vec2 g=uv/(K==10.?.15:.41);
  float tile=hash(floor(g));
  vec2 border=fract(g)-.5;
  float aa=min(.23,.55*max(fwidth(g.x),fwidth(g.y)));
  float k=max(abs(border.x),abs(border.y))+.037*(fine.b-.5);
  float seam=smoothstep(.483-aa,.50+aa,k);
  float missing=smoothstep(.649,.68,seep+.22*(tile-.5)+.145*(fine.b-.5));
  if(K==14.)base*=mix(vec3(.74,.68,.59),vec3(.27,.253,.22),step(.966,tile));
  base*=.71+.43*tile;
  base=mix(base,vec3(.079,.057,.041),missing*.89+.05*crust);
  base*=1.-.79*seam-.13*missing;
  vec2 bevel=sign(border)*smoothstep(vec2(.427),vec2(.491),abs(border))*(1.-aa*4.);
  n=normalize(n+detail*.131*(a.y>.65?vec3(bevel.x,0.,bevel.y):vec3(bevel.x*a.z,bevel.y,bevel.x*a.x)));
  coat=(1.-seam)*(1.-missing);
  if(K==14.)puddle=smoothstep(.382,.461,.47*scaleField+.46*tex.r+.07*mineral+.022*fine.b-.041*seam);
 }
 if(K==11.||K==15.||K==3.){
  float peel=smoothstep(.617,.646,seep+.065*(fine.b-.5)+.084*(pits-.5));
  base=mix(base,vec3(.119,.076,.052)*(.48+mineral),peel);
  base*=1.-.58*streak;
  base+=vec3(.129,.116,.098)*max(0.,crust-peel);
 }
 if(K==12.||K==7.||K==15.){
  rust=smoothstep(.571,.635,seep+.18*(fine.b-.5)+.11*(fine.r-.5)+.074*(mineral-.5));
  if(K!=12.)rust*=.61;
  base=mix(base,vec3(.174,.052,.012)*(.21+mineral*1.36),rust);
  base*=.8+.4*fine.b;
  coat=1.-rust;
 }
 if(K==13.)base*=.52+.7*N(uv*vec2(.46,6.92)+fine.gb*.014);
 if(K==16.)base*=.79+.175*sin(uv.y*335.+.14*fine.g)*smoothstep(.39,.44,fine.r)-.49*streak;
 if(K==18.)base*=.55+.31*mineral-.32*streak;
 if(K>=10.&&K<16.||K==0.||K==3.){
  base*=1.-.27*crust;
  base*=mix(vec3(1.),vec3(.23,.295,.142),sat(tide*.95+streak*.47));
  if(a.y<.5)base*=1.-.46*smoothstep(.56,.635,oxide+.21*(fine.r-.5));
 }
 float wet=setId==3.?0.:exp(-abs(P.y)*(dusk>.5?.81:3.4));
 vec3 albedo=mix(C,base*(.15+1.27*m+.39*(stains-.5)+.46*(fine.g-.5)),detail);
 if(K>=10.)albedo=mix(C,base*(.44+.94*m+.22*(fine.g-.5)),detail);
 albedo*=1.-.61*wet-.44*puddle*detail;
 vec3 bump=vec3(tex.gb-.5,fine.b-.5)+.67*(fine.gbr-.5);
 n=normalize(n+bump*detail*(K==2.?.72:K>=10.?.18-.11*coat+.13*rust:.34));
 float nl=dot(n,sun),nh=sat(dot(n,normalize(v+sun)));
 vec3 q=P+n*.029;
 float lit=vis(q)*.4;
 vec3 t=light[0]*span*.00086,u=light[1]*span*.00086;
 lit+=.15*(vis(q+t)+vis(q-t)+vis(q+u)+vis(q-u));
 vec3 skylight=mix(vec3(.079,.156,.212),vec3(.142,.203,.305),dusk)*(.54+.45*n.y);
 skylight+=vec3(.036,.031,.019)*(.5-.5*n.y);
 skylight*=.5+.5*smoothstep(-.4,1.1,P.y);
 vec4 field=probe(P+geoN*mix(.43,.71,dusk));
 vec3 indirect=field.rgb*mix(.72,.51,dusk);
 vec3 ambient=skylight*(.205+field.a*1.32)+bounce*indirect;
 if(setId==2.)ambient=skylight*(.28+field.a*1.04)+1.74*bounce*indirect;
 vec3 color=albedo*ambient;
 if(K==3.&&dusk>.5)color+=albedo*vec3(.086,.119,.177)*(.69+.28*n.y);

 if(dusk>.5){
  float cabin=length(P-vec3(7.,7.44,-11.09));
  float tower=length(P-lamp);
  color+=albedo*vec3(1.,.362,.119)*(1.72/(.56+cabin*cabin)+2.31/(.39+tower*tower));
 }else if(setId==0.){
  vec3 d=P-vec3(0,2.86,-10.);
  color+=albedo*vec3(1.,.314,.061)*1.14/(.3+dot(d,d));
 }
 float edge=pow(1.-sat(dot(n,v)),4.);
 color+=wet*edge*vec3(.061,.128,.149)*field.a;
 if(K==7.)color+=vec3(.296,.161,.039)*(.01+.037*field.a+edge*.54+1.86*pow(sat(dot(reflect(-v,n),normalize(vec3(.53,.63,.42)))),39.));
 if(K==5.)color+=base*vec3(.046,.036,.025);

 float gloss=(K==7.?.56:K==2.?.13:.05)+wet*.79;
 float glossy=pow(nh,18.+wet*97.+41.*pits)*gloss;
 if(K==8.)color+=base*vec3(.65,.69,.22)*(.05+lit*.27);
 glossy+=coat*(.091*pow(nh,31.)+.43*pow(nh,174.));
 color+=solar()*lit*(albedo*(K==1.?.43*abs(nl)+.2:sat(nl))+glossy);
 if(K==6.){
  float a=sin(2.7*time+1.7*P.z);
  color=vec3(.005,.007,.009)+.002*a*a;
 }
 if(K==4.)color=C*vec3(15.,9.,4.)*(1.-.18*(1.-dusk)*sin(P.x*74.+time*17.));
 if(K==9.)color=C*(.62+.46*tex.r+.52*fine.r)*(1.1+.91*lit);
 if(K==8.)color*=.68;
 if(K==2.){
   color*=1.-.51*exp(-abs(P.y)*.82);
   color+=vec3(.057,.102,.116)*pow(sat(dot(n,normalize(v+vec3(.13,.84,.38)))),12.)*(.19+wet);
   color*=1.-.71*dusk*smoothstep(36.,54.,r);
  }
 if(setId==3.){
  vec3 l=torch()-P;
  vec3 L=normalize(l);
  float flux=beam(-L)*vis(P+geoN*.012)*42./(1.+dot(l,l));
  float shine=pow(sat(dot(normalize(L+v),n)),47.);
  color=albedo*(vec3(.023,.036,.061)*(.62+.32*n.y)+bounce*field.rgb*.14);
  color+=vec3(.81,.923,1.)*flux*(albedo*sat(dot(n,L))+shine*(K==12.?.38*(1.-rust):.046));
  vec3 dl=vec3(2.54,3.48,-6.)-P;
  color+=albedo*vec3(.47,.77,1.)*max(0.,dot(n,normalize(dl)))*3.6/(.42+dot(dl,dl));
  if(K==4.)color=vec3(1.71,3.61,5.);
 }
#ifndef DECK_PASS
 if(K==14.&&side>0.){
  vec2 at=gl_FragCoord.xy/res;
  vec2 duv=(tex.gb-.5)*.023+(fine.gb-.5)*.013;
  vec3 reflected=lin(texture(deckTex,at+duv).rgb);
  color=mix(color,reflected,detail*(.093+edge*.84)*puddle);
 }
#endif
 if(setId==2.&&P.x< -8.6)color+=vec3(.138,.115,.063);
 color=air(color,-v,r);
 outColor=enc(color);
}`
const waterVS=`
out vec3 P;
void main(){
 int i=gl_VertexID/6,k=gl_VertexID%6;
 vec2 q=(vec2(i%180,i/180)+vec2(k==1||k==4||k==5?1.:0.,k==2||k==3||k==5?1.:0.))/90.-1.;
 q=q*25.+pow(abs(q),vec2(7.))*sign(q)*249.;
 float y=0.;
 if(dusk>.5)y=swell(q).x*(1.-smoothstep(38.,135.,length(q)));
 P=vec3(q.x,y*dusk,q.y);gl_Position=project(P);
}`
const water=`
in vec3 P;
out vec4 outColor;
void main(){
 vec3 rd=normalize(P-eye);float r=length(P-eye);
 vec2 q=P.xz;
 vec2 st=gl_FragCoord.xy/res;
 vec2 scale=mix(vec2(.137,.234),vec2(.054,.138),dusk);
 vec2 a=texture(grain,q*scale+time*vec2(-.012,-.071)).gb-.5;
 vec2 b=texture(grain,q*scale*3.72+time*vec2(.037,-.166)+a*.035).gb-.5;
 vec2 c=texture(grain,q*scale*1.9+.18*b+time*.062).gb-.5;
 vec3 sea=swell(q);
 vec2 slope=sea.yz;
 slope+=(train(q,vec2(1.74,6.72),.016,2.9)+train(q,vec2(-7.14,2.68),.011,.38)).yz;
 vec2 ripple=slope*dusk+(a*.68+b*.48+c*.38)*mix(.123,.56,dusk);
 if(dusk<.5){
  vec2 tile=floor(q/2.4);
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   vec2 key=tile+vec2(i,j);
   float k=hash(key),t=fract(k*3.1+time*.53);
   vec2 u=q-2.4*(key+.17+.66*vec2(k,hash(key+1.337)));
   float h=length(u),f=h-1.68*t;
   ripple+=u/max(h,.01)*.126*cos(53.*f)*exp(-abs(f)*9.)*sq(1.-t)*smoothstep(.03,.14,t);
  }
 }
 vec3 n=normalize(vec3(-ripple.x,1.,-ripple.y));
 vec2 uv=st+vec2(dot(vec3(ripple.x,0.,ripple.y),cam[0]),dot(vec3(ripple.x,0.,ripple.y),cam[2]))*vec2(.065,.265)*min(1.,13./r);
 vec2 off=vec2(.001,.002)*(.68+.39*dusk);
 vec3 reflected=lin(texture(mirrorTex,uv).rgb)*.64+.18*(lin(texture(mirrorTex,uv+off).rgb)+lin(texture(mirrorTex,uv-off).rgb));
 vec3 murk=mix(vec3(.004,.028,.024),vec3(.003,.039,.062),dusk);
 float f=.113+.82*pow(sat(1.+dot(n,rd)),2.4);
 vec3 color=mix(murk,reflected,f);
 vec3 l=reflect(rd,n);
 float spec=pow(sat(dot(l,sun)),756.);
 vec2 u=P.xz;
 float shadow=vis(P)*.33;
 for(int i=0;i<5;i++){
  float th=float(i)*2.4;
  shadow+=.134*vis(P+vec3(sin(th),.073,cos(th))*mix(.22,.82,dusk));
 }
 color+=solar()*shadow*(.004+spec*1.44);
 if(dusk>.5){
  float gl=length(normalize(rd.xz)-normalize(lamp.xz-eye.xz));
  color+=vec3(1.13,.398,.115)*exp(-gl*21.)*smoothstep(.08,.41,ripple.y);
  float dist=texture(shore,P.xz/84.+.5).r*3.81;
  vec2 flow=q*.14-time*vec2(.036,.083)+.077*slope;
  float body=N(flow)+N(flow*3.2)*.6+.21*N(flow*10.)+.083*N(flow*28.);
  float surf=.5+.5*sin(5.3*dist+3.1*time+2.4*body);
  float roll=smoothstep(-.23,.29,sea.x);
  float wave=exp(-dist*1.26)*(1.15+.46*surf+1.41*roll);
  float bubbles=smoothstep(.26,.69,wave*.49+body*.84-.945);
  float lace=exp(-1.06*dist)*smoothstep(.41,.57,abs(.64-body)*1.71);
  float crest=smoothstep(.253,.424,sea.x)*smoothstep(.87,1.32,body);
  float lace2=N(flow*8.+a*.081);
  float lather=N(flow*12.+.144*b);
  float spray=(.98*bubbles+.44*lace+.74*crest)*(.17+.68*lace2+.68*lather);
  spray+=.43*exp(-dist*.66)*smoothstep(.54,.85,lace2+.46*lather-.12*surf);
  color+=mix(vec3(.164,.251,.344),vec3(.69,.711,.69),shadow)*spray;
  color+=vec3(.008,.059,.076)*roll*(.35+.66*shadow);
  float skyGlitter=pow(sat(dot(normalize(sun.xz),normalize(rd.xz))),51.);
  color+=solar()*.22*skyGlitter*pow(sat(dot(l,sun)),16.)*(1.-min(.91,spray));
  color+=vec3(.14,.24,.26)*smoothstep(.43,.677,length(ripple))*smoothstep(.39,.81,lace2);
 }else{
  color+=vec3(.024,.091,.047)*shadow*(.48+.39*a.y);
  color+=vec3(.091,.027,.009)*smoothstep(.031,.1,ripple.y)*exp(-abs(P.x)*.86);
 }
 outColor=enc(air(color,rd,r*.53));
}`
const post=fs+`
float depth(vec2 u){return near*far/(far-texture(depthTex,u).r*(far-near));}
void main(){
 // Filter high contrast subpixel edges in perceptual space.
 vec3 mid=texture(viewTex,uv).rgb;
 vec2 dx=vec2(.72/res.x,0),dy=vec2(0,.72/res.y);
 vec3 x1=texture(viewTex,uv+dx).rgb,x2=texture(viewTex,uv-dx).rgb;
 vec3 y1=texture(viewTex,uv+dy).rgb,y2=texture(viewTex,uv-dy).rgb;
 float gx=length(x1-x2),gy=length(y1-y2);
 vec3 avg=.5*mix(x1+x2,y1+y2,(gx+.001)/(gx+gy+.002));
 vec3 color=lin(mix(mid,avg,.47*smoothstep(.036,.24,gx+gy+length(avg-mid))));
 vec3 v=ray(uv);float z=depth(uv),r=z*length(v);vec3 rd=normalize(v);
 float noise=hash(gl_FragCoord.xy);
 vec3 P=eye+z*v;
 float lengthRay=min(r,mix(31.,73.,dusk)),h=lengthRay/60.;
 float density=0.,cone=0.;
 vec3 sweep=vec3(cos(time*.71),-.063,sin(time*.71));
 if(shafts>.5&&setId!=3.)for(int i=0;i<60;i++){
  float s=(float(i)+noise)*h;
  vec3 p=eye+rd*s;
  float m=vis(p);
  float dust=.31+.79*textureLod(grain,p.xy*.145+.08*p.z+time*.009,1.).r;
  density+=m*h*dust*exp(-.034*s);
  if(dusk>.5){
   vec3 l=p-lamp;
   float d=abs(dot(l,sweep));
   float w=.24+.093*d;
   cone+=h*exp(-.5*dot(l-sweep*dot(l,sweep),l-sweep*dot(l,sweep))/(w*w)-.095*d);
  }
 }
 float mu=sat(dot(rd,sun));
 color+=density*solar()*(setId==2.?(.00069+.0063*pow(mu,3.)):(.0013+.067*pow(mu,3.)))*mix(1.,.037,dusk);
 if(dusk>.5){
  vec3 l=lamp-eye;
  float angle=length(normalize(l)-rd);
  color+=vec3(1.,.446,.122)*(cone*.359+5.4*exp(-angle*69.)*step(length(l)-1.59,r));
 }
 if(setId==3.&&shafts>.5)color+=vec3(.043,.057,.072)*beam(rd)*(1.-exp(-.29*r));
 float ao=0.;
 for(int i=0;i<14;i++){
  float j=float(i)+.5,theta=j*2.39996+noise*.51;
  vec2 dir=vec2(cos(theta),sin(theta))*vec2(1./aspect,1.);
  float dz=z-depth(uv+dir*(.002+.0031*j));
  ao+=smoothstep(.03,.23,dz)*(1.-smoothstep(.24,2.,dz));

 }
 color*=1.-.95*ao/14.;
 // Filter out isolated hot pixels before spreading the highlight.
 vec3 glow=vec3(0);
 for(int j=2;j<=5;j++){
  float h=float(j);
  vec3 hot=lin(textureLod(viewTex,uv,h).rgb);
  glow+=max(vec3(0),hot-.235)+.12*hot;
 }
 float defocus=abs(1./max(.65,z)-(setId==3.?.216:dusk>.5?.038:.103));
 float coc=clamp(defocus*(setId==3.?1.36:.92),.0,1.);
 vec3 soft=lin(textureLod(viewTex,uv,1.+coc).rgb);
 color=mix(color,soft,.49*coc);
 color+=glow*(setId==2.?.041:.027);
 if(setId==0.){
  vec3 lightVec=vec3(0.,2.74,-9.92)-eye;
  color+=vec3(.39,.127,.027)*exp(-length(normalize(lightVec)-rd)*20.)*step(length(lightVec)-1.4,r);
  float zLit=length(normalize(vec3(0.,7.36,-12.)-eye)-rd);
  color+=vec3(.058,.086,.107)*exp(-zLit*6.3)*smoothstep(-6.,-.5,r-length(vec3(0.,7.36,-12.)-eye));
 }
 float lightness=dot(color,vec3(.27,.65,.08));
 color=mix(vec3(lightness),color,mix(.79,.843,dusk));
 color*=mix(1.04,.92,dusk)*(1.-.32*dot(uv-.5,uv-.5)*2.);
 color=max(vec3(0),color-(setId==3.?.003:.007));
 if(setId==2.)color*=vec3(1.27,1.14,.99);
 if(setId==0.)color*=vec3(1.09,1.13,1.14);
 if(setId==1.)color*=vec3(.97,1.08,1.21);
 vec3 t=clamp(color*(2.51*color+.03)/(color*(2.43*color+.59)+.14),0.,1.);
 t=pow(t,vec3(.48));
 t+=vec3(-.006,.016,.036)*(1.-t.r);
 t+=.014*(hash(gl_FragCoord.xy+floor(time*24.))-.5);
 // Soft toe and a little local halation at the brightest edges.
 t+=vec3(.021,.017,.012)*sq(1.-t.g);
 outColor=vec4(t,1.);
}`
const dustVS=`
out float power;
void main(){
 float i=float(gl_VertexID);
 if(dusk>.5){
  float group=floor(i/38.);
  vec2 xz=vec2(hash(vec2(group,2)),hash(vec2(group,3)))*vec2(27.,32.)-vec2(12.,20.);
  float l=textureLod(shore,xz/84.+.5,0.).r*3.81;
  float a=fract(time*1.43+hash(vec2(group,5))+.23*hash(vec2(i,4)));
  float amp=smoothstep(.035,.29,swell(xz).x)*(1.-smoothstep(.23,.87,l));
  vec2 drift=vec2(hash(vec2(i,8)),hash(vec2(i,9)))-.5;
  vec3 v=vec3(xz.x,0.,xz.y)+vec3(drift.x,.02,drift.y)*(.32+1.31*a);
  v.y=.12+amp*3.74*a*(1.-a)*(.24+hash(vec2(i,11)));
  power=.41*amp*(1.-a);
  gl_Position=amp>.01?project(v):vec4(2.,2.,0.,1.);
  gl_PointSize=clamp(res.x*.026/max(.12,gl_Position.w),1.,3.);
  return;
 }
 vec3 p=vec3(9.,7.,21.)*(vec3(hash(vec2(i,2)),hash(vec2(i,3)),hash(vec2(i,4)))-vec3(.5,0,.5));
 p+=vec3(.27*sin(time*.87+i),.31*sin(time*.23+i)+.07*time,.4*cos(time*.75+5.*i));
 power=vis(p)*(.29+.7*sq(sin(i*1.36+time)))+.06;
 if(setId==2.)power*=.274;
 if(setId==3.)power*=.19*beam(normalize(p-eye));
 gl_Position=project(p);gl_PointSize=clamp(res.x*.018/gl_Position.w,1.,5.);
}`
const dustFS=`
in float power;out vec4 outColor;
void main(){float a=smoothstep(.0,.51,.51-length(gl_PointCoord-.5));outColor=vec4(mix(vec3(.78,.54,.22),vec3(.43,.56,.64),dusk)*power*a,1.);}`

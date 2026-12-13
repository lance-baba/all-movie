#version 330
in vec3 P,N;
in vec4 data;
out vec4 color;
uniform sampler2D noiseTex,relief,rock,grain,cavity;
uniform int mode,sky,shot;
uniform float t,u,motion;
uniform vec3 eye;
float n(vec2 uv){return texture(noiseTex,uv).r;}
float sat(float x){return clamp(x,0.,1.);}
vec3 sun=normalize(vec3(-1.,.355,.54));
vec3 windLight(vec3 rd,float clock){
 float l=sat(dot(rd,sun)),h=sat(rd.y*1.7);
 vec3 c=mix(vec3(1.34,.75,.38),vec3(.103,.25,.43),sqrt(h));
 vec2 q=rd.xz/max(.023,rd.y+.13)*.048+clock*vec2(.017,.003);
 float w=smoothstep(.33,.745,textureLod(noiseTex,q,1.).r*.7+.3*textureLod(noiseTex,q*3.71,2.).r);
 c=mix(c,vec3(.5,.505,.5)*(1.-.52*h),w);
 return mix(vec3(.59,.62,.68),c,smoothstep(-.16,.13,rd.y))+pow(l,7.)*vec3(1.43,.74,.34)+vec3(1,.79,.57)*(1.7*pow(l,90.)+15.*smoothstep(.99973,.99996,l));
}
vec3 alpine(vec3 rd,float dist,float clock){
 bool storm=mode==1;
 vec3 haze=storm?vec3(.214,.29,.385):vec3(.51,.557,.627);
 vec3 c;
 if(sky==1){
  if(mode==2)return vec3(.008,.018,.026);
  c=windLight(rd,clock);
  if(storm)c=haze*(.46+.68*n(.06*rd.xz/max(.08,rd.y+.21)+clock*.029));
 }else{
  vec2 q=P.xz/34048.;
  vec4 a=texture(relief,q);
  float dirt=n(q*7.51);
  float small=n(q*29.);
  vec2 face=q*20.+P.y*vec2(.000047,-.00022);
  vec3 rockColor=texture(rock,face).rgb;
  float grit=texture(cavity,face).r;
  float mask=smoothstep(.32,.67,a.b+(dirt-.55)*.82+(small-.5)*.53+(grit-.8)*.81);
  mask*=.58+.42*grit;
  if(mode==2){
   float z=P.y*.004;
   float line=1.-smoothstep(.004,.03+fwidth(z),abs(fract(z)-.5));
   vec2 g=abs(fract(P.xz*.0005)-.5)/fwidth(P.xz*.0005);
   vec3 base=mix(vec3(.011,.03,.042),vec3(.18,.278,.31),a.g*.48+a.r*.7);
   base+=vec3(.17,.27,.32)*mask+.078*line+.041*(1.-smoothstep(.0,1.3,min(g.x,g.y)));
   float d=length(P.xz-vec2(12300.,8900.));
   float arc=1.-smoothstep(0.,72.,abs(d-11000.*u));
   return base*.54+vec3(.84,.4,.105)*arc;
  }
  float shade=smoothstep(.22,.73,n(q*2.+clock*vec2(.015,.003)));
  vec3 albedo=mix(rockColor*.16*(.47+dirt),vec3(.94,.965,1.)*(.72+.54*small),mask);
  float illum=storm?.08+.71*shade:.57+.43*shade;
  vec3 direct=storm?vec3(.62,.68,.76):vec3(2.73,1.49,.68);
  c=albedo*(a.g*a.g*vec3(.123,.229,.406)*(.43+.57*illum)+direct*a.r*illum*(.38+.6*small)*grit);
  float fog=1.-exp(-dist*(storm?.000071:.000026)*clamp(1.69-(P.y-4050.)*.00044,.18,1.7));
  c=mix(c,haze,fog);
  c=mix(c,haze,smoothstep(12300.,24100.,dist)*.93);
 }
 // A wind-driven stratum intersects the view at several altitudes.
 float base=storm?5220.:4150.;
 if(shot==13)base=6050.+u*530.;
 if(shot==2)base=5380.-810.*u;
 float w=0.;
 for(int j=0;j<3;j++){
  float d=(base+float(j)*248.-eye.y)/(rd.y+.000001);
  if(d>0. && d<dist){
   vec2 q=(eye+rd*d).xz*.000129+clock*vec2(shot==22?.114:.029,.005)+.011*float(j);
   float a=n(q)*.67+n(q*2.4)*.24+n(q*6.3)*.09;
   w+=smoothstep(storm?.445:.635,.88,a)*smoothstep(0.,450.,dist-d)*smoothstep(0.,560.,d)*(1.-smoothstep(12500.,27000.,d));
  }
 }
 float veil=n(rd.xy*vec2(.48,.32)+clock*vec2(.037,.003)+rd.z*.16);
 if(storm)w+=smoothstep(.43,.91,veil)*1.26;
 return mix(c,haze*(.74+.15*w),sat(w*(storm?.45:.23)));
}
vec3 nearField(vec3 rd,float d,float clock){
 bool dark=mode==6 || (mode==7&&shot==10);
 bool wet=mode!=4&&mode!=7;
 vec3 air=dark?vec3(.018,.04,.074):(wet?vec3(.25,.32,.4):vec3(.984,.783,.583));
 float flicker=sin(clock*3.)*.033+cos(clock*9.)*.024;
 vec3 lamp=vec3(.53+.98*sin(clock*.98),.82,-2.47+.83*sin(clock*.76));
 vec3 beam=normalize(vec3(.8*sin(clock*1.91),-.31,.84));
 vec3 c=air;
 if(sky==0){
  int id=int(data.z+.5);
  vec3 nrm=normalize(N);
  vec3 gn=normalize(cross(dFdx(P),dFdy(P)));
  if(dot(nrm,rd)>0.)nrm=-nrm;
  if(dot(gn,rd)>0.)gn=-gn;
  vec2 q=P.xz+vec2(.612,-.68)*P.y;
  float fine=texture(rock,q*2.71).r;
  vec3 albedo;
  float ao=1.;
  float spec=0.;
  if(id==1){
   vec2 v=q*.97;
   vec3 map=texture(rock,v).rgb;
   vec3 gr=texture(grain,v).rgb;
   nrm=normalize(mix(gn,nrm,.63)+1.23*vec3(gr.r-.5,gr.g-.5,gr.b-.56));
   float l=texture(cavity,v).r;
   albedo=map*map*vec3(1.15,1.08,1.02)*data.w*(.17+.93*l*l);
   if(wet)albedo*=.48;
   if(mode==4)albedo*=vec3(1.7,1.26,.66);
   ao=.23+.77*smoothstep(-.04,.128,P.y-.116*max(0.,length(P.xz)-1.1));
   if(mode==5)ao=.68;
   else if(mode==7)ao*=.15+.85*smoothstep(.65,1.16,length(P.xz));
   else if(mode!=6||shot>=28)ao*=.19+.81*smoothstep(.73,1.36,length(P.xz/vec2(.26,.465)));
   spec=wet?.18:.025;
  }else if(id==8){
   vec2 a=P.xz*vec2(.29,.112)-vec2(0.,clock*.25);
   float f=n(a*1.46),b=n(a*5.43+clock*.31),m=n(a*12.+b*.032);
   vec2 x=vec2(f-.5,b-.5);
   nrm=normalize(gn+vec3(x.x,.52,x.y)*1.24);
   float fres=pow(1.-sat(dot(-rd,nrm)),3.);
   float foam=smoothstep(1.76,2.13,data.w+f*.48+b*.48+m*.31+.09*abs(P.x));
   vec3 surface=mix(vec3(.021,.068,.071),air*(.48+b),.28+.71*fres);
   return mix(surface,vec3(.76,.84,.84)*(.48+.62*m),foam)+.27*pow(b,5.);
  }else if(id==9){
   float seam=abs(abs(data.y-.5)-.32);
   float ripple=(n(data.xy*3.+clock*.072)-.5);
   vec3 fabric=vec3(1.21,.32,.031)*(.83+.38*ripple)*(.72+.6*abs(nrm.y));
   float shade=1.-.59*smoothstep(.02,.34,abs(P.x-.23));
   float opening=1.-smoothstep(.0,.021,abs(length(vec2(P.x*.75,P.y))-.737));
   if(P.z>.2)fabric*=1.-.82*opening;
   fabric*=1.-.58*step(.94,abs(P.x));
   return fabric*(dark?.11+2.2*shade*exp(-3.*(P.y-.41)*(P.y-.41)):.73+.4*abs(nrm.y))*mix(.14,1.,smoothstep(.02,.63,P.y))*(seam<.007?.08:1.)*(dark?.39+flicker:.8)*(1.-.79*smoothstep(.43,.5,abs(data.y-.5)));
  }else{
   if(id==7)nrm=gn;
   vec2 st=(P.xz+P.y*vec2(.24,.83))*vec2(927.,810.);
   float stitch=.93+.07*sin(st.x)*sin(st.y);
   float dirt=.17+.57*n(q*3.)+.68*fine;
   float rim=smoothstep(.96,1.,abs(sin(data.x*6.283*2.)));
   albedo=(id==2||id==7)?vec3(.46,.019,.006):id==5?vec3(.58,.48,.29):vec3(.039,.037,.034);
   if(id==6)albedo=vec3(.018,.021,.022);
   albedo*=stitch*dirt*data.w;
   if(id==2){
    vec2 s=P.xz*vec2(28.,14.);
    float wear=texture(cavity,q*2.4).r;
    albedo*=mix(.53,1.,wear);
    if(P.y>.24 && abs(P.z)<.188){
     float a=abs(P.x);
     float line=abs(a-.106+.005*cos(P.z*27.));
     albedo*=.38+.62*smoothstep(.001,.005,line);
     if(line<.0016 && fract(P.z*165.)>.47)albedo+=.23;
     if(a<.046 && abs(P.z)<.031){
      albedo=vec3(.026);
      if(abs(P.z+.023-abs(P.x)*.82)<.004 || abs(P.z+.005-abs(P.x)*.82)<.002)albedo=vec3(.65,.52,.34);
     }
     albedo*=.51+.49*smoothstep(.017,.036,abs(abs(P.z)-.121));
    }
    if(P.y<.183)albedo*=.36;
   }
   if(id==7)albedo*=.57+.43*smoothstep(.005,.15,min(data.y,1.-data.y));
   if(id==4||id==7)albedo*=.83+.17*sin(P.x*1660.);
   nrm=normalize(nrm+vec3((fine-.5)*.52,(n(q*4.)-.5)*.38,0));
   ao=(.21+.79*smoothstep(.01,.27,P.y))*(.61+.39*max(nrm.y,.0));
   spec=id==6?.37:wet?.165:.054;
  }
  vec3 sunDir=normalize(vec3(-.9,.66,-.56));
  vec3 amb=dark?vec3(.096,.135,.21):wet?vec3(.42,.55,.75):vec3(.31,.41,.59);
  vec3 key=dark?vec3(.056,.1,.16):wet?vec3(.52,.58,.61):vec3(2.36,1.28,.59);
  c=albedo*(amb*(.56+.44*nrm.y)+key*max(dot(nrm,sunDir),0.))*ao;
  if(mode==4 || mode==3 || mode==7){
   float shadow=mode==7?length((P.xz-vec2(.49,.28))/vec2(1.25,.97)):length((P.xz-vec2(.113,.061))/vec2(.302,.41));
   if(id==1)c*=mix(mode==3?.48:.13,1.,smoothstep(.74,1.13,shadow));
  }
  c+=spec*key*pow(sat(dot(normalize(sunDir-rd),nrm)),34.)*ao;
  if(dark&&mode==7)c+=vec3(.62,.18,.02)*exp(-dot(P.xz,P.xz)*.78)*ao;
  if(mode==6){
   vec3 L=lamp-P;
   float strength=smoothstep(.81,.987,dot(beam,normalize(-L)));
   c+=(albedo+.033)*vec3(.71,.87,1.)*(.18+max(dot(nrm,normalize(L)),0.))*(.2+strength*5.)/(.4+.31*dot(L,L));
   c+=albedo*(.18+.11*cos(clock*4.))*sat(nrm.y);
  }
  c=mix(c,air,1.-exp(-d*(dark?.119:.05)));
 }
 if(mode==6){
  for(int j=0;j<3;j++){
   vec3 L=lamp+vec3(-1.27*float(j),.07*float(j),-.88*float(j))-eye;
   float along=dot(L,rd);
   float sep=length(L-rd*along);
   if(along>0.&&along<d+.12)c+=vec3(.63,.85,1.)*(exp(-sep*5.)*.41+4.*exp(-sep*43.));
  }
  for(int i=0;i<7;i++){
   vec3 a=(eye+rd*min(d,6.)*(float(i)+.4)/7.)-lamp;
   c+=vec3(.008,.011,.014)*smoothstep(.84,.992,dot(normalize(a),beam))*min(d,6.)/4.;
  }
 }
 return c;
}
void main(){
 vec3 ray=P-eye;float d=length(ray);
 vec3 dir=ray/d;
 color=vec4(mode<3?alpine(dir,d,t*motion):nearField(dir,d,t*motion),1.);
}

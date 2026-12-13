#version 330
in vec3 P,N,C;
in float mat;
out vec4 color;
uniform float clock,mirror,storm,beacon,density,day;
uniform vec3 eye,ship;
uniform mat3 rot;
uniform int group,hasDock;
uniform sampler2D noiseTex,clouds,rock,reflectTex;
uniform vec2 resolution;
float n(vec2 q){return texture(noiseTex,q).r;}
float sat(float x){return clamp(x,0.,1.);}
vec3 lamp=vec3(0.,7.52,0.);
vec3 ember=vec3(1.,.041,.008);
vec3 amber=vec3(1.,.484,.16);
vec3 glare(vec3 loc,vec3 light,vec3 ray,float dist,float radius){
 vec3 a=loc-eye*vec3(1.,mirror,1.);
 float h=dot(a,ray);
 float k=length(a-ray*h)/radius;
 return light*step(.01,h)*step(h,dist+radius)*(.29*exp(-k*.79)+1.83*exp(-k*4.5))*exp(-density*h*.53);
}
void main(){
 vec3 obs=eye*vec3(1.,mirror,1.);
 vec3 rd=group==3?normalize((P-eye)*vec3(1.,mirror,1.)):normalize(P-obs);
 float d=group==3?360.:length(P-obs);
 vec2 uv=gl_FragCoord.xy/resolution;
 vec2 plane=vec2(rd.x*.39+.43,1.-rd.y*1.61);
 vec3 air=mix(vec3(.018,.049,.066),vec3(.685,.448,.294),day);
 float fog=n(rd.xy*.7+rd.z*.21+clock*vec2(.022,-.002));
 air*=.67+.72*fog;
 vec3 c=vec3(.0);
 if(group==3){
  vec3 bg=texture(clouds,clamp(plane,vec2(.01),vec2(.99))).rgb;
  c=mix(air,bg*bg*mix(.56,1.5,day),smoothstep(-.06,.49,rd.y));
  c+=day*amber*pow(sat(dot(rd,normalize(vec3(-.19,.071,-1.)))),156.)*1.1;
 }else if(group==2){
  vec2 q=P.xz;
  float a=n(q*vec2(.15,.32)-clock*vec2(.152,.031));
  float b=n(q*vec2(.31,.84)+clock*vec2(-.51,.17)+a*.16);
  float fine=n(q*vec2(.96,2.8)+clock*.69+b*.27);
  vec3 normal=normalize(N+vec3(b-.5,0.,fine+a-1.)*.52);
  float g=sat(dot(-rd,normal));
  vec2 warp=(normal.xz*.174+vec2(a-.5,a+b+fine-1.5)*vec2(.026,.109))*min(1.,19./d);
  vec2 coord=uv+warp;
  vec2 off=vec2(.001,.003)*fine;
  vec3 reflected=texture(reflectTex,coord).rgb*.5+.25*(texture(reflectTex,coord+off).rgb+texture(reflectTex,coord-off).rgb);
  float fres=.124+.73*pow(1.-g,3.);
  float dx=length(normalize(rd.xz)-normalize(-obs.xz));
  c=ember*beacon*.68*exp(-dx*17.)*smoothstep(.47,.84,b+.23*fine)+reflected*fres+air*(.068+.25*b)*(.52+P.y);
  c+=mix(vec3(.098,.164,.18),vec3(2.,1.22,.56),day)*pow(sat(dot(reflect(rd,normal),normalize(vec3(-.19,.127,-1.)))),185.)*2.;
  vec3 local=(P-ship)*rot;
  float aft=10.43-local.x;
  float edge=abs(local.z)-.72-.212*aft;
  float wake=exp(-abs(edge+.96*(b-.5))*.98-.075*abs(aft))*smoothstep(-.1,2.,aft);
  wake+=.33*exp(-abs(local.z)*.16-abs(aft-23.)*.09)*smoothstep(17.,22.,aft);
  c*=1.-.85*exp(-abs(local.z)*.25-abs(local.x)*.093);
  c+=vec3(.23,.331,.374)*wake*smoothstep(.27,.88,fine*.59+b*.44)*(.51+a);
  c=mix(c,air,1.-exp(-max(d-6.,0.)*density*.65));
 }else{
  if(mirror<0.&&P.y<-.14)discard;
  vec3 normal=normalize(N);
  if(dot(normal,rd)>0.)normal=-normal;
  vec2 q=P.xz+P.y*vec2(.14,.57);
  vec3 micro=texture(rock,q*.27).rgb;
  normal=normalize(normal+(micro-.35)*.37);
  vec3 base=group==1?mix(C,vec3(.21,.278,.283),.53):C;
  vec3 albedo=base*(.28+micro*1.42);
  float s=max(dot(normal,normalize(vec3(-.5,.68,-.31))),0.);
  c=albedo*(vec3(.027,.071,.09)*(.31+normal.y*.36)+s*vec3(.19,.259,.31));
  if(group==1){
   c*=.39+.61*smoothstep(.05,2.,P.y);
   vec3 beam=ship+rot*vec3(4.,5.11,0.);
   c+=albedo*amber*.91*exp(-.27*length(P-beam));
   if(mat>1.5){
    vec3 L=(P-ship)*rot;
    float u=abs(L.z)>2.1?L.x+1.56:L.z+.64;
    float streak=n(vec2(2.*u+.16*L.y,L.y*.51));
    float shade=.20+.74*smoothstep(.24,.76,streak);
    float bar=step(.065,fract((u+.66)*1.45))*step(.055,fract(L.y+.46));
    c=amber*(.033+bar*shade*smoothstep(4.57,5.5,L.y)*1.51);
   }
  }else if(mat>3.5)c=ember*beacon*7.;
  else if(mat>2.5)c=C*5.;
  else if(hasDock==1&&P.z> -12.){
   for(int j=0;j<4;j++){
    vec3 a=vec3(-5.75-9.*float(j),5.98,-1.6)-P;
    float spec=pow(sat(dot(normalize(normalize(a)-rd),normal)),79.);
    c+=(albedo*max(0.,dot(normal,normalize(a)))+.26*spec)*amber*5.5/(1.+dot(a,a));
   }
   c+=beacon*ember*(.03+albedo)*2.9/(.8+dot(P-lamp,P-lamp));
  }
  if(day>0.)c+=day*albedo*vec3(1.2,.549,.24)*(.07+s);
  c=mix(c,air,1.-exp(-d*density*(.52+.43*fog)*(mat>1.5?.53:1.)));
 }
 if(group!=2){
  if(hasDock==1){
   c+=glare(lamp,ember*beacon*1.74,rd,d,1.9);
   for(int j=0;j<4;j++)c+=glare(vec3(-5.75-9.*float(j),5.98,-1.6),amber,rd,d,.74);
  }
  if(ship.x<300.){
   c+=glare(ship+rot*vec3(.3915,11.72,0.),vec3(1.,.89,.61),rd,d,.93);
   c+=glare(ship+rot*vec3(1.5,5.1,0.),amber*.6,rd,d,3.5);
   vec3 a=ship+rot*vec3(4.94,5.22,0.);
   vec3 dir=rot*normalize(vec3(1.,-.173,0.));
   vec3 o=a-obs;
   float b=dot(rd,dir),t=clamp((b*dot(rd,o)-dot(dir,o))/max(.006,1.-b*b),0.,54.);
   vec3 off=rd*clamp(dot(o+dir*t,rd),0.,d)-o-t*dir;
   if(t>.0)c+=vec3(.35,.47,.48)*exp(-dot(off,off)/(.1+.024*t*t)-t*.102)*(fog+.46)*(1.-smoothstep(28.,53.,t));
   c+=glare(a,vec3(.55,.92,.97),rd,d,.93);
  }
 }
 color=vec4(c,1.);
}

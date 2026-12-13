#version 330
uniform vec3 eye,head[3],hip[3];
uniform sampler2D stone,crack,cloud;
uniform int solo,night;
uniform float clock;
in vec3 P,N;in float id;
out vec4 color;
float hash(vec2 p){return fract(52.982*fract(dot(p,vec2(.06711,.005837))));}
float rain(vec2 p,float k){
 p.x-=.222*p.y;p*=vec2(81.,5.)/k;p.y-=clock*17.;
 vec2 a=floor(p);float h=hash(a);
 vec2 b=fract(p)-.5-.74*(vec2(h,hash(a+42.))-.5);b.y*=.07;
 return (1.-smoothstep(.001,.031*k,length(b)))*h;
}
void main(){
 vec3 v=P-eye;float d=length(v);vec3 rd=v/d;
 bool dark=night>0,warm=solo>0;
 vec2 pixel=gl_FragCoord.xy/vec2(960,480);
 float mist=texture(cloud,vec2(.31,.17)*pixel+vec2(.023,-.003)*clock).r;
 vec3 air=dark?vec3(.085,.162,.243):warm?vec3(.976,.821,.649):vec3(.648,.706,.73);
 air*=.69+.55*mist;
 vec3 n=normalize(N);
 if(dot(n,rd)>0.)n=-n;
 vec3 gn=normalize(cross(dFdx(P),dFdy(P)));
 if(dot(gn,rd)>0.)gn=-gn;
 vec2 q=P.xz+P.y*vec2(.37,-.53);
 vec3 c;
 vec3 sun=normalize(vec3(-.64,.31,-.71));
 float l=max(0.,dot(sun,rd));
 if(id<1.5){
  vec3 texel=texture(stone,q*.64).rgb;
  float a=texture(crack,q*.62).r;
  n=normalize(.78*n+.22*gn+(.27*texel-.09));
  c=texel*(.37+.9*a*a)*(.61+id*.41);
  if(id<.03)c*=.56;
  float s=max(0.,dot(n,sun));
  float spec=pow(max(0.,dot(normalize(sun-rd),n)),27.);
  c*=dark?vec3(.09,.165,.28)*(.38+s):warm?vec3(.24,.27,.31)+vec3(.88,.65,.38)*s:vec3(.55,.66,.72)*(.49+.63*s);
  c+=air*spec*(warm?.21:.18)*a;
  for(int k=0;k<3;k++){
   vec2 a=P.xz-hip[k].xz;
   if(warm)a-=vec2(.54,.38);
   c*=1.-.75*exp(-dot(a,a)*(warm?1.5:4.));
  }
 }else if(id<2.5)c=air;
 else{
  c=id<3.5?vec3(.81,.249,.062):id<4.5?vec3(.058,.072,.091):id<5.5?vec3(.156,.028,.014):id<6.5?vec3(.49,.56,.63):vec3(3.);
  float rim=pow(max(.0,1.-abs(dot(n,rd))),2.);
  c*=dark?.17+.28*rim:warm?.54+1.03*rim:.34+.43*max(dot(n,sun),0.);
  if(dark&&id>6.5)c=vec3(1.6);
 }
 float fog=1.-exp(-max(0.,d-10.)*(warm?.034:dark?.056:.031)*(.45+mist));
 c=mix(c,air,fog);
 if(warm)c+=vec3(.75,.4,.18)*pow(l,8.)*.54;
 if(dark){
  for(int k=0;k<3;k++){
   vec3 a=head[k]-eye;
   float t=dot(a,rd);float sep=length(a-t*rd);
   vec3 beam=normalize(vec3(1.,-.34+.115*sin(clock*2.5+float(k)),.65*sin(clock*2.+float(k)*3.)));
   vec3 dif=P-head[k];
   float proj=dot(dif,beam);
   vec3 tint=vec3(.71,.89,1.);
   if(proj>0.&&id<2.)c+=tint*.33*exp(-dot(dif-beam*proj,dif-beam*proj)/(.02+proj*proj*.043))*exp(-proj*.17);
   if(t<d+.29)c+=tint*(1.61*exp(-sep*19.)+.28*exp(-sep*3.8));
   float b=dot(rd,beam);
   float along=clamp((b*t-dot(beam,a))/max(.005,1.-b*b),0.,6.);
   float h=clamp(t+along*b,0.,d);vec3 off=h*rd-a-along*beam;
   if(along>.001)c+=tint*.16*exp(-dot(off,off)/(.013+.026*along*along))*(1.-smoothstep(.3,6.,along));
  }
  c+=vec3(.42,.61,.75)*(.26*rain(pixel,.83)+.19*rain(pixel+.833,1.43));
 }
 if (id<1.5) for(int j=0;j<3;j++){vec2 v=P.xz-hip[j].xz;c*=1.-.84*exp(-dot(v*v,vec2(2.8,14.)));}
 c*=1.06-.61*dot(pixel-.5,pixel-.5);
 c+=(hash(gl_FragCoord.xy+floor(clock*15.))-.5)*.023;
 color=vec4(c,1.);
}

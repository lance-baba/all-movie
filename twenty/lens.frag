in vec2 uv;
out vec4 color;
uniform sampler2D plate,vapor,words;
uniform int id;
uniform vec3 startCam,endCam;
uniform vec4 effects;
uniform float t,u,fade;
float noise(vec2 p){return texture(vapor,p).r;}
float sparkle(vec2 v){return fract(52.982*fract(dot(v,vec2(.06711,.005837))));}
float spot(vec2 p,vec2 o,float k){vec2 a=(p-o)*vec2(2.,1.);return exp(-dot(a,a)*k);}
float precip(vec2 p,float scale,bool snow){
 float speed=snow?.23:2.3;
 float clock=t*speed*scale;
 p.x-=p.y*(snow?1.48:.22);
 p*=vec2(31.,snow?19.:4.)/scale;
 p.y-=clock*(snow?16.:3.);
 vec2 cell=floor(p);
 float h=fract(sin(dot(cell,vec2(13.451,71.135)))*438.366);
 vec2 q=fract(p)-.17-.66*fract(vec2(h*16.4,h*4.57));
 if(snow)q.x+=.115*sin(t*3.+h*40.);
 q*=vec2(1.,snow?.56:.09);
 return (1.-smoothstep(.001,(.013+.026*h)*sqrt(scale),length(q)))*h;
}
void main(){
 vec2 p=uv;
 float m=u*.68+smoothstep(0.,1.,u)*.32;
 vec3 cam=mix(startCam,endCam,m);
 vec2 f=vec2(1.,.9375)/cam.x;
 vec2 q=(1.-f)*cam.yz+f*p;
 if(id<10)q=p;
 if(id==41||id==32||id==31||id==42||id==30){
   float handheld=id==41?.007:.00087;
   q+=handheld*vec2(sin(t*6.7)+cos(2.3*t),sin(4.7*t)+.3*cos(t*17.7));
 }
 vec3 c=texture(plate,q).rgb;
 float v=effects.x,r=effects.y;
 if(v>0.){
  vec2 sky=q*vec2(.78,.39);
  vec2 wind=vec2(-.024,.004)*t;
  float cloud=.65*noise(sky+wind)+.35*noise(sky*1.7+wind*1.64);
  float mist=smoothstep(.26,.84,cloud)*v;
  if(id==10&&t>60.)mist+=smoothstep(.06,1.,u)*(.41+cloud*.6);
  vec3 scattered=(id==42||id==50||id==72)?vec3(.34,.41,.48):vec3(.64,.69,.74);
  c=mix(c,scattered,clamp(mist*(.98-.53*p.y),0.,1.));
 }
 if(id==42){
  for(int i=0;i<3;i++){
   vec2 o=i==0?vec2(.374,.412):i==1?vec2(.455,.464):vec2(.558,.512);
   c+=vec3(.72,.84,.96)*spot(q,o,510.)*(.14+.12*sin(t*3.+float(i)*3.));
  }
 }
 if(id==50)c+=spot(q,vec2(.875,.586),173.)*vec3(.35,.18,.05)*(.15+.11*cos(t*4.4)+.08*sin(t*9.));
 if(id==20||id==22||id==21||id==72){
  float dust=precip(p*.38+vec2(t*.043,-t*.056),.37,true);
  c+=dust*vec3(.86,.68,.4)*.63;
  c+=vec3(1.,.72,.35)*.036*sin(2.8*u)*spot(p,vec2(.51,.12),3.);
 }
 if(abs(r)>.001){
  float drops=precip(p,.58,r<0.)+.77*precip(p+vec2(.44,.69),1.,r<0.)+.46*precip(p,1.83,r<0.);
  c+=vec3(.81,.89,.97)*abs(r)*drops*(r<0.?.71:.46);
 }
 if(id==62){
  for(int i=0;i<7;i++){
   float j=float(i);
   vec2 d=q-vec2(.073+j*.146,.09+fract(.36*j)+u*(.42+.36*sin(j))-.36);
   d.x+=.002*sin(63.*d.y+t*.7+j);
   c+=vec3(.24,.24,.27)*exp(-dot(d*d,vec2(123000.,420.)));
  }
 }
 if(id==41) c+=vec3(.56,.58,.61)*.64*precip(p*1.7+vec2(0.,.87*t),.62,true);
 if(id==52||id==71||id==21)c*=1.+.095*sin(4.*u-.7);
 if(id==10&&t<14.)c*=.63+.37*smoothstep(.08,.56,p.x);
 if(id==0)c=vec3(.019,.028,.036);
 c*=1.05-.44*dot(p-.5,p-.5);
 c*=1.-.34*smoothstep(.70,1.02,p.y);
 c+=.009*(sparkle(floor(p*vec2(1024.,480.))+floor(t*12.))-.5);
 vec4 s=texture(words,p);
 color=vec4(mix(c*fade,s.rgb,s.a),1.);
}

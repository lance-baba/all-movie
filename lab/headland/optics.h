thread_local int primary;
V radiance(V o,V d,int depth,float &length){
 Hit h;bool hit=h.find(o,d,525);
 length=hit?h.t:1500.f;
 float water=o.y>-.1f?oceanHit(o,d,length):1e4;
 if(water<length){
  length=water;if(!depth)primary=WATER;
  V c=seaColor(o+d*water,d,water,depth);
  return weatherAir(c,o,d,water);
 }
 if(!hit){if(!depth)primary=-1;return skyLayer(d);}
 int k=h.mat.k;
 if(depth==0)primary=k;
 V n=h.normal,p=o+d*length,q=p+n*.0013;
 auto air=[&](V c){return weatherAir(c,o,d,length);};
 if(k==GLASS){
  V j=n;
  if(!(flags&2))j=(j+V(.012f*noise(p*14),.021f*(noise(p*11)-.5f),0)).unit();
  float f=.119f+.754f*powf(1-sat(-d.dot(j)),4);
  V r=d-j*(2*j.dot(d));float l;
  V ref=flags&1?V():depth>0?skyLayer(r):radiance(q,r,1,l);
  V behind=depth>2?V(.014,.024,.031):radiance(p-n*.0014f,d,depth+1,l);
  return air(mix(behind*V(.815,.904,.927),ref,f));
 }
 if(k==LENS){
  float a=blink[p.z< -42],dy=(p.z< -42?(p-head2).dot(up2):p.y-20.63);
  float band=.57f+.43f*sq(cosf(dy*56.097));
  return air(V(.017,.027,.029)*band+lightTint*(band*a*(4.2+25*expf(-8.1*abs(dy)))));
 }
 auto l=salt(p,n,h.mat,length);
 V v=l.normal;
 float cover=1;
 if(!(flags&4)){
  cover=blocked(q,(n+ball()).unit(),R(.17,2.57))?.29f:1;
  if(!depth&&length<15)cover=cover*.46f+.27f*((blocked(q,(n+ball()).unit(),.254f)?.21f:1.f)+(blocked(q,(n+ball()).unit(),.716f)?.27f:1.f));
 }
 V ambientLight=ambient(p,v,n);
 if(abs(p.x)>17||p.z>35||p.y>23)ambientLight=ambientLight*(.693f+.42f*solarShare);
 V s=(sun+ball()*.0054f).unit();
 bool leaf=k==LEAF;
 float incidence=leaf?.195f+.63f*fabs(v.dot(s)):sat(v.dot(s));
 V light;
 if(incidence>0&&!blocked(p+s*.0018,s,254)){
  float gloss=.029*powf(sat(v.dot((s-d).unit())),15)+l.wet*1.947*powf(sat(v.dot((s-d).unit())),172);
  light=directSun*(solarShare*(.043f+.957f*front::lightAt(p))*incidence)*(l.albedo+V(gloss));
 }
 V c=l.albedo*ambientLight*cover*(.95f+.32f*solarShare)+light;
 c=c+V(.764,.94,1.16)*l.albedo*(flash*cover*(.37+.68*sat(v.dot(V(.497,.351,-.78).unit()))));
 if(k==LIME||k==CAST||k==STEEL||k==STRIPE){
  V a=(p.z< -42?head2:head)-p;
  c=c+lightTint*blink[p.z< -42]*(2.1f*sat(a.unit().dot(v))/(.37f+a.dot(a)))*(l.albedo+V(.124));
 }
 if(depth==0&&!(flags&1)&&l.wet>.12){
  V m=(v+ball()*(.02f+.094f*(1-l.wet))).unit();
  V r=d-m*(2*d.dot(m));float dist;
  float fr=.039f+.869f*powf(1-sat(-m.dot(d)),4);
  if(r.dot(n)>.001f){
   V reflected=radiance(q,r,1,dist);
   c=mix(c,clampV(reflected,0,3.67),fr*l.wet);
  }
 }
 return air(c);
}
V beams(V o,V d,float limit){
 V result;
 for(int i=0;i<2;i++)if(blink[i]>0){
  V a=i?head2:head;
  float along=(a-o).dot(d);
  if(along<0||along>limit+3.5f)continue;
  float dist=(a-o-d*along).len();
  float strength=expf(-.0068f*along);
  float glow=.626*expf(-dist*dist*.388)+.393*expf(-dist*.522)+.045f*expf(-dist*.126);
  V axis=i?V(-.825,-.271,.496).unit():V(.987,-.058,.21).unit();
  float dot=axis.dot(d),div=max(.001f,1-dot*dot);
  float t=clamp((d.dot(a-o)-dot*axis.dot(a-o))/div,0.f,min(limit,200.f));
  V point=o+d*t-a;
  float proj=point.dot(axis),z=(point-axis*proj).len();
  float radius=.497+.031*max(0.f,proj);
  float scatter=(.313f-.292f*clearing)*expf(-sq(z/radius)*.59f)*remap(.7,3.7,proj)*remap(95,5,proj);
  if(scatter>.0002f)scatter*=.512f+.777f*fbm((o+d*t+X*(tmFilm*2.4))*V(.25,.881,.312),4);
  result=result+lightTint*((glow+scatter)*blink[i]*strength);
 }
 return result;
}
#include "diffuse.inc"

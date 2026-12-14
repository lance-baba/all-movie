// Vehicle space: rear axle, +z forward, wheel order -x front/rear then +x.
V invert(const Frame &m,V p){V q=p-m.o;return {q.dot(m.x),q.dot(m.y),q.dot(m.z)};}
Frame orient(float a,float b,float r,V origin,V dest){
 V x=disk(-a),z=Y.cross(-x),y=Y*cosf(b)-z*sinf(b);
 Frame f={{},x*cosf(r)+y*sinf(r),y*cosf(r)-x*sinf(r),z*cosf(b)+Y*sinf(b)};
 f.o=dest-f.vec(origin);return f;
}
constexpr float base=2.542f,rad=.318f;
V hub(int i){return {i<2?-.75f:.75f,rad,i%2?-3.417f:-.875f};}
float distanceAt(float t){
 // integral of a smooth launch and a separate, decelerating arrival
 if(setID==2){
  float x=max(0.f,t-5.15f),u=min(1.f,x/5.2f);
  return 1.48f*(5.2f*u*u*u*(1-.5f*u)+max(0.f,x-5.2f));
 }
 float x=t-15,u=sat((x-6.5f)/5.4f);
 return -1.046f+.261f*(min(6.5f,x)+5.4f*(u-u*u*u*(1-.5f*u)));
}
float curvature(float s){
 return setID==2?.061f*(remap(.45,2.7,s)-remap(3.2,5.4,s))-.048f*remap(5,7.2,s):
    -.062f*(1-remap(-.65,.75,s));
}
struct Drive{
 Frame part[6];float heading=0,speed,travel,pitch,turn[4],roll[4]={},power;
 Drive(float t){
  bool wet=setID==2;
  power=wet?remap(.71,.86,t):0;
  travel=distanceAt(t);
  speed=(distanceAt(t+.02)-distanceAt(t-.02))*25;
  float step=travel/96;
  V rear(0,0,-3.417);
  for(int k=0;k<96;k++){
   float c=curvature((k+.5f)*step),mid=heading+.5f*c*step;
   rear=rear+V(sinf(mid),0,cosf(mid))*step;
   heading+=step*c;
   for(int i=0;i<4;i++)roll[i]+=step*hypotf(1-c*hub(i).x,(i%2?0:base*c))/rad;
  }
  Frame frame=orient(heading,0,0,{0,0,-3.417},rear);
  float acc=(distanceAt(t+.18f)+distanceAt(t-.18f)-2*travel)/(.18f*.18f);
  float tau=t-(wet?5.2f:26.55f),spring=tau<0?0:sinf(tau*12)*expf(-tau*2.9f);
  float start=wet&&t>1.1f?.004f*sinf((t-1.1)*27)*expf(-(t-1.1)*3.7):0;
  pitch=acc*.013f+spring*(wet?.005f:-.008f)+start;
  V pivot(0,.36,-2.14);
  part[1]=orient(heading,pitch,.018f*speed*speed*curvature(travel),pivot,frame.pt(pivot)+Y*(start-.005f*spring));
  for(int i=0;i<4;i++){
   float c=curvature(travel);
   turn[i]=i%2?0:atan2f(c*base,1-c*hub(i).x);
   part[i+2]=orient(heading+turn[i],-roll[i],0,hub(i),frame.pt(hub(i)));
  }
 }
};
struct Shot{
 Drive car;V e,f,a,b;float scale,focus,iris,ev,t;
 Shot(int id,float stamp,float u):car(stamp),t(stamp){
  float m=u*.4f+.6f*smooth(u);Pose p,q;
  switch(id){
   case 0: p=rig[0];q={{1.14,.948,2.51},{.432,.683,.062},29,.023,.767};break;
   case 1: p={{3.94,1.16,3.64},{0,.72,-1.38},44,.022,.90};q={{3.53,.71,2.88},{.22,.65,-.94},42,.019,.91};break;
   case 2: p={{2.68,.34,-.38},{.76,.34,-.89},43,.012,.99};q={{2.34,.158,-1.23},{.79,.292,-.97},41,.011,1.05};break;
   case 3: p={{2.14,.58,2.79},{.38,.586,-.04},39,.022,.86};q={{.13,.761,2.359},{.245,.62,.119},32,.02,.81};break;
   case 4: p={{.13,.761,2.359},{.245,.62,.119},32,.02,.861};q={{-1.96,1.08,2.33},{-.481,.689,.041},35,.022,.861};break;
   case 5: p={{-2.79,.473,1.083},{-.63,.315,-.887},44,.018,.865};q={{-3.15,.246,-.727},{-.7,.308,-1.19},44,.018,.86};break;
   default:p={{-2.82,.834,3.88},{-.153,.82,-1.11},43,.024,.861};q=rig[0];
  }
  Frame model=car.part[1];
  V centre=mix(p.centre,q.centre,m),look=mix(p.focus,q.focus,m);
  // Translation dolly with partial yaw follow. Suspension only moves the subject.
  centre.y-=model.o.y*.85;look.y-=model.o.y*.85;
  float follow=id==1?.43:id==6?.16:id==5?.32:0;
  e=model.pt(centre);V v=model.pt(look);
  e.y=centre.y+model.o.y*.85;v.y=look.y+model.o.y*.85;
  e.z-=follow*(car.travel-(id==6?1.35:id==5?.63:.1));
  v.z-=.36*follow*(car.travel-(id==6?1.35:id==5?.63:.1));
  f=(v-e).unit();a=f.cross(Y).unit();b=a.cross(f);
  scale=tanf(mix(p.angle,q.angle,m)*PI/360);iris=mix(p.iris,q.iris,m);ev=mix(p.ev,q.ev,m);
  focus=(v-e).len();
 }
 V project(V p,int h)const{
  V d=p-e;float z=d.dot(f),k=h/(scale*max(.001f,z));return {h+k*d.dot(a),.5f*h-k*d.dot(b),z};
 }
};

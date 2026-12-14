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

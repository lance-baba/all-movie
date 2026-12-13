// Re-run the actual cameras against the station mesh, without rendering.
#define main still_main
#include "../../summit/main.cpp"
#undef main
#include "actions.inc"
#include "camera.cpp"

float projectedOffset(Rig c,V fixed,V moved){
 auto project=[&](V p){
  V q=p-c.origin;
  return V(q.dot(c.r),q.dot(c.b),0)*(640.f/(q.dot(c.f)*c.h));
 };
 return (project(fixed)-project(moved)).len();
}
int main(int argc,char** argv){
 if(argc!=8)return 3;
 scene=6;seed=31415;stepSize=.375f;
 initNoise();sun=V(.711,.51,-.83).unit();directSun={4.21,3.23,2.17};
 way();building();valley();commit();
 // Actual static geometry segments. No ray connecting separate cuts.
 for(shotID=0;shotID<7;shotID++){
  int count=atoi(argv[shotID+1]);
  V prev;
  float length=0,step=0,closest=1000,clearance=1000,amp=0;
  int crossings=0;
  for(int j=0;j<count;j++){
   float t=(j+.5f)/24;
   Rig c=photograph(shotID,(j+.5f)/count);V p=c.origin;
   if(j){
    float s=(p-prev).len();
    if(testShadow(prev,(p-prev).unit(),s))crossings++;
    length+=s;step=max(step,s);
   }
   prev=p;
   for(int k=0;k<128;k++){
    float z=1-(2*k+1)/128.f,rr=sqrt(1-z*z),a=2.399963f*k;
    RTCRayHit h{};
    h.ray=timedRay(p,{rr*cosf(a),z,rr*sinf(a)},30.f,1);
    rtcIntersect1(world,&h);
    closest=min(closest,h.ray.tfar);
   }
   if(shotID==0||shotID==4){
    for(int i=-2;i<=2;i++){
     float dx=max(0.f,abs(p.x+1.392f)-.107f);
     float dz=max(0.f,abs(p.z-3.36f*i-1.68f)-.1065f);
     clearance=min(clearance,sqrt(dx*dx+dz*dz));
    }
   }
   if(shotID==3){
    V hub(-4.94,1.095,-.316);
    amp=max(amp,projectedOffset(c,hub,hub+V(.00044,0,.00182)*vibration(t)));
   }
   if(shotID==6){
    V hub(-1.971,2.773,1.858);
    auto tip=[&](float u){return hub+(X*sinf(u*TAU/60)+Y*cosf(u*TAU/60))*.292;};
    amp=max(amp,projectedOffset(c,tip(36),tip(37)));
   }
  }
  printf("%d %d %d %.6f %.6f %.6f %.6f %.6f\n",shotID,count,crossings,length,step,closest,clearance,amp);
 }
}

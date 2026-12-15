// Check swept motion against the real locked triangle mesh. Geometry only.
// Compile inside a reconstructed study cache. Do not call the offline renderer.
#define main still_program
#include "../../lab/weightless/main.cpp"
#undef main
#include "route.h"
#include <limits>
#include <cassert>

void obstruction(V from,V to,int& n){
 V d=to-from;if(d.len()>.001f && blocked(from,d.unit(),d.len()-.0001f))++n;
}
int main(int argc,char **argv){
 if(argc!=2) return 2;
 zone=atoi(argv[1]);if(zone<1||zone>5)return 2;
 layout();camera(0);
 Flight anchor{pose,eye,target,fov};
 auto &m=sets[0];
 m.tri.erase(m.tri.begin(),m.tri.begin()+personEnd);
 m.mat.erase(m.mat.begin(),m.mat.begin()+personEnd);
 commit();
 Mesh env;swap(env,m);
 int failed=0;
 for(int i=0;i<7;i++)if(region[i]==zone){
  int n=24*(startSec[i+1]-startSec[i]);
  float margin=1,clearance=1e6f,closeCam=1e6f;
  int hidden=0,hits=0;
  vector<Face> prev;
  V oldCamera;
  for(int j=0;j<=n;j++){
   Flight q=flight(i,j/24.f,anchor);
   m.tri.clear();m.mat.clear();walker(q.actor);
   assert(m.tri.size()==size_t(personEnd));
   V f=(q.look-q.from).unit(),right=f.cross(Y).unit(),up=right.cross(f);
   float a=tanf(q.angle*PI/360.f);
   if(j)obstruction(oldCamera,q.from,hits);
   oldCamera=q.from;
   // Full projection bounds of the clothed person, including ribbon and shoes.
   for(auto &tr:m.tri)for(V p:{tr.a,tr.b,tr.c}){
    V d=p-q.from;
    float k=d.dot(f)*a;
    if(k<=0)return 3;
    float u=d.dot(right)/k,v=d.dot(up)/k;
    margin=min(margin,min(.5f-abs(u)/.99f,.5f-abs(v)/1.76f));
   }
   // Occlusion tests on a distributed subset of the actor, including hands, boots, ribbon.
   for(size_t k=0;k<m.tri.size();k+=13){
    V p=m.tri[k].a;
    obstruction(q.from,p,hidden);
    if(j)obstruction(prev[k].a,p,hits);
    if(zone==1 || k%39==0){
     V down=-Y;
     RTCRayHit h{};h.ray=ray(p,down,20000,1);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
     rtcIntersect1(world,&h);
     if(h.hit.geomID!=RTC_INVALID_GEOMETRY_ID)clearance=min(clearance,h.ray.tfar);
    }
   }
   for(V d:{X,-X,Y,-Y,Z,-Z}){
    RTCRayHit h{};h.ray=ray(q.from,d,20000,1);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
    rtcIntersect1(world,&h);
    if(h.hit.geomID!=RTC_INVALID_GEOMETRY_ID) closeCam=min(closeCam,h.ray.tfar);
   }
   swap(prev,m.tri);
  }
  printf("S%02d  samples=%d  min_frame_margin=%.2f%%  below_m=%.3f  camera_axis_m=%.3f  sight_hits=%d  swept_hits=%d\n",
     i+1,n+1,margin*100,clearance,closeCam,hidden,hits);
  failed|=(margin<.03f||hits||hidden||closeCam<.05f||clearance<.01f);
 }
 rtcReleaseScene(world);
 return failed;
}

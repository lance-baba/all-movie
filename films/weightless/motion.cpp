// Portrait technical trial. The static world and the body use separate Embree builds.
float rollAngle=0;
#include "layout.inc"
#include "route.h"
#include "../../lib/v10/exposure.h"
#include <cassert>
RTCDevice device;
void attach(unsigned id){
 auto &s=sets[id];size_t n=s.tri.size();
 auto g=rtcNewGeometry(device,RTC_GEOMETRY_TYPE_TRIANGLE);
 rtcSetGeometryBuildQuality(g,id==1?RTC_BUILD_QUALITY_MEDIUM:RTC_BUILD_QUALITY_LOW);
 rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,s.tri.data(),0,12,n*3);
 auto idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
 for(unsigned j=0;j<n*3;j++)idx[j]=j;
 rtcSetGeometryMask(g,1);rtcCommitGeometry(g);rtcAttachGeometryByID(world,g,id);rtcReleaseGeometry(g);
}
void falling(float sec){
 // A folded lobed amber leaf in the foreground. The same arc resumes on return.
 float u=sec<6?sec:6+(sec-26),end=smooth(sat((u-6)/2.78f));
 u=min(u,8.76f);
 float x=-.52f-.18f*sinf(2.69f*u)+.11f*cosf(4.1f*u);
 float h=1.95f-.148f*min(u,6.f)+.10f*sinf(u*4.5f);
 float z=1.58f+.17f*cosf(u*3.52f);
 V o(x,mix(h,ground(x,z)+.04f,end),z);
 float w=1-end;
 V d=V(.93,w*(.83*sinf(5.13*u+.71)-.21),.44f*cosf(3.45f*u)).unit();
 V v=V(0,w*(.76+.47f*sinf(7.8f*u)),.73*cosf(6*u)+end).unit();
 V n=d.cross(v).unit();v=n.cross(d);
 auto center=o+n*.003f;
 V last;
 for(int i=0;i<=90;i++){
  float a=TAU*i/90,da=fabsf(a-PI);
  float r=.078f*(.634f+.45f*powf(.5f+.5f*cosf(6*a),2.f)+.09*cosf(18*a));
  r*=1.f-.67f*remap(1.9,3.14,da<PI?PI-da:0);
  V tip=center+(d*cosf(a)+v*(sinf(a)*.92f))*r+n*(.014f*cosf(2*a)+.006f*sinf(6*a+u));
  if(i){
   float sunlit=.49f+.34f*abs(n.dot(sun))+.18f*cosf(6*a);
   tri(center,last,tip,M(V(1.97f,.443f+.119f*cosf(a),.011f)*sunlit,LIGHT));
   if(i%15==0)pipe(center,tip,.0012f,M(V(1.61,.78,.126),LIGHT),4);
  }
  last=tip;
 }
 pipe(o-d*.094,o,.002f,M(V(.62,.194,.05),LIGHT),6);
}
int main(int argc,char**argv){
 if(argc!=7)return 1;
 int shot=atoi(argv[1]),w=atoi(argv[2]),begin=atoi(argv[3]),count=atoi(argv[4]),mask=atoi(argv[5]);
 zone=region[shot];layout();camera(0);flags=mask;
 Flight base{pose,eye,target,fov};
 auto fp=fopen("volume.bin","rb");assert(fp&&fread(probes,1,sizeof probes,fp)==sizeof probes);fclose(fp);
 device=rtcNewDevice("threads=4");world=rtcNewScene(device);
 rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);
 swap(sets[1],sets[0]);
 // Degenerate prefix keeps terrain indices identical to the still renderer.
 for(int i=0;i<personEnd;i++)sets[1].tri[i]={};
 attach(1);rtcCommitScene(world);
 if(zone==1)shadow.make();else terrainBake();if(zone==5)cloud.bake();
 int S=int(.5f+sqrtf(v10::spp));assert(S*S==v10::spp);
 for(int i=begin;i<begin+count;i++){
  double stamp=omp_get_wtime();
  float t=v10::stamp(i),u=v10::progress(i,(startSec[shot+1]-startSec[shot])*v10::rate);
  Flight q=flight(shot,t,base);at=t;
  eye=q.from;target=q.look;fov=q.angle;
  float s=sinf(TAU*u);
  rollAngle=shot==2?-.067*s:shot==3?.143*s:shot==4?-.148*s:shot==5?.045*s:0;
  auto &m=sets[0];m.tri.clear();m.mat.clear();
  walker(q.actor);assert(int(m.tri.size())==personEnd);
  if(zone==1){
   // A separate mesh keeps the traveller's face span identical.
   swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
   falling(startSec[shot]+t);swap(sets[0],sets[2]);
  }
  for(int j:{0,2})if(sets[j].tri.size()){
   if(i==begin)attach(j);
   else{auto g=rtcGetGeometry(world,j);
    rtcUpdateGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0);rtcCommitGeometry(g);}
  }
  rtcCommitScene(world);
  string path=string(argv[6])+"/"+to_string(i)+".ppm";
  expose(w,S,path.c_str());
  fprintf(stderr,"shot%d %d %.3f\n",shot,i,omp_get_wtime()-stamp);
 }
 rtcReleaseScene(world);rtcReleaseDevice(device);
}

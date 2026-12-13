// A camera-only stress test. No wind or animated geometry.
#define main stillMain
#include "../main.cpp"
#undef main
#include <array>
#include "rigtypes.h"
constexpr int countFrames=60;
V home;
Rig camera(int t){
 float u=(t-30)/60.f;
 V delta=scene==3?V(1.12f,.051f,-.89f):scene==2?V(-1.32f,.04f,-.8f):V(.49f,.056f,-.213f);
 return Rig(home+delta*u,target+delta*(u*.21f),fov);
}
V bend(V,float){return {};}
#include "combine.h"

void frame(int t){
 Rig c=camera(t);eye=c.o;
 auto dir=[&](float x,float y){return (c.f+(c.a*(x/H-1)+c.b*(.5f-y/H+shift))*c.h).unit();};
 auto &buf=cache[t%13];buf.resize(W*H);
 // Evaluate the same scattering integral at half resolution.
 vector<V> fog;
 if(scene==3){
  fog.resize(W*H/4);
  #pragma omp parallel for schedule(dynamic,4)
  for(int j=0;j<H/2;j++)for(int i=0;i<W/2;i++){
   seed=(1+i+j*W+t*W*H)*3173197103u;
   fog[i+j*W/2]=mist(dir(2*i+1,2*j+1));
  }
 }
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int id=i+j*W;
  V d=dir(i+.5f,j+.5f);
  RTCRayHit r{};r.ray=ray(eye,d);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&r);
  bool miss=r.hit.geomID==RTC_INVALID_GEOMETRY_ID;
  int k=miss?0:sets[r.hit.geomID].mat[r.hit.primID].k;
  // The orbital background is a direction field seen through the pressure pane.
  float z=miss||(scene==4&&k==GLASS)?1e5f:c.f.dot(d)*r.ray.tfar;
  V sum;
  seed=((1+id)*3173197103u)^((1+t)*2647529111u);R();R();
  float a=R(),b=R();
  for(int s=0;s<2;s++){
   V rgb=shade(eye,dir(i+(s?1-a:a),j+(s?1-b:b)));
   sum=sum+V(min(6.f,rgb.x),min(6.f,rgb.y),min(6.f,rgb.z))*.5f;
  }
  if(scene==3){
   int x=i/2,y=j/2,l=clamp(x+(i%2?1:-1),0,W/2-1),h=clamp(y+(j%2?1:-1),0,H/2-1);
   auto row=[&](int m){return mix(fog[m*W/2+x],fog[m*W/2+l],.25f);};
   sum=sum+mix(row(y),row(h),.25f);
  }
  auto enc=[](float x){return (unsigned char)min(255.f,roundf(104*sqrtf(max(0.f,x))));};
  buf[id]={enc(sum.x),enc(sum.y),enc(sum.z),(unsigned char)k,z};
 }
}
#ifdef MATCHES
#include "matches.h"
#endif
int main(int argc,char**argv){
 if(argc!=2)return 2;
 scene=atoi(argv[1]);seed=1071+scene;
 stepSize=scene==3?.212:scene==4?.089:.362;
 if(scene==3)factory();else if(scene==4)port();else street();
 home=eye;
 auto load=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();
#ifdef MATCHES
 return matches();
#endif
 double start=omp_get_wtime();
 for(int t=0;t<countFrames;t++){
  frame(t);
  if(t==30)record(t,0,countFrames-1,"raw",true);
  if(t>=limit)record(t-limit,0,countFrames-1,"rgb",false);
  if(t%10==0)fprintf(stderr,"%d %d %.1fs\n",scene,t,omp_get_wtime()-start);
 }
 for(int t=countFrames-limit;t<countFrames;t++)record(t,0,countFrames-1,"rgb",false);
 fprintf(stderr,"%d done %.1fs\n",scene,omp_get_wtime()-start);
}

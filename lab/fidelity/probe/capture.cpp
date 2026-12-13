// Reuse the exact set, path and exposure from the material study.
#define main originalStudy
#include "../../patina/main.cpp"
#undef main
#include "path.h"
struct RaySample{unsigned char r,g,b,k;float z;};
constexpr int W=1280,H=640;
static_assert(sizeof(RaySample)==8);
void frame(int t){
 Rig c=camera(t);eye=c.o;
 auto dir=[&](float x,float y){return (c.f+(c.a*(x/H-1)+c.b*(.5f-y/H+shift))*c.h).unit();};
 vector<RaySample> buf(4*W*H);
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
  V air;
  if(scene==3){
   int x=i/2,y=j/2,l=clamp(x+(i%2?1:-1),0,W/2-1),h=clamp(y+(j%2?1:-1),0,H/2-1);
   auto row=[&](int m){return mix(fog[m*W/2+x],fog[m*W/2+l],.25f);};
   air=mix(row(y),row(h),.25f);
  }
  for(int s=0;s<4;s++){
   int x=2*i+s%2,y=2*j+s/2,id=x+y*2*W;
   seed=((1+id)*3173197103u)^((1+t)*2647529111u);R();R();
   V d=dir(.5f*(x+R(.19,.81)),.5f*(y+R(.19,.81)));
   RTCRayHit r{};r.ray=ray(eye,d);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
   rtcIntersect1(world,&r);
   bool miss=r.hit.geomID==RTC_INVALID_GEOMETRY_ID;
   int k=miss?0:sets[r.hit.geomID].mat[r.hit.primID].k;
   float z=miss||(scene==4&&k==GLASS)?1e5f:c.f.dot(d)*r.ray.tfar;
   V rgb=shade(eye,d)+air;
   auto enc=[](float x){return (unsigned char)min(255.f,roundf(104*sqrtf(max(0.f,x))));};
   buf[id]={enc(rgb.x),enc(rgb.y),enc(rgb.z),(unsigned char)k,z};
  }
 }
 char file[80];sprintf(file,"samples/%02d.bin",t);FILE*f=fopen(file,"wb");
 if(!f||fwrite(buf.data(),sizeof(RaySample),buf.size(),f)!=buf.size()||fclose(f))exit(4);
}
#ifndef INCLUDED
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
 double start=omp_get_wtime();
 for(int i=0;i<60;i++){
  int t=(24+i)%60;
  frame(t);
  if(i%10==9)fprintf(stderr,"%d %d %.1fs\n",scene,i+1,omp_get_wtime()-start);
 }
}
#endif

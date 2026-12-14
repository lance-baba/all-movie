#include "engine.h"
#include <array>
#include <chrono>
#include <deque>
#include "../understory/field.h"
#include "diffuse.inc"
int setID;
float aperture;
#include "../../lib/v10rc/materials.h"
#include "../../lib/v10rc/assets.h"
#include "../../lib/v10rc/rig.h"
#include "camera.cpp"
int ends[3],starts[4],stops[4],which;
struct Bound{int i;Bound():i(which++){starts[i]=sets[0].tri.size();}~Bound(){stops[i]=sets[0].tri.size();}};
struct CarBound{~CarBound(){for(int i=0;i<3;i++)ends[i]=sets[i].tri.size();}};
bool withDriver;
#include "car.inc"
#include "yards.h"
Drive *state;
thread_local int objectID,surfaceID;
vector<int> parts;
int component(Hit &h){
 if(h.mat.k>=TYPE)return h.face<ends[2];
 if(h.mat.k==GLASS)return h.face<ends[1];
 return parts[h.face];
}
float pool(V p){
 return remap(1.29,.78,abs(p.z-2.09f+.17f*p.x+.21f*noise(p*5)))*remap(2.2,1.58,abs(p.x));
}
float moment;
V wave(V p){
 float x=p.x*5,z=p.z*5;
 int i=floor(x),j=floor(z);float phase=moment*1.65+hash2(i,j);
 float age=phase-floor(phase),dx=x-i-.5,dz=z-j-.5,r=hypotf(dx,dz);
 return V(dx,0,dz)*(3.8*expf(-sq((r-.48f*age)*14))*(1-age));
}
#include "glass.inc"
Mesh rest[3];
vector<array<V,3>> normals;
vector<Lamp> sources;
void loadCar(){
 for(int i=0;i<3;i++)rest[i]=sets[i];
 normals=smoothFaces;sources=lamps;
 parts.resize(sets[0].tri.size());
 fill(parts.begin()+12,parts.begin()+ends[0],1);
 for(int j=0;j<4;j++)fill(parts.begin()+starts[j],parts.begin()+stops[j],j+2);
}
void pose(Shot &s){
 state=&s.car;eye=s.e;moment=s.t;
 for(int i=0;i<3;i++){
  #pragma omp parallel for
  for(int j=i?0:12;j<ends[i];j++){
   auto &m=s.car.part[i?1:parts[j]];
   auto &u=rest[i].tri[j];sets[i].tri[j]={m.pt(u.a),m.pt(u.b),m.pt(u.c)};
   if(!i&&j<normals.size())for(int k=0;k<3;k++)smoothFaces[j][k]=m.vec(normals[j][k]);
  }
 }
 lamps=sources;
 if(setID==2)for(auto &l:lamps)if(l.p.y<.7&&abs(l.p.z-.183)<.01){
  auto &m=s.car.part[1];l.p=m.pt(l.p);l.axis=m.vec(l.axis);l.color=l.color*s.car.power;
 }
}
void sceneUpdate(){
 static RTCGeometry g[3];
 static RTCDevice dev=rtcNewDevice("threads=4");
 if(!world){
  world=rtcNewScene(dev);rtcSetSceneFlags(world,RTC_SCENE_FLAG_DYNAMIC);rtcSetSceneBuildQuality(world,RTC_BUILD_QUALITY_LOW);
  for(int i=0;i<3;i++){
   auto &tri=sets[i].tri;size_t n=tri.size();if(!n)continue;
   auto h=g[i]=rtcNewGeometry(dev,RTC_GEOMETRY_TYPE_TRIANGLE);
   rtcSetGeometryBuildQuality(h,RTC_BUILD_QUALITY_REFIT);
   rtcSetSharedGeometryBuffer(h,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,tri.data(),0,12,n*3);
   auto idx=(unsigned*)rtcSetNewGeometryBuffer(h,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
   for(int j=0;j<3*n;j++)idx[j]=j;
   rtcSetGeometryMask(h,i?2:1);rtcCommitGeometry(h);rtcAttachGeometryByID(world,h,i);
  }
 }else for(auto h:g)if(h){rtcUpdateGeometryBuffer(h,RTC_BUFFER_TYPE_VERTEX,0);rtcCommitGeometry(h);}
 rtcCommitScene(world);
}
struct Pixel{
 unsigned short r,g,b,depth;
 unsigned char part,k;
 V col()const{return V(r,g,b)/3900;}
};
float frac(float a){return a-floor(a);}
V jitter(int j){return {.23f+.54f*frac(j*.754877666f),.23f+.54f*frac(.5f+j*.569840291f),0};}
void trace(Shot &s,int w,int frame,const char* path,int strata){
 int h=w/2;
 pose(s);sceneUpdate();
 V j=jitter(frame);vector<Pixel> img(w*h);
 #pragma omp parallel for schedule(dynamic,3)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;V sum;float depth=0;
  for(int z=0;z<strata*strata;z++){
   seed=(i+77)*1346971u ^ ((frame+567)*15485863u+(z+127)*3173197103u);R();R();
   float dx=strata==1?j.x:(z%strata+R())/strata,dy=strata==1?j.y:(z/strata+R())/strata;
   V d=(s.f+(s.a*(x+dx-h)+s.b*(.5f*h-y-dy))*(s.scale/h)).unit();
   float r=s.iris*sqrtf(R()),a=TAU*R();
   V offset=(s.a*cosf(a)+s.b*sinf(a))*r;
   V ray=(d*(s.focus/d.dot(s.f))-offset).unit();
   float distance;objectID=0;surfaceID=0;
   V c=incoming(s.e+offset,ray,distance);
   V haze=(flags&16)?V():dust(ray,distance);
   sum=sum+clampV(c+haze,0,16);depth+=min(31.99f,distance*ray.dot(s.f));
  }
  V c=sum*(3900.f/(strata*strata));
  img[i]={(unsigned short)c.x,(unsigned short)c.y,(unsigned short)c.z,(unsigned short)(depth*2048/(strata*strata)),(unsigned char)objectID,(unsigned char)surfaceID};
 }
 FILE*out=fopen(path,"wb");if(!out||fwrite(img.data(),sizeof(Pixel),img.size(),out)!=img.size())exit(11);fclose(out);
}
#include "resolve.cpp"
int main(int argc,char**argv){
 int id=atoi(argv[1]);setID=id<4?2:3;withDriver=(id==1||id==6)&&string(argv[2])!="baseline"&&string(argv[2])!="empty";scene=3;seed=4817;initNoise();stepSize=.29;
 if(setID==2)harbor();else court();
 string mode=argv[2];
 if(mode=="baseline"){exportMesh();return 0;}
 if(mode=="empty"){
  auto &s=sets[0];s.tri.erase(s.tri.begin()+12,s.tri.begin()+ends[0]);s.mat.erase(s.mat.begin()+12,s.mat.begin()+ends[0]);exportMesh();return 0;
 }
 int w=atoi(argv[3]),a=atoi(argv[4]),b=atoi(argv[5]),lo=atoi(argv[6]),hi=atoi(argv[7]);
 flags=atoi(argv[9]);loadCar();
 auto load=[](const char*name,void*data,size_t count){
 FILE*f=fopen(name,"rb");if(!f||fread(data,1,count,f)!=count)exit(4);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 if(mode=="resolve"){resolve(id,w,a,b,lo,hi,argv[8]);return 0;}
 for(int f=lo;f<=hi;f++){
  char path[2048];sprintf(path,"%s/%04d.bin",argv[8],f);
  if(FILE* prior=fopen(path,"rb")){fseek(prior,0,SEEK_END);long n=ftell(prior);fclose(prior);if(n==w*w/2*sizeof(Pixel))continue;}
  double start=omp_get_wtime();
  Shot s(id,f/24.f,(f-a)/float(b-a));
  trace(s,w,f,path,atoi(argv[10]));
  fprintf(stderr,"%03d %.3fs %.4fm %.4fm/s %.4fyaw %.4fsteer %.5fpitch\n",f,omp_get_wtime()-start,s.car.travel,s.car.speed,s.car.heading,s.car.turn[2],s.car.pitch);
 }
}

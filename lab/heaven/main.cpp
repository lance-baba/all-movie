#include <cstdlib>
#include <cstring>
#include <memory>
const bool referencePass=std::getenv("HEAVEN_REFERENCE")!=nullptr;
#include "core.h"
#include "life.h"
#include "runner.h"
#include "details.h"
#include "home.h"
#include "nature.h"
#include "realm.h"
#ifdef FOREST_FOCUS
#include "forest-focus.h"
#endif
void draw(int W,int S){
 int H=W*9/16;
#ifdef FOREST_FOCUS
 vector<V> farColor(W*H);
 vector<float> coverage(W*H);
#endif
 vector<V> pix(W*H),bloom(W*H/16),tmp(bloom.size());
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 V c;
 for(int k=0;k<S;k++){
 float h=(k+.5)/S-.5,g=((i+j)&1)?-h:h;
 if(S>=4){int m=int(sqrtf(S)+.5);h=(k%m+.5f)/m-.5f;g=(k/m+.5f)/m-.5f;}
 float u=(2*(i+h+.5f)-W)/W,v=(H-2*(j+g+.5f))/W;
 V rayD=(dirV+(rightV*u+upV*v)*fov).unit();
 V a=raycolor(eye,rayD);a=V(min(a.x,15.f),min(a.y,15.f),min(a.z,15.f));c=c+a;
#ifdef FOREST_FOCUS
 if(distant){farColor[j*W+i]=farColor[j*W+i]+a/S;coverage[j*W+i]+=1.f/S;}
#endif
 }
 pix[j*W+i]=c/S;
 }
#ifdef FOREST_FOCUS
 distantFocus(W,H,pix,farColor,coverage);
#endif
 int w=W/4,h=H/4;
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 V c=pix[j*W+i];int p=j/4*w+i/4;
 bloom[p]=bloom[p]+c*(sat((max({c.x,c.y,c.z})-.84f)*.78f)/16);}
 for(int n:{2,5,11}){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 V c;for(int k=-n;k<=n;k++)c=c+bloom[j*w+clamp(i+k,0,w-1)];
 tmp[j*w+i]=c/(2*n+1);}
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 V c;for(int k=-n;k<=n;k++)c=c+tmp[clamp(j+k,0,h-1)*w+i];
 bloom[j*w+i]=bloom[j*w+i]*.42+c*(.58/(2*n+1));}}
 vector<unsigned char> buf(W*H*3);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 float x=(2.f*i-W)/W,y=(2.f*j-H)/H;
 int ix=j*W+i,a=min(w-2,i/4),b=min(h-2,j/4);
 V l=mix(mix(bloom[b*w+a],bloom[b*w+a+1],(i%4)*.25f),mix(bloom[b*w+w+a],bloom[b*w+w+a+1],(i%4)*.25f),(j%4)*.25f);
 V c=(pix[ix]+l*(scene==1?.62:.31))*exposure*(1-.317*x*x-.162*y*y);
 c=V(film(c.x),film(c.y),film(c.z));float gray=c.dot({.24,.67,.09});c=mix(V(gray),c,.895f);
 int pos=ix*3;
 for(float a:{c.x,c.y,c.z})buf[pos++]=int(255*sqrtf(sat(a))+.49f);}
 fwrite(buf.data(),1,buf.size(),stdout);
}
#include <string>
#include "grove.h"
#include "land.h"
#include "city.h"
V journey(float t);
#include "creatures.h"
struct Move {V p,d;float bank;};
V journey(float t){
 // World units in metres. This function is shared with the audio cue sheet.
 return V(6*sin(t*.92)+19*sin(.657*t+.11)*pulse(12,6,t),
  17+4*sin(1.5*t)+24*ease(2,7,t)+27*ease(8,13,t)+364*ease(14.55,24.23,t),-22*t);
}
Move dolly(float t){
 V p=journey(t),d=(journey(t+.25)-journey(t-.25)).unit();
 V h=V(d.x,0,d.z).unit(),right=h.cross(Y);
 float bank=.31*sin(t*.92)+.26*sin(t*.657)*pulse(11,5,t);
 // Original second-round spline, now flown directly by the viewer.
 float pass=ease(1.4,6.8,t),cross=pulse(4.41,1.32,t);
 V cam=p+right*(1.85*(1-pass)+2.74*cross-1.49*pulse(2.26,.62,t))+h*mix(-9.7f,1.03f,pass)+Y*(2.59-.95*pass+1.09*cross);
 float yaw=-.058+.158*pulse(1.38,1.52,t)+.245*pulse(8.58,1.57,t)-.11*pulse(12.28,1.29,t)+.435*pulse(14.13,1.52,t)
           -.475*pulse(18.43,1.63,t)+.203*ease(19,24,t);
 float pitch=-.081+.114*pass+.073*pulse(8.2,1.13,t)-.34*pulse(13.06,1.28,t)
            +.619*pulse(17.54,2.12,t)-.105*ease(19,23.4,t);
 V gaze=mix(h,-Z,ease(4,8,t)*.88)+X*yaw+Y*pitch;
 camera(cam,cam+gaze,bank*.36-.076*pulse(18.2,1.6,t),.838+.087*pass-.163*ease(20,24,t));
 return {p,d,bank};
}
int main(int argc,char**argv){
 if(argc<4)return 2;
 int W=atoi(argv[1]),S=atoi(argv[2]);if(W%64||W<320||W>1920||!(S==4||S==9||S==16||S==49))return 2;
 scene=2;seed=587;
 if(getenv("SHAPES")){
  clayOnly=true;
  for(int j=0;j<3;j++){
   sets[0].tri.clear();sets[0].mat.clear();
   if(j==0)belfry({});
   if(j==1)observatory({},47);
   if(j==2)gallery({},0,11,8,9,false);
   commit();dev=rtcNewDevice("threads=3");motion();
   V p=Y*(j==0?36:j==1?-8:6);
   for(V v:{Z,V(.88,.22,.47),V(0,1,.01)}){
    camera(p+v*(j==2?112:157),p,0,j==2?.82:.85);
    draw(W,S);
   }
   rtcReleaseScene(world);rtcReleaseScene(actors);rtcReleaseDevice(dev);
   actors=nullptr;
  }
  return 0;
 }
 // Reserve once instead of copying 33 million faces at the next growth boundary.
 if(!referencePass){
   sets[0].tri.reserve(41000000);sets[0].mat.reserve(41000000);
   cliffNormals.reserve(5500000);
   cliffPoints.reserve(5500000);
 }
 double startTime=omp_get_wtime(),mainSeconds=0;
 std::unique_ptr<unsigned char[]> front;
 if(!referencePass&&getenv("PROOF"))front.reset(new unsigned char[sizeof air]);
 realm();commit();dev=rtcNewDevice("threads=3");
 for(int f=0;f<=576;f++){
   T=f/24.f;auto m=dolly(T);
   V head=m.p+Y*1.48;
   float focus=(head-eye).unit().dot(dirV);
   fprintf(stderr,"pov,%d,%.5f,%.5f,%.5f\n",f,focus,(head-eye).len(),(head-eye).dot(rightV));
   auto r=ray(eye,(head-eye).unit(),(head-eye).len());rtcOccluded1(world,&r);
   int near=0;
   for(int k=0;k<20;k++){
    V probe=disk(k*2.4)+Y*sin(k*4.129);
    if(blocked(eye,probe.unit(),.62)||blocked(m.p+Y,probe.unit(),1.45))near++;
   }
   float bird=1e5,dragon=1e5;
   auto nearest=[&](V a){return min((a-eye).len(),(a-head).len());};
   for(int i=0;i<102;i++)bird=min(bird,nearest(craneAt(T,i)));
   for(int i=0;i<=364;i++)dragon=min(dragon,nearest(spineAt(T,.5*i)));
   fprintf(stderr,"range,%d,%.4f,%.4f,%.4f,%.4f,%.4f\n",f,bird,dragon,m.p.x,m.p.y,m.p.z);
   fprintf(stderr,"path,%d,%.4f,%.4f,%.4f,%.5f,%.5f,%.5f,%d,%d\n",f,eye.x,eye.y,eye.z,dirV.x,dirV.y,dirV.z,r.tfar<0,near);
 }
 if(!referencePass)beginLight();
 double ready=omp_get_wtime();
 for(int arg=3;arg<argc;arg++){
  int f=atoi(argv[arg]);if(f<0||f>576)return 2;
  T=f/24.f;auto m=dolly(T);flash=0;seed=716;
  swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
  beasts(T);
  // Subjective view throughout. The old rider spline remains a clearance probe only.
  swap(sets[0],sets[2]);motion();
  V save=eye;
  for(int a=0;a<(getenv("PROOF")?8:1);a++){
    clayOnly=a==1||a==2||a==3;clearAir=a==4;
    eye=save+rightV*(a==2?-1.4:a==3||a==6?1.4:0);
    double tick=omp_get_wtime();
    if(referencePass&&!clayOnly)beginLight();
    // 0,5,7 have the same eye, orientation, lens, time and static occluders.
    // 1..4 do not write the atmosphere, 6 needs a separate solve.
    if(referencePass){if(!clayOnly&&!clearAir)atmospherePass();}
    else if(a==0)atmospherePass();
    else if(a==6){std::memcpy(front.get(),air,sizeof air);atmospherePass();}
    else if(a==7)std::memcpy(air,front.get(),sizeof air);
    draw(!a?W:a==7?384:512,!a?S:4);
    if(!a)mainSeconds+=omp_get_wtime()-tick;
  }
  fprintf(stderr,"done %d\n",f);
 }
 fprintf(stderr,"cost,%d,%.6f,%.6f,%.6f\n",int(referencePass),ready-startTime,mainSeconds,omp_get_wtime()-startTime);
 unsigned long long solved=0;for(auto &x:countsRock)solved+=x.n;fprintf(stderr,"rock,%llu\n",solved);
}

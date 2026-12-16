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
 float wide=ease(4,9,t),far=ease(18,24,t);
 float orbit=.19*sin(t*1.02)+.59*pulse(4.6,1.45,t)+.74*pulse(11.73,2.15,t)-.43*pulse(17.6,2.78,t)+.71*pulse(20.87,1.27,t);
 V cam=p+(right*sin(orbit)-h*cos(orbit))*(7.96+2.57*wide+5*far)+Y*(2.04+.37*cos(t*.96)-d.y*1.04+4*pulse(12.7,2.3,t)+far*3.1);
 V target=p+Y*(1.21+.45*wide+1.56*far)+h*.96+X*.39;
 camera(cam,target,.34*bank,.806+.079*wide+.04*far);
 return {p,d,bank};
}
int main(int argc,char**argv){
 if(argc<4)return 2;
 int W=atoi(argv[1]),S=atoi(argv[2]);if(W%64||W<320||W>1920||!(S==4||S==9||S==16||S==49))return 2;
 scene=2;seed=587;realm();commit();dev=rtcNewDevice("threads=3");
 for(int f=0;f<=576;f++){
   T=f/24.f;auto m=dolly(T);
   V head=m.p+Y*1.48;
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
 for(int arg=3;arg<argc;arg++){
  int f=atoi(argv[arg]);if(f<0||f>576)return 2;
  T=f/24.f;auto m=dolly(T);flash=0;seed=716;
  swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
  beasts(T);
  chase(m.p,atan2f(m.d.x,-m.d.z),m.bank,-asinf(m.d.y)*.31,2,.6);
  swap(sets[0],sets[2]);motion();
  V save=eye;
  for(int a=0;a<(getenv("PROOF")?8:1);a++){
    clayOnly=a==1||a==2||a==3;clearAir=a==4;
    eye=save+rightV*(a==2?-1.4:a==3||a==6?1.4:0);
    if(!clayOnly&&!clearAir)atmospherePass();
    draw(!a?W:a==7?384:512,!a?S:4);
  }
  fprintf(stderr,"done %d\n",f);
 }
}

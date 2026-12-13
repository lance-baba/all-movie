// Subpixel reprojection experiment for rigid sets. No post-sharpening.
#define INCLUDED
#include "capture.cpp"
#undef main
#include "baseline.h"
#include <cstring>
constexpr int sw=2*W,sh=2*H,radius=6;
vector<RaySample> frames[13];
void readSamples(int t){
 auto &f=frames[t%13];f.resize(sw*sh);
 char path[80];sprintf(path,"samples/%02d.bin",t);
 FILE *in=fopen(path,"rb");if(!in||fread(f.data(),8,sw*sh,in)!=sw*sh)exit(4);fclose(in);
}
V unpack(RaySample p){return V(int(p.r)*p.r,int(p.g)*p.g,int(p.b)*p.b);}
V display(V c){
 c=c*(exposure/(104*104));
 V f(tone(c.x),tone(c.y),tone(c.z));
 return mix(V(f.dot({.24,.67,.09})),f,1.035f);
}
void output(int t,const char *dir,const vector<V>&img){
 vector<unsigned char> bytes(W*H*3);
 #pragma omp parallel for
 for(int i=0;i<W*H;i++){
  int j=3*i;
  for(float val:{img[i].x,img[i].y,img[i].z})bytes[j++]=clamp(int(roundf(val*255)),0,255);
 }
 char path[120];sprintf(path,"%s/%03d.ppm",dir,t+120*scene);
 FILE *f=fopen(path,"wb");if(!f)exit(3);
 fprintf(f,"P6\n%d %d\n255\n",W,H);
 if(fwrite(bytes.data(),1,bytes.size(),f)!=bytes.size()||fclose(f))exit(5);
}
// Same four rays, averaged before applying the previous resolver. Use the
// nearest subsample to the pixel centre as its representative depth.
void pooled(int t){
 auto &src=frames[t%13];auto &dst=cache[t%13];dst.resize(W*H);
 #pragma omp parallel for
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  V c;int id=2*y*sw+2*x;
  RaySample p=src[id];float md=2;
  for(int s=0;s<4;s++){
   int j=id+(s%2)+sw*(s/2);
   auto a=src[j];c=c+unpack(a);
   seed=((1+j)*3173197103u)^((1+t)*2647529111u);R();R();
   float v=R(.19,.81)+s/2-1,u=R(.19,.81)+s%2-1;
   if(u*u+v*v<md){p=a;md=u*u+v*v;}
  }
  auto encode=[](float a){return (unsigned char)min(255.f,roundf(.5f*sqrtf(a)));};
  dst[x+y*W]={encode(c.x),encode(c.y),encode(c.z),p.k,p.z};
 }
}
void resolve(int t,int lo,int hi,bool control){
 const Rig c=camera(t);
 struct Projection {V x,y,z;float a,b,d,w;RaySample* base;};
 Projection m[12];int n=0;
 for(int i=lo;i<=hi;i++)if(i!=t){
  Rig q=camera(i);V v=c.o-q.o;
  m[n++]={q.a*(sh/q.h),q.b*(-sh/q.h),q.f,q.a.dot(v)*sh/q.h,-q.b.dot(v)*sh/q.h,q.f.dot(v),1-.065f*abs(i-t),frames[i%13].data()};
 }
 vector<V> resolved(W*H),raw(W*H);
 auto *src=frames[t%13].data();
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  V pixel,base;
  for(int s=0;s<4;s++){
   int xx=x*2+s%2,yy=y*2+s/2;
   auto p=src[yy*sw+xx];
   V sum=unpack(p);base=base+sum;
   float z=p.z,weights=1;
   V v=(c.f+(c.a*((xx+.5f)/sh-1)+c.b*(.5f+shift-(yy+.5f)/sh))*c.h)*z;
   float tol=.006f+z*.009f;
   for(int j=0;j<n;j++){
    auto &a=m[j];
    float depth=a.z.dot(v)+a.d;
    float inv=1/depth;
    float u=(a.x.dot(v)+a.a)*inv+sh-.5f,w=(a.y.dot(v)+a.b)*inv+sh*(.5f+shift)-.5f;
    if(u<0||u>=sw-1||w<0||w>=sh-1)continue;
    int i=u,k=w;float dx=u-i,dy=w-k;
    auto *b=a.base+i+k*sw;
    auto tap=[&](RaySample q,float f){
     if(q.k!=p.k||fabsf(q.z-depth)>tol)return;
     float weight=f*a.w;
     if(p.k==GLASS||p.k==MIRROR||p.k==WATER||p.k>=TYPE){
      float diff=abs(int(p.r)-q.r)+abs(int(p.g)-q.g)+abs(int(p.b)-q.b);
      if(diff>66)return;
      weight*=1-diff*diff*0.00022f;
     }
     sum=sum+unpack(q)*weight;weights+=weight;
    };
    tap(b[0],(1-dx)*(1-dy));tap(b[1],dx*(1-dy));
    tap(b[sw],(1-dx)*dy);tap(b[sw+1],dx*dy);
   }
   pixel=pixel+display(sum/weights);
  }
  resolved[x+W*y]=pixel*.25f;
  if(control)raw[x+W*y]=display(base*.25f);
 }
 output(t,"fine",resolved);
 if(control)output(t,"raw",raw);
}
#ifndef STABILIZE
int main(int argc,char**argv){
 if(argc<2)return 2;
 scene=atoi(argv[1]);seed=1071+scene;
 if(scene==3)factory();else if(scene==4)port();else street();
 home=eye;
 bool trial=argc>2;
 int start=trial?24:0,end=trial?36:59;
 double t0=omp_get_wtime();
 for(int k=start;k<=end;k++){
  readSamples(k);
  if(k>=24&&k<=36)pooled(k);
  if(k==36)record(30,24,36,"pooled",false);
  if(k>=start+radius&&(!trial||k==36))resolve(k-radius,max(start,k-12),k,k==36);
  if(k%10==9)fprintf(stderr,"%d %d %.1fs\n",scene,k+1,omp_get_wtime()-t0);
 }
 if(!trial)for(int k=54;k<60;k++)resolve(k,k-6,59,false);
}
#endif

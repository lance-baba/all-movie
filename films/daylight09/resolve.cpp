// Bidirectional accumulation from real adjacent views. Each pass owns a single shot.
#include "model.h"
#include "rig.h"
#include "wind.h"
#include <array>
constexpr int W=1280,H=640,limit=6;
using FrameBuffer=vector<Pixel>;
FrameBuffer cache[2*limit+1];
void readframe(int id,int t,const char* folder){
 auto &pixels=cache[t%(2*limit+1)];
 pixels.resize(W*H);
 char path[512];snprintf(path,sizeof(path),"%s/%03d.bin",folder,120*id+t);
 FILE*in=fopen(path,"rb");
 if(!in||fread(pixels.data(),sizeof(Pixel),pixels.size(),in)!=pixels.size())exit(1);
 fclose(in);
}
V value(Pixel a){return V(int(a.r)*a.r,int(a.g)*a.g,int(a.b)*a.b);}
float tone(float x){return powf(sat((x*(2.51f*x+.03f))/(x*(2.43f*x+.59f)+.14f)),.454545f);}
void record(int t,int lo,int hi,const char *dir,bool raw){
 int first=max(lo,t-limit),last=min(hi,t+limit);
 vector<Rig> path;for(int k=0;k<120;k++)path.push_back(camera(k));
 const Rig c=path[t];
 vector<V> hdr(W*H);
 vector<unsigned char> pixels(W*H*3);
 auto &center=cache[t%13];
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int id=y*W+x;
  auto p=center[id];float z=p.depth;
  V pos=c.o+(c.f+c.a*((x+.5f-W*.5f)*c.h/H)+c.b*((H*.5f-y-.5f+shift*H)*c.h/H))*z;
  V sum=value(p);float weights=1;
  V speed;
  if(p.k==50){
   float sec=(t+.5f)/24;
   speed=(bend(pos,sec+.045f)-bend(pos,sec-.045f))*(1.f/2.16f);
  }
  for(int k=first;!raw&&k<=last;k++){
   if(t==k)continue;
   auto &a=path[k];int delta=k-t;
   V dir=(pos-a.o)+speed*float(delta);
   float depth=a.f.dot(dir);
   float scale=H/(depth*a.h);
   float u=a.a.dot(dir)*scale+H-.5f,v=H*(.5f+shift)-.5f-a.b.dot(dir)*scale;
   if(u<0||u>=W-1||v<0||v>=H-1)continue;
   int i=u,j=v;
   float fx=u-i,fy=v-j;
   float attenuation=p.k==WATER?.112f:p.k==50?.097f:p.k==GLASS||p.k==MIRROR?.09f:.053f;
   float falloff=1-abs(delta)*attenuation;
   auto src=cache[k%13].data()+j*W+i;
   float tol=.015f+depth*.017f;
   auto tap=[&](Pixel q,float w){
    float diff=fabsf(q.depth-depth);
    if(diff>tol)w*=diff>tol*3?.04f:.34f;
    w*=falloff;
    weights+=w;sum=sum+value(q)*w;
   };
   tap(src[0],(1-fx)*(1-fy));tap(src[1],fx*(1-fy));
   tap(src[W],(1-fx)*fy);tap(src[W+1],fx*fy);
  }
  hdr[id]=sum*(exposure/(weights*104*104));
 }
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int id=j*W+i;
  V c=hdr[id];
  if(!raw&&i>0&&j>0&&j<H-1&&i<W-1){
   V total;float wsum=0;
   float norm=1.f/(.06f+c.dot(c));
   for(int l:{-1,1,-W,W}){
    V d=hdr[id+l]-c;
    float w=1.f/(1.f+norm*d.dot(d)*7);
    total=total+d*w;wsum+=w;
   }
   c=c+total*(.72f/(1+wsum));
  }
  V f(tone(c.x),tone(c.y),tone(c.z));
  float grey=f.dot({.24,.67,.09});
  f=mix(V(grey),f,1.035f);
  int m=id*3;
  for(float val:{f.x,f.y,f.z})pixels[m++]=clamp((int)roundf(val*255),0,255);
 }
 char pathbuf[512];snprintf(pathbuf,sizeof(pathbuf),"%s/%03d.ppm",dir,t+120*scene);
 auto out=fopen(pathbuf,"wb");if(!out)exit(3);
 fprintf(out,"P6\n%d %d\n255\n",W,H);
 if(fwrite(pixels.data(),1,pixels.size(),out)!=pixels.size())exit(3);
 fclose(out);
}
int main(int argc,char**argv){
 if(argc<6)return 1;
 scene=atoi(argv[1]);int a=atoi(argv[2]),b=atoi(argv[3]);
 if(scene==0){eye={-10,5.2,13.4};target={-2,7,-3.4};fov=82;shift=.158;exposure=.78;}
 else if(scene==1){eye={0,1.74,6.15};target={0,2.49,-34};fov=81;shift=.028;exposure=.73;}
 else{eye={-5.73,1.27,8.53};target={.32,1.96,-.56};fov=76;shift=.085;exposure=.74;}
 for(int k=a;k<=min(a+limit,b);k++)readframe(scene,k,argv[4]);
 for(int k=a;k<=b;k++){
  if(k>a&&k+limit<=b)readframe(scene,k+limit,argv[4]);
  record(k,a,b,argv[5],argc>6);
 }
}

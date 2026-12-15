// World-direction radiance field plus radial distance for a short moving baseline.
// The people are removed before the ray bake. They are traced separately, every frame.
#include "layout.inc"
#include <cassert>
int main(int argc,char**argv){
 zone=atoi(argv[1]);layout();camera(0);
 auto fp=fopen(argv[2],"rb");assert(fp&&fread(probes,1,sizeof probes,fp)==sizeof probes);fclose(fp);
 for(int i=0;i<personEnd;i++)sets[0].tri[i]={};
 commit();if(zone==5)cloud.bake();else terrainBake();
 eye=V(0,alt[zone],zone==5?-170.f:0);
 if(argc>4)eye=V(0,3,-125);
 int W=1560,H=argc>4?820:zone==4?3300:zone==5?1536:2450;
 float dt=1/1080.f,start=zone==5?-.70f:zone==4?-.68f:-.66f;
 struct Pixel {unsigned char c[4];unsigned short z;};
 vector<Pixel> atlas(W*H);
 #pragma omp parallel for schedule(dynamic,2)
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){
  int k=i*W+j;
  float th=start+(i+.5f)*dt,ex=(j+.5f-W*.5)*dt;
  V axis=V(ex,-sinf(th),-cosf(th)).unit(),c;
  int S=zone==5?1:zone==2?3:4;
  float z=0;
  for(int s=0;s<S;s++)for(int t=0;t<S;t++){
   seed=(1+k)*3173197103u^(s*S+t+1)*2647529111u;
   float f=th+((s+R())/S-.5f)*dt,b=ex+((t+R())/S-.5f)*dt,depth;
   V dir=V(b,-sinf(f),-cosf(f)).unit();
   if(zone==5){c=c+atmosphere(dir);depth=16000;}
   else c=c+clampV(incoming(dir,depth),0,16);
   z+=depth;
  }
  z/=S*S;c=c/(S*S);
  if(zone==5)c=cloud.through(axis,c,z,k);else c=skyLayer(c,axis,z,k);
  float range=max(1.f,max(c.x,max(c.y,c.z)));
  auto &v=atlas[k];v.c[3]=clamp(int(ceilf(range)),1,255);
  int l=0;for(float x:{c.x,c.y,c.z})v.c[l++]=255*sqrtf(sat(x/v.c[3]))+.49f;
  v.z=clamp(int(sqrtf(z)*500+.5),1,65535);
 }
 auto o=fopen(argv[3],"wb");assert(o);
 fwrite(&W,4,1,o);fwrite(&H,4,1,o);fwrite(&dt,4,1,o);fwrite(&start,4,1,o);fwrite(atlas.data(),sizeof(Pixel),atlas.size(),o);fclose(o);
}

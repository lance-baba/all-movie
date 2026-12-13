#include "model.h"
#include "light.h"
#include "green.h"
#include "tower.h"
#include "park.h"
#include "lane.h"
#include "rig.h"
void shoot(int t,int W,int samples,const char *folder){
 auto cam=camera(t);viewAxis=cam.f;viewOrigin=cam.o;
 rayTime=flags&4?.5f:(t+.5f)/120;
 waveTime=flags&8?0:(t-60)/24.f;
 int H=W/2;
 vector<Pixel> pix(W*H);
 #pragma omp parallel for schedule(dynamic,3)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int idx=i+j*W;
  V col;
  float nearest=1.e6f;int mat=0;
  for(int l=0;l<samples;l++){
   seed=(1+idx)*3173197103u ^ (t+10)*73856093u ^ (l+1)*19349663u;
   float dx=(l+R())/samples,dy=R();
   if((i+j+t)&1)dx=1-dx;
   float u=2*((i+dx)/W)-1,v=.5f-(j+dy)/H+shift;
   V d=(cam.f+(cam.a*u+cam.b*v)*cam.h).unit();
   surface=1.e6f;kind=0;
   V c=shade(cam.o,d);
   if(surface<nearest){nearest=surface;mat=kind;}
   col=col+V(min(6.f,c.x),min(6.f,c.y),min(6.f,c.z));
  }
  auto channel=[&](float x){return (unsigned char)min(255.f,roundf(104.f*sqrtf(x/samples)));};
  pix[idx]={channel(col.x),channel(col.y),channel(col.z),(unsigned char)mat,nearest};
 }
 char path[512];snprintf(path,sizeof(path),"%s/%03d.bin",folder,120*scene+t);
 auto out=fopen(path,"wb");if(!out||fwrite(pix.data(),sizeof(Pixel),pix.size(),out)!=pix.size())exit(2);
 fclose(out);
}
int main(int argc,char**argv){
 if(argc<8)return 1;
 double start=omp_get_wtime();
 auto fp=fopen("letters","rb");if(!fp||fread(textMap,1,sizeof textMap,fp)!=sizeof textMap)return 2;fclose(fp);
 scene=atoi(argv[1]);flags=atoi(argv[7]);seed=1071+scene;
 if(scene==0)offices();else if(scene==1)park();else lane();
 commit();fprintf(stderr,"build %.2fs\n",omp_get_wtime()-start);
 for(int i=atoi(argv[2]);i<=atoi(argv[3]);i+=argc>8?atoi(argv[8]):1){
  shoot(i,atoi(argv[4]),atoi(argv[5]),argv[6]);
  if(i%10==0||i==atoi(argv[3]))fprintf(stderr,"scene %d at %d %.2fs\n",scene,i,omp_get_wtime()-start);
 }
}

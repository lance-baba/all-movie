#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "room.h"
void camera(int cam){
 shift=0;exposure=.79;
 switch(cam){
 case 0:eye={3.16,1.48,2.862};target={-.287,1.214,-.68};fov=90;break;
 case 1:eye={-2.005,1.29,2.402};target={.58,1.12,-.61};fov=90;break;
 case 2:eye={-1.26,1.26,-.69};target={.36,1.35,2.99};fov=88;break;
 case 3:eye={1.06,1.29,1.14};target={-2.58,1.15,.33};fov=73;break;
 case 4:eye={-1.02,1.38,1.13};target={3.66,1.18,.62};fov=74;break;
 case 5:eye={-.90,1.023,1.21};target={-.072,.512,.033};fov=52;break;
 case 6:eye={0,1.32,2.84};target={0,1.165,-.1};fov=99;break;
 case 7:eye={.05,1.4,1.53};break;
 case 8:eye={.05,1.4,1.53};target={-.23,1.3,-1.32};fov=98;break;
 case 10:eye={1.72,1.25,-.86};target={-.51,1.32,2.53};fov=83;break;
 case 9:eye={1.95,1.27,1.49};target={-.13,1.08,-1.25};fov=67;break;
 case 11:eye={-.58,.657,.521};target={-.273,.488,.231};fov=43;exposure=.56;break;
 case 12:eye={-.064,.668,.572};target={.096,.494,.144};fov=49;exposure=.46;break;
 case 13:eye={.15,.96,.231};target={.174,.479,-.117};fov=49;exposure=.49;break;
 case 14:eye={-.22,1.01,.36};target={.25,.66,-1.21};fov=67;break;
 case 15:eye={1.62,1.13,-.13};target={3.54,.875,.26};fov=72;break;
 case 16:eye={2.496,1.122,2.479};target={3.408,.681,2.12};fov=46;break;
 case 17:eye={1.056,.873,.489};target={.317,.443,.148};fov=36;exposure=.56;break;
 case 18:eye={1.51,1.025,-.492};target={.78,.665,-1.19};fov=58;break;
 case 19:eye={-1.53,.894,1.79};target={-2.032,.578,1.28};fov=46;break;
 }
}
void sphereView(int w,int samples,const char*name){
 int h=w/2;
 vector<unsigned char> pixels(3*w*h);
 #pragma omp parallel for schedule(dynamic,2)
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  V c;seed=(1+i+j*w)*3173197103u;
  for(int k=0;k<samples;k++)for(int l=0;l<samples;l++){
   float a=((i+(k+R())/samples)/w-.5)*TAU,b=(.5-(j+(l+R())/samples)/h)*PI;
   V v=shade(eye,{sin(a)*cos(b),sin(b),-cos(a)*cos(b)});
   c=c+V(min(6.f,v.x),min(6.f,v.y),min(6.f,v.z));
  }
  int q=3*(j*w+i);
  for(float x:{c.x,c.y,c.z})pixels[q++]=int(255*powf(film(x*exposure/(samples*samples)),.4545)+.5);
 }
 auto out=fopen(name,"wb");fprintf(out,"P6\n%d %d\n255\n",w,h);fwrite(pixels.data(),1,pixels.size(),out);fclose(out);
}
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116f;int cam=argc>6?atoi(argv[6]):0;
 home::begin();
 room(cam==6);
 if(argc==2||atoi(argv[2])==0){exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 commit();
 if(cam==7)sphereView(atoi(argv[2]),atoi(argv[3]),argv[4]);
 else render(atoi(argv[2]),atoi(argv[3]),argv[4]);
}

#include "engine.h"
#define surfaces indoorSurface
#include "../kitchen/materials.h"
#undef surfaces
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../kitchen/furniture.h"
#include "../kitchen/kitchen.h"
#include "../daylight/green.h"
const M clay(0xb66a48,LINEN);
#include "../day-out-kit/carry.h"
#include "surface.h"
#include "seat.h"
#include "yard.h"
#include "planting.h"
#include "camera.h"
#include "lens.h"
#include "lightcheck.h"
#include "clear.h"
float t,speech,fc;
int shot;
float go(float a,float b){return smooth(sat((fc-a)/(b-a)));}
float bump(float a,float b){return gauss((fc-a)/b);}
#include "portrait.cpp"
#ifdef CLOSEUPS
#include "closeups/props.h"
#include "closeups/action.cpp"
#include "closeups/camera.cpp"
#else
#include "props.h"
#include "action.cpp"
#include "camera.cpp"
#endif
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=2;stepSize=.198;sun=V(-.67,1,.8).unit();
 home::begin();seed=7023;
 yard::paving();yard::bench();yard::architecture();
 seed=1671;yard::trees();seed=22183;yard::garden();
 seed=7881;yard::dress(1);
 FILE*fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 1;fclose(fp);
 float env[528]={};fp=fopen("../speech","rb");if(fp){fread(env,4,528,fp);fclose(fp);}
 size_t base[3];for(int k=0;k<3;k++)base[k]=sets[k].tri.size();
 cached_room::first=cached_room::after=cached_room::roomEnd=base[0];
 for(int j=2;j<argc;j++){
  int id=atoi(argv[j]);fc=id*.5f;shot=id/2;t=fc/12.f;speech=env[id];seed=1731;F=Frame{};
  for(int k=0;k<3;k++){sets[k].tri.resize(base[k]);sets[k].mat.resize(base[k]);}
  action();lens();commit();renderFrame(id,atoi(argv[1]));
  if(j==2||j%20==0)fprintf(stderr,"frame %d %.3f\n",id,omp_get_wtime());
 }
 cached_room::closeScene();
}

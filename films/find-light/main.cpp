#include "engine.h"
#include "../../lab/sunroom-detail/materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "../../lab/sunroom-detail/furniture.h"
#include "../../lab/sunroom-detail/room.h"
float t;
float phase(float a,float b){float u=sat((t-a)/(b-a));return u*u*(3-2*u);}
V lamp,axis,cell,speaker;
float flash;
#include "props.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;stepSize=.116;flags=16;
 auto file=fopen("volume.bin","rb");if(!file||fread(probes,1,sizeof probes,file)!=sizeof probes)return 1;fclose(file);
 seed=1731;home::begin();room(false);
 size_t counts[3];for(int k=0;k<3;k++)counts[k]=sets[k].tri.size();
 for(int j=1;j<argc;j++){
  int i=atoi(argv[j]); t=i/12.f;
  for(int k=0;k<3;k++){sets[k].tri.resize(counts[k]);sets[k].mat.resize(counts[k]);}
  F=Frame{};devices();camera();commit();resolve(i,270);rtcReleaseScene(world);
 }
}

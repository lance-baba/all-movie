#include "engine.h"
#include <array>
#include <chrono>
#include <cstring>
#include "grid.h"
#include "../basalt/stone.h"
#include "../understory/relief.h"
#include "../understory/ecology.h"
#include "../understory/bank.h"
#include "../understory/grove.h"
#include "../understory/moss.h"

enum RailSurface{PLATFORM=37,CROWN,WEB,SLEEPER,GRIT,WOODZ,WOODX,WOODY,OXIDE,PLASTER,CREOSOTE,FIR,CRAG,CLAY,TURF,PAINTED,ROOF,WICK,BULB,NEEDLE};
const M black(0x292728,OXIDE),timber(0x674635,WOODY),wainscot(0x32534d,PAINTED),chalk(0xd2c6a9,PLASTER);
#include "way.h"
#include "station.h"
#include "hills.h"
#include "camera.h"
#include "finish.h"
#include "mountain.h"
V orbit(V){return {};}
void surfaces(int &k,V &c,V &n,V p){if(k==riser||k==pebble)k=ROCK;}
int main(int argc,char** argv){
 if(argc<2||atoi(argv[1])!=6)return 2;
 scene=6;seed=31415;stepSize=.375f;
 initNoise();sun=V(.711,.51,-.83).unit();
 directSun={4.21,3.23,2.17};
 auto load=fopen("../letters","rb");if(!load||fread(textMap,1024*256,18,load)!=18)return 3;fclose(load);
 way();building();valley();
 if(argc==2){exportMesh();return 0;}
 commit();
 FILE *fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 3;fclose(fp);
 if(!atoi(argv[2])){bake(atoi(argv[3]));return 0;}
 loadField();
 int w,n,c;char file[120];
 while(scanf("%d %d %d %d %119s",&w,&n,&c,&flags,file)==5){
  frame(c);
  fprintf(stderr,"%s %d %d %d %d\n",file,w,n,c,flags);
  expose(w,n,file);
 }
}

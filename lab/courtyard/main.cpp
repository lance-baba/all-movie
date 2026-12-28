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
int main(int argc,char**argv){
 if(argc<2 || (argc>2&&argc<6))return 2;
 scene=2;stepSize=.198;sun=V(-.67,1,.8).unit();
 int cam=argc>6?atoi(argv[6]):0;
 int take=getenv("TAKE")?atoi(getenv("TAKE")):0;
 home::begin();seed=7023;
 yard::paving();yard::bench();yard::architecture();
 seed=1671;yard::trees();seed=22183;yard::garden();
 seed=7881;yard::dress(take);
 if(cam==97){scout();return 0;}
 if(cam==99)return inspect(take);
 if(argc==2||atoi(argv[2])==0){
  fprintf(stderr,"slots %zu, geometry %zu + %zu\n",home::bindings.size(),sets[0].tri.size(),sets[1].tri.size());
  exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 1;fclose(fp);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

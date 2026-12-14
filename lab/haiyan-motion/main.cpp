#include "engine.h"
#include <array>
#include <chrono>
#include "../understory/field.h"
#include "diffuse.inc"
int setID;
float aperture;
#include "../../lib/v10rc/materials.h"
#include "../../lib/v10rc/assets.h"
#include "../../lib/v10rc/rig.h"
#include "../../lib/v10rc/coach/grand.h"
#include "../../lib/v10rc/coach/facade.h"
#include "../haiyan/materials.h"
#include "camera.cpp"
#include "hull.inc"
#include "house.inc"
#include "bay.inc"
#include "resolve.cpp"
#include "shade.inc"
#include "capture.inc"
int main(int argc,char**argv){
 if(argc!=2&&argc!=8)return 1;
 setID=atoi(argv[1]);if(setID!=5)return 2;
 scene=3;seed=4817;initNoise();sun=V(-.374593765f,-.915673614f,-.145675346f);stepSize=.63;
 float u=argc==2?0:atof(argv[7]);
 clockPose(u*71/24);
 shell();gantries();house();endHull=sets[0].tri.size();sway();bay();
 if(endHull!=173592||rampStart>=rampEnd)return 7;
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);tracking();
 auto load=[](const char*name,void*data,size_t count){
  FILE*f=fopen(name,"rb");if(!f||fread(data,1,count,f)!=count)exit(4);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();double t=omp_get_wtime();
 expose(atoi(argv[2]),atoi(argv[3]),argv[4]);
 fprintf(stderr,"frame %.4f ramp %.6f rendered %.2fs\n",u*71,theta,omp_get_wtime()-t);
}

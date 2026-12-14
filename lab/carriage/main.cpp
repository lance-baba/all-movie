#include "engine.h"
#include <array>
#include <chrono>
#include "../understory/field.h"
#include "diffuse.inc"
int setID;
float aperture;
#include "../../lib/v10rc/materials.h"
#include "../../lib/v10rc/assets.h"
#include "scene.h"
#include "../../lib/v10rc/coach/camera.h"
#include "../../lib/v10rc/coach/probe.h"
int main(int argc,char**argv){
 setID=atoi(argv[1]);scene=3;seed=4817;initNoise();layout();
 if(argc==3){diagnose();return 0;}
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);if(argc>7)shutterTime=atof(argv[7]);camera(atoi(argv[6]));
 auto load=[](const char*name,void*data,size_t count){
 FILE*f=fopen(name,"rb");if(!f||fread(data,1,count,f)!=count)exit(4);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();double t=omp_get_wtime();
 expose(atoi(argv[2]),atoi(argv[3]),argv[4]);fprintf(stderr,"%s %.2fs\n",argv[4],omp_get_wtime()-t);
}

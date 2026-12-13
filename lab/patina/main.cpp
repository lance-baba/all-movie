#include "engine.h"
#include "green.h"
#include "tower.h"
#include "park.h"
#include "lane.h"
#include "finish.h"
#include "fittings.h"
#include "factory.h"
#include "port.h"
#include "street.h"
int main(int argc,char**argv){
 if(argc<2)return 2;
 scene=atoi(argv[1]);seed=1071+scene;
 stepSize=scene==3?.212:scene==4?.089:.362;
 if(scene==3)factory();else if(scene==4)port();else street();
 if(argc==2){exportMesh();return 0;}
 if(argc<6)return 2;
 flags=atoi(argv[5]);
 if(argc>6){eye.x+=atof(argv[6]);eye.y+=.28;}
 auto load=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();double t=omp_get_wtime();
 render(atoi(argv[2]),atoi(argv[3]),argv[4]);fprintf(stderr,"%.1fs\n",omp_get_wtime()-t);
}

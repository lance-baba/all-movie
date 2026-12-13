#include "engine.h"
#include "interior.h"
#include "talent.h"
#include "insert.h"
int main(int argc,char**argv){
 if(argc<2)return 2;
 scene=3;seed=1731;stepSize=.112f;
 bool closeup=atoi(argv[1])==5;
 room(!closeup);
 if(closeup)insertShot();
 else if(!getenv("EMPTY_ROOM"))groom();
 if(argc==2){exportMesh();return 0;}
 if(argc<6)return 2;
 flags=atoi(argv[5]);
 if(argc>6){eye.x+=atof(argv[6]);eye.y+=.18;}
 if(getenv("DETAIL")){eye=V(.61,1.28,.78);target=V(.944,.96,-1.25);fov=38;}
 if(getenv("VERTICAL")){eye=V(-.191,1.194,1.537);target=V(.007,1.05,.391);fov=64;}
 auto load=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();double t=omp_get_wtime();
 render(atoi(argv[2]),atoi(argv[3]),argv[4]);fprintf(stderr,"%.1fs\n",omp_get_wtime()-t);
}

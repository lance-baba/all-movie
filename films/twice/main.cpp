#define main still_capture
#include "../../lab/twice/main.cpp"
#undef main
#include <fstream>
#include "../../lab/fogbell/geometry.h"
#include "camera.cpp"
#include "resolve.cpp"
void load(const char*name,void*data,size_t count){
 FILE*f=fopen(name,"rb");if(!f||fread(data,1,count,f)!=count)exit(4);fclose(f);
}
int main(int argc,char**argv){
 if(argc<2)return 2;
 setID=atoi(argv[1]);scene=3;seed=4817;initNoise();layout();
 if(setID!=1){setenv("FOGBELL_MESH",setID==2?"../base/street/mesh.bin":"../base/gap/mesh.bin",1);loadBakedFaces();}
 if(argc==2){exportMesh();return 0;}
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();
 shot=atoi(argv[2]);W=atoi(argv[3]);H=W/2;flags=atoi(argv[7]);choose(shot);
 if(atoi(argv[5])<0){expose(W,atoi(argv[4]),argv[8]);return 0;}
 sequence(atoi(argv[4]),atoi(argv[5]),atoi(argv[6]));
}

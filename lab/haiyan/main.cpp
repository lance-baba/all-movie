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
#include "camera.h"
void diagnose(){
 commit();
 float worst=0;
 for(auto a:rivetSeats){
  Hit h;
  // Cast inwards from the outside. A centre ray would
  // intercept the pin itself. Offset by 2 cm, outside the 13 mm shaft.
  V bias=a.axis.cross(Y)*.02f;
  if(!h.find(a.position+bias+a.axis*.031f,-a.axis,.049f)||h.mat.k!=IRONPLATE)exit(20);
  worst=max(worst,abs(h.t-.031f));
  if(worst>.001f){fprintf(stderr,"seat %f %f %f t %f\n",a.position.x,a.position.y,a.position.z,h.t);exit(21);}
 }
 for(int i=-5;i<=5;i++)for(int j=0;j<15;j++){
  if(blocked({i*.25,.15+j*.25,.16},-Z,31))exit(23);
 }
 if(setID>=5 && rivetSeats.size()!=168)exit(22);
 printf("{\"triangles\":%zu,\"lane_rays\":165,\"checked_rivets\":%zu,\"maximum_seat_error_mm\":%.5f}",sets[0].tri.size(),rivetSeats.size(),worst*1000);
}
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

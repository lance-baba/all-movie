#include "engine.h"
#include <array>
#include <chrono>
#include <cstring>
#include "grid.h"
#include "tower.h"
#include "coast.h"
V orbit(V d){return {};}
void surfaces(int&,V&,V&,V){}
void setUp(){
 scene=7;seed=8915;stepSize=.51;initNoise();
 sun=V(.672,.213,-.841).unit();directSun=V(5.68,3.39,1.83);
 FILE *fp=fopen("../letters","rb");
 if(!fp||fread(textMap,1024*256,1,fp)!=1)exit(4);
 fclose(fp);
 lighthouse(false);lighthouse(true);cottage();island();jetty();
}
#include "weather.h"
#include "ocean.h"
#include "marine.h"
#include "optics.h"
#include "camera.h"
#include "shutter.h"
#include "geometry.h"
int main(int argc,char**argv){
 setUp();
 loadBakedFaces();
 if(argc==1){exportMesh();return 0;}
 commit();
 auto f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)exit(4);fclose(f);
 if(atoi(argv[1])==0){bake(atoi(argv[2]));return 0;}
 loadField();
 run(argc,argv);
}

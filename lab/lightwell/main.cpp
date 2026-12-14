#include "engine.h"
#include <array>
#include <chrono>
#include <cstring>
#include "../understory/field.h"
#include "../basalt/stone.h"
#include "../understory/relief.h"
#include "../understory/rhizome.h"
#include "../understory/ecology.h"
#include "../understory/bank.h"
#include "../understory/grove.h"
#include "../understory/moss.h"
#include "../understory/court.h"
#include "../understory/optics.h"
#include "roof.h"
V orbit(V){return {};}
void surfaces(int &k,V&c,V&n,V p){if(k==masonry||k==paving||k==velvet)k=ROCK;if(k==roots)k=BARK;if(k==amber||k==herb)k=LEAF;}
int main(int argc,char** argv){
 if(argc<2||atoi(argv[1])!=5)return 2;
 scene=5;seed=71071;stepSize=.371f;
 initNoise();setup();
 if(argc==2){exportMesh();return 0;}
 if(argc<4)return 2;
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

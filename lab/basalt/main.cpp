#include "engine.h"
#include <array>
#include <chrono>
#include <cstring>
#include "field.h"
#include "stone.h"
#include "grove.h"
#include "court.h"
#include "light.h"
V orbit(V){return {};}
void surfaces(int &k,V&c,V&n,V p){if(k==masonry||k==paving||k==velvet)k=ROCK;if(k==roots)k=BARK;if(k==amber||k==herb)k=LEAF;}
int main(int argc,char** argv){
 if((argc!=2&&argc!=6&&argc!=7)||atoi(argv[1])!=5)return 2;
 scene=5;seed=71071;stepSize=.371f;
 initNoise();
 setup();
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);
 if(argc>6)view(atoi(argv[6]));
 commit();
 FILE *fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 3;fclose(fp);
 if(!atoi(argv[2])){bake(atoi(argv[3]));return 0;}
 if(flags&64)render(atoi(argv[2]),atoi(argv[3]),argv[4]);
 else {loadField();expose(atoi(argv[2]),atoi(argv[3]),argv[4]);}
 return 0;
}

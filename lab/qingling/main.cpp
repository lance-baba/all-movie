#define main still_main
#include "../summit/main.cpp"
#undef main
#include "actions.inc"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 if(argc<7)return 2;
 shotID=atoi(argv[1]);int begin=atoi(argv[2]),end=atoi(argv[3]),count=atoi(argv[4]),width=atoi(argv[5]);
 const int bits=atoi(argv[6]);int stride=argc>7?atoi(argv[7]):1;
 scene=6;seed=31415;stepSize=.375f;
 initNoise();sun=V(.711,.51,-.83).unit();directSun={4.21,3.23,2.17};
 auto load=fopen("../letters","rb");if(!load||fread(textMap,1024*256,18,load)!=18)return 3;fclose(load);
 way();building();valley();addMovement(!(bits&1024));commit();attach();
 FILE *fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 3;fclose(fp);
 loadField();flags=bits;
 atlas();
 render(begin,end,count,width,stride);
}

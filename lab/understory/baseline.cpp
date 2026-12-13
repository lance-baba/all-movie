// Separate build using the untouched previous sources plus camera positions.
#define main reference_entry
#include "../basalt/main.cpp"
#undef main
#include "optics.h"
int main(int argc,char** argv){
 if(argc<3)return reference_entry(argc,argv);
 scene=5;seed=71071;stepSize=.371f;initNoise();setup();commit();
 FILE *fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 3;fclose(fp);
 if(!atoi(argv[2])){bake(atoi(argv[3]));return 0;}
 flags=0;loadField();
 for(int i=4;i<argc;i++){
  int n=atoi(argv[i]);frame(n);
  fprintf(stderr,"Previous %d\n",n);
  expose(atoi(argv[2]),atoi(argv[3]),("before"+to_string(n)+".ppm").c_str());
 }
}

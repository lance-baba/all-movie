#define main originalStudy
#include "../../patina/main.cpp"
#undef main
#include "path.h"
int main(int argc,char**argv){
 if(argc!=2)return 2;
 scene=atoi(argv[1]);seed=1071+scene;
 stepSize=scene==3?.212:scene==4?.089:.362;
 if(scene==3)factory();else if(scene==4)port();else street();
 home=eye;
 auto load=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 load("../letters",textMap,sizeof textMap);load("volume.bin",probes,sizeof probes);
 commit();
 V aim=target;
 for(int t:{8,52}){
  target=aim;Rig c=camera(t);eye=c.o;target=eye+c.f*6;
  char file[50];sprintf(file,"ref%d.ppm",t);
  render(2560,3,file);
 }
}

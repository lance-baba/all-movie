#include "engine.h"
#include "interior.h"
#include "talent.h"
#include "insert.h"
float t,speech;
float ramp(float a,float b){return smooth(sat((t-a)/(b-a)));}
float span(float a,float b,float c,float d){return ramp(a,b)-ramp(c,d);}
float beat(float a,float width){return gauss((t-a)/width);}
#include "portrait.cpp"
#include "action.cpp"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;stepSize=.112f;seed=1731;
 if(argc==1){room(false);exportMesh();return 0;}
 auto readBytes=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 readBytes("../letters",textMap,sizeof textMap);readBytes("volume.bin",probes,sizeof probes);
 float voice[624];readBytes("../speech",voice,sizeof voice);
 int w=atoi(argv[1]);
 for(int j=2;j<argc;j++){
  int i=atoi(argv[j]);t=i/24.f;speech=voice[i];double start=omp_get_wtime();
  seed=1731;F=Frame{};
  for(auto &s:sets){s.tri.clear();s.mat.clear();}
  room(false);family();camera();
  commit();resolve(i,w);rtcReleaseScene(world);
  if(watchshot()){
    F=Frame{};for(auto &s:sets){s.tri.clear();s.mat.clear();}
    seed=1731;room(false);macro();commit();resolve(i,w,true);rtcReleaseScene(world);
  }
  fprintf(stderr,"frame %d %.2f s\n",i,omp_get_wtime()-start);
 }
}

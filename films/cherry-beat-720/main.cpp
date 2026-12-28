#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
float t,speech;
float frame;
float S(float,float);float bump(float,float);
float ramp(float a,float b){return smooth(sat((t-a)/(b-a)));}
float beat(float a,float b){return gauss((t-a)/b);}
#include "performance.h"
#include "motion.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116;home::begin();state=2;
 auto read=[](const char*path,void*d,size_t n){auto f=fopen(path,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 read("../letters",textMap,sizeof textMap);read("volume.bin",probes,sizeof probes);
 float voices[480];read("../mouth",voices,sizeof voices);
 kitchen();
 auto numMaterials=home::bindings.size();size_t count[3];for(int i=0;i<3;i++)count[i]=sets[i].tri.size();
 for(int j=1;j<argc;j++){
  int index=atoi(argv[j]);frame=index*.5f;t=index/24.f;seed=1731;F=Frame{};speech=voices[index];
  for(int i=0;i<3;i++){sets[i].tri.resize(count[i]);sets[i].mat.resize(count[i]);}
  home::bindings.resize(numMaterials);camera();commit();resolve(index,720);rtcReleaseScene(world);
 }
}

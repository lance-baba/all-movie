#include "engine.h"
#define surfaces roomSurface
#include "materials.h"
#undef surfaces
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
float t,speech;
int frame;
float ramp(float a,float b){return smooth(sat((t-a)/(b-a)));}
float beat(float a,float b){return gauss((t-a)/b);}
#include "portrait.cpp"
#include "motion.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116;home::begin();state=0;
 auto read=[](const char*path,void*d,size_t n){auto f=fopen(path,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 read("../letters",textMap,sizeof textMap);read("volume.bin",probes,sizeof probes);
 float voices[528];read("../mouth",voices,sizeof voices);
 kitchen();
 // Clear the lidded pot off the cold cooktop.
 auto &s=sets[0];size_t keep=0;
 for(size_t j=0;j<s.tri.size();j++){
  Face f=s.tri[j];V p=(f.a+f.b+f.c)/3;
  if(abs(p.x+.175)<.19&&abs(p.z+1.54)<.147&&p.y>.9221&&p.y<1.115)continue;
  s.tri[keep]=f;s.mat[keep++]=s.mat[j];
 }
 s.tri.resize(keep);s.mat.resize(keep);
 size_t count[3];for(int i=0;i<3;i++)count[i]=sets[i].tri.size();
 for(int j=1;j<argc;j++){
  frame=atoi(argv[j]);t=frame/24.f;seed=1731;F=Frame{};speech=voices[frame];
  for(int i=0;i<3;i++){sets[i].tri.resize(count[i]);sets[i].mat.resize(count[i]);}
  stage();camera();commit();resolve(frame,720);rtcReleaseScene(world);
 }
}

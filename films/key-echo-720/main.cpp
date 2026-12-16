#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "room.h"
#include "reach.h"
float t,speech;
float ramp(float a,float b){return smooth(sat((t-a)/(b-a)));}
float span(float a,float b,float c,float d){return ramp(a,b)-ramp(c,d);}
float beat(float a,float width){return gauss((t-a)/width);}

#include "../../lib/home/linen.h"
#include "portrait.cpp"
#include "body.h"
#include "props.h"
#include "action.cpp"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;stepSize=.116f;seed=1731;
 auto readBytes=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 readBytes("../letters",textMap,sizeof textMap);readBytes("volume.bin",probes,sizeof probes);
 float voice[360];readBytes("../speech",voice,sizeof voice);
 home::begin();room(false);isolateCushion();
 size_t count[3];for(int k=0;k<3;k++)count[k]=sets[k].tri.size();
 for(int j=1;j<argc;j++){
  int i=atoi(argv[j]);t=i/24.f;seed=1731;F=Frame{};
  for(int k=0;k<3;k++){sets[k].tri.resize(count[k]);sets[k].mat.resize(count[k]);}
  sofa();if(i>=60)pose({-.44,0,.49},.095,0);
  if(i>=60&&i<126)phone();
  if(i>=126)person(false,(i>=218&&i<260)||i>=316?voice[i]:0);
  if(i>=182&&i<218||i>=316)person(true,i<218?voice[i]:0);
  camera();commit();resolve(i,720);rtcReleaseScene(world);
 }
}

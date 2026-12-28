#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "room.h"
#include "talent.h"
#include "insert.h"
float t,speech,clockTime;
float ramp(float a,float b){return smooth(sat((t-a)/(b-a)));}
float span(float a,float b,float c,float d){return ramp(a,b)-ramp(c,d);}
float beat(float a,float width){return gauss((t-a)/width);}
float cue(float a,float b){return smooth(sat((clockTime-a)/(b-a)));}
bool embrace(){return clockTime>=236/12.f&&clockTime<23;}
#include "portrait.cpp"
#include "hold.h"
#include "action.cpp"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;stepSize=.116f;seed=1731;
 auto readBytes=[](const char*path,void* data,size_t n){
  FILE*f=fopen(path,"rb");if(!f||fread(data,1,n,f)!=n)exit(3);fclose(f);};
 readBytes("../letters",textMap,sizeof textMap);readBytes("volume.bin",probes,sizeof probes);
 float voice[312];readBytes("../speech",voice,sizeof voice);
 home::begin();room(false);
 // Small paper cut-out attached to the entry door.
 auto orig=pose({3.595,1.465,-.916},-PI/2,0);
 ring({},X,Y,.154,.005,ruby,64);ring({},X,Y,.168,.0025,ruby,64);
 label(19,Z*.004,.221,.229,ruby);F=orig;
 size_t base[3];for(int k=0;k<3;k++)base[k]=sets[k].tri.size();
 cached_room::first=cached_room::after=cached_room::roomEnd=base[0];
 int w=atoi(argv[1]);
 for(int j=2;j<argc;j++){
  int i=atoi(argv[j]);clockTime=i/12.f;
  t=clockTime<7?clockTime:max(6.99f,clockTime-2);
  if(i>=210)t=16.48+(i-210)*(1.352/12.);
  if(i>=222)t=17.84+min(11,i-222)*(1.15/11.);
  if(i>=236)t=18.9+.023*(clockTime-19.5);
  if(i>=276)t=19+(i-276)/12.f;
  speech=voice[i];seed=1731;F=Frame{};
  for(int k=0;k<3;k++){sets[k].tri.resize(base[k]);sets[k].mat.resize(base[k]);}
  action();camera();
  // Compose shot coordinates with room coordinates only after deforming the rig.
  F=Frame{};
  if(i>=276)pose({2.42,0,.48},-1.79,0);
  else pose({2.31,0,-.31},-PI/2,0);
  for(int k=0;k<3;k++)for(size_t j=base[k];j<sets[k].tri.size();j++){
   auto &v=sets[k].tri[j];v={F.pt(v.a),F.pt(v.b),F.pt(v.c)};
  }
  eye=F.pt(eye);target=F.pt(target);
  commit();resolve(i,w);
 }
 cached_room::closeScene();
}

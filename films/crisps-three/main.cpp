bool night=false,lounge=false;float tv=1;
#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
#include "room.h"
float now,t,voice[2],syllable[2],focusDist,iris;
int frame;
float S(float a,float b){return smooth(sat((t-a)/(b-a)));}
float span(float a,float b,float d=.32){return S(a-d,a)-S(b,b+d);}
float beat(float time,float len){return gauss((t-time)/len);}
float pulse(float period,float shift){return sinf(t*TAU/period+shift);}
float ease(float a,float b){float x=sat((t-a)/(b-a));return x*x*x*(10+x*(6*x-15));}
const M knit(0x144b57,WOOL),band(0x153442,WOOL),cinnamon(0xc55431,WOOL),golden(0xf5aa23,ENAMEL),dark(0x202935),blue(0x086579,ENAMEL),sea(0x109589,ENAMEL),berry(0xb4361e,ENAMEL),coal(0x302735,PLAIN),lapis(0x25384b,ENAMEL),silver(0xc5cbd0,METAL),flour(0xffe7b4);
const V origin(0,.934,.09);
#include "poses.h"
#include "timing.h"
#include "portrait.h"
#include "props.h"
#include "people.h"
#include "seating.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116;home::begin();state=2;
 auto read=[](const char* file,void*d,size_t n){FILE* f=fopen(file,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 mark(atoi(argv[1]));read(lounge?"lounge.bin":"volume.bin",probes,sizeof probes);
 float voices[2700][4];read("mouth",voices,sizeof voices);
 if(lounge)room(false);else {kitchen();place(origin);counter();F=Frame{};}
 if(lounge)extractSofa();auto nm=home::bindings.size();
 commit();for(int k=0;k<3;k++)swap(permanent[k],sets[k]);
 int w=getenv("WIDTH")?atoi(getenv("WIDTH")):640;
 for(int j=1;j<argc;j++){
  frame=atoi(argv[j]);if(frame<0||frame>=2700)return 2;
  mark(frame);seed=93213;
  for(int m=0;m<2;m++){voice[m]=voices[frame][m];syllable[m]=voices[frame][2+m];}
  for(int k=0;k<3;k++){sets[k].tri.clear();sets[k].mat.clear();}
  home::bindings.resize(nm);F=Frame{};block(0);block(1);camera();
  if(getenv("ONLY_HANDS")){cast();continue;}
  if(lounge)cushionMotion();evidence();F=Frame{};cast();
  commit();
  checkRoute(frame);
  if(!getenv("CHECK"))resolve(frame,w);
 }
 rtcReleaseScene(world);
}

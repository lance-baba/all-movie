bool lobby=false, afternoon=false,night=false;
#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "room.h"
#include "set.h"
#include <cstring>
#include "poses.h"
float now,t,u,voice[3],syllable[3],focusDist,iris;
int frame;
float S(float a,float b){return smooth(sat((t-a)/(b-a)));}
float beat(float q,float len){return gauss((t-q)/len);}
float pulse(float period,float shift){return sinf(t*TAU/period+shift);}
float accent(float a,float d){return beat(a,d);}
float span(float a,float b,float d=.32){return S(a-d,a)-S(b,b+d);}
float hold(float a,float b,float c,float d){return S(a,b)-S(c,d);}
struct Shot{int start,end;const char*name;};
#include "board.h"
Shot shot;
bool cue(const char*name){return !strcmp(name,shot.name);}
int role;
struct Actor{V p;float turn,look,down,lean,roll,smirk;};
Actor actors[3];
float reaction(){return role==0?.85*beat(16.94,.29)+.98*beat(22.42,.29)+.79*beat(28.31,.37)+.62*beat(42.24,.25)+.59*beat(49.43,.27):.46*beat(15.96,.25)+.77*beat(54,.3)+.33*beat(35.84,.34);}
const M knit(0x125264,WOOL),band(0x143843,WOOL),cinnamon(0xd45635,WOOL),golden(0xe9a536,WOOL),dark(0x172533),blue(0x117288),sea(0x169f94),silver(0xc5cbd0,METAL);
#include "faces.h"
#include "acting.h"
#include "production.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 if(argc<2)return 1;
 scene=3;seed=1731;stepSize=.116;home::begin();lobby=atoi(argv[1])>=599;
 auto read=[](const char* file,void*d,size_t n){FILE* f=fopen(file,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 read(lobby?"lift.bin":"sunroom.bin",probes,sizeof probes);
 float voices[720][6];read("mouth",voices,sizeof voices);
 if(lobby)hall();else room(false);
 auto nm=home::bindings.size();
 commit();for(int k=0;k<3;k++)swap(permanent[k],sets[k]);
 int w=getenv("WIDTH")?atoi(getenv("WIDTH")):270;
 for(int j=1;j<argc;j++){
  frame=atoi(argv[j]);if(frame<0||frame>=720||lobby!=(frame>=599))return 2;
  now=t=frame/12.f;afternoon=frame>=248;
  for(auto a:shots)if(frame>=a.start&&frame<=a.end){shot=a;break;}
  u=smooth((frame-shot.start)/float(shot.end-shot.start));seed=93213;
  for(int m=0;m<3;m++){voice[m]=voices[frame][m];syllable[m]=voices[frame][m+3];}
  for(int k=0;k<3;k++){sets[k].tri.clear();sets[k].mat.clear();}
  home::bindings.resize(nm);F=Frame{};play();camera();
  commit();resolve(frame,w);
 }
 rtcReleaseScene(world);
}

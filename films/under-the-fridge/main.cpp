#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
const V floorOrigin(2.313f,0,-1.206f);
float t,speech,focusDist,iris;
float q5(float u){u=sat(u);return u*u*u*(10+u*(-15+6*u));}
float S(float a,float b){return q5((t-a)/(b-a));}
float H(float a,float b){return smooth(sat((t-a)/(b-a)));}
float B(float a,float w){return gauss((t-a)/w);}
const M knit(0x1a4552,WOOL),rib(0x112e38,WOOL),ochre(0xf7a631,ENAMEL),teal(0x087f80,ENAMEL),redPaint(0xcd3d21,ENAMEL);
#include "things.h"
#include "cat.h"
#include "actor.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116;home::begin();state=2;
 auto read=[](const char* file,void*d,size_t n){FILE* f=fopen(file,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 read("volume.bin",probes,sizeof probes);
 float voices[1080];read("mouth",voices,sizeof voices);
 kitchen();
 liftBase();
 place(floorOrigin);baseDetail();lost();repair();
 auto nm=home::bindings.size();size_t counts[3];for(int i=0;i<3;i++)counts[i]=sets[i].tri.size();
 int w=getenv("WIDTH")?atoi(getenv("WIDTH")):960;
 for(int j=1;j<argc;j++){
  int i=atoi(argv[j]);if(i<0||i>=1080)return 2;
  t=i/24.f;speech=voices[i];seed=3419;
  for(int k=0;k<3;k++){sets[k].tri.resize(counts[k]);sets[k].mat.resize(counts[k]);}
  home::bindings.resize(nm);F=Frame{};place(floorOrigin);camera();
  perform();commit();resolve(i,w);rtcReleaseScene(world);
 }
}

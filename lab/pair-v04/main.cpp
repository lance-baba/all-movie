#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
int frame;
float focusDist,iris;
const V origin(0,.934,.09);
M nail(0xf7b49e,SKIN),knit(0x125866,WOOL),band(0x164052,WOOL),peel(0xd32625,ENAMEL),fruit(0xffeab3),teal(0x138a89,ENAMEL);
#include "camera.cpp"
#include "stage.h"
#include "resolve.cpp"
#include "../../lib/hand_contact/surface.h"
#include "bottle.h"
struct Pair {Track left,right;V ctrl,meta;};
#include "tool.h"
void demo(const Pair &p){
 int k=p.meta.x;
 tool(p,k);
 {
  auto prev=F;F=Frame{};place(origin,-X,Y,-Z);
  if(k==3){body(p.left.shoulder-X*181,0,true,.11);body(p.right.shoulder+X*181,1,true,.11);}
  else body((p.left.shoulder+p.right.shoulder)*.5,k==2,false,k==2?.08+.002*(423-p.left.shoulder.y):.105);
  F=prev;
 }
 for(int side=0;side<2;side++){
  const Track &h=side?p.right:p.left;
  knit=(k==2||(k==3&&side))?spice:ink;band=knit;
  hm::Field f(h,1,1.83f);
  f.prop.h=side?18.5f:72.f;
  f.prop.r=side?30.f:38.f;
  if(k==1){f.prop.h=side?60:80;f.prop.r=side?20:38;}
  if(k==2){f.prop.h=72;f.prop.r=38;}
  if(k==3){f.prop.h=122;f.prop.r=38;}
  f.anatomy();f.emit();hm::sleeve(h);hm::nails(h,f.prop);
  fprintf(stderr,"GRIP %d %d %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f\n",frame,side,
          f.worst,f.adjust,f.floor,f.at[0],f.at[1],f.at[2],f.at[3],f.at[4]);
 }
}
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116;home::begin();state=2;
 auto read=[](const char* file,void*d,size_t n){FILE* f=fopen(file,"rb");if(!f||fread(d,1,n,f)!=n)exit(4);fclose(f);};
 read("volume.bin",probes,sizeof probes);
 Pair track[672];read("track.bin",track,sizeof track);
 kitchen();place(origin,-X,Y,-Z);
 box(-Y*.029,{1.667,.058,.42},M(0xbc8757,OAK));
 for(int i=-2;i<=2;i++)box({0,.0001,.081*i},{1.65,.00017,.00041},M(0x8a5534));
 auto q=place({-.511,0,-.08});
 home::lathe({{0,.002},{.078,0},{.119,.019},{.119,.024},{.071,.01},{0,.01}},milk,64);
 ring(Y*.023,X,Z,.118,.0013,gilt,68);
 for(int k=0;k<3;k++){
  V c(.046*(k-1),.048,k==1?-.046:.018);
  oval(c,V(.037,.035,.037),k?peel:sage,38);
  pipe(c+Y*.032,c+Y*.047+X*.004,.0016,walnut);
  oval(c+Y*.04+X*.012,{.014,.002,.006},M(0x5e8322),16);
 }
 F=q;F=Frame{};
 auto nm=home::bindings.size();
 commit();for(int k=0;k<3;k++)swap(permanent[k],sets[k]);
 int w=getenv("WIDTH")?atoi(getenv("WIDTH")):640;
 for(int j=1;j<argc;j++){
  frame=atoi(argv[j]);if(frame<0||frame>=672)return 2;
  t=track[frame].meta.y;seed=93213;
  for(int k=0;k<3;k++){sets[k].tri.clear();sets[k].mat.clear();}
  home::bindings.resize(nm);F=Frame{};camera();
  place(origin,-X*.001,Y*.001,-Z*.001);demo(track[frame]);F=Frame{};
  commit();if(!getenv("MEASURE"))resolve(frame,w);
 }
 rtcReleaseScene(world);
}

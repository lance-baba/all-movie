#include "engine.h"
#define surfaces inherited
#include "../kitchen/materials.h"
#undef surfaces
#include "bevel.h"
using suv::soft;
M ink(0x162f46),mint(0x248886),red(0xdc4636),paper(0xfff4da),gold(0xefaa36),birch(0xe4ac70,WOOD);
const M wheat(0xd69e64,19),navy(0x224871,WOOL),teal(0x12584f,LINEN),lemon(0xfac04b,WOOL);
int loc,beat,stageId;
void surfaces(int& k,V& c,V& n,V p){
 if(k==18||k==19){
  if(stageId>=6){
   float b=N(523*p.x+218*p.z,470*p.y+457*p.z),t=fb(p.x*8+p.z*17,p.y*16+p.z*12);
   c=c*(.77+.27*t+.19*b+(k==19?.022*sin(p.x*1328):0));
   n=(n+V(.075,0,.032)*(b-.5)).unit(); k=PLAIN;
  }else{
   float u=p.x+.28*p.z,v=p.z+.11*sin(u*2)+.075*sin(5*u+1.4*p.z);
   float h=N(216*p.x,216*p.z),w=sin(v*46+fb(u,v)*8);
   c=c*(.82+.16*fb(u,v)+.21*h+(k==18?.055*w:0));
   n=(n+V(.06*(h-.5),0,k==18?.105*w:.012*w)).unit();k=PLAIN;
  }
 }else inherited(k,c,n,p);
}
void tag(int id,V p,float w,float h,M m=cream){if(!getenv("CLEAN"))label(id,p,w,h,m);}
void word(int id,V p,float w,float h,M m=paper){tag(24+id,p,w,h,m);}
#include "pupils.h"
#include "town.h"
#include "away.h"
#include "contact.h"
#include "stock.h"
#include "props.h"
#include "people.h"
#include "shop.h"
#include "camera.h"
#include "corner-cam.h"
#include "lens.h"
#include "items.h"
#include "everyday.h"
#include "trail.h"
#include "neighbors.h"
#include "detail.h"
void setBuild(){
 scene=2;
 if(stageId<6){
  loc=stageId;stepSize=.165;seed=9036;home::begin();
  sun=V(-.75,1,.65).unit();
  if(loc==0)sun=V(-1,.53,-.19).unit();
  if(loc==3)sun=V(-1,.38,-.22).unit();
  if(loc==4)sun=V(-.86,.62,.41).unit();
  switch(loc){case 0:school();break;case 1:mall();break;case 2:sea();break;case 3:dunes();break;case 4:snow();break;case 5:stop();break;}
 }else{
  ink=M(0x102f48);mint=M(0x186955);red=M(0xde4d28);paper=M(0xfff6de);gold=M(0xffac2a);
  loc=stageId-6;beat=loc?2:0;stepSize=.168;seed=8069;home::begin();
  sun=V(-.42,loc?.427f:1.24f,1).unit();street::shop();
 }
}
void addProps(){
 unsigned old=seed;seed=92111+stageId;
 switch(stageId){
 case 0:life::lesson();break;case 1:life::reading();break;case 2:life::beach();break;
 case 3:life::walking();break;case 4:life::lodge();break;case 5:life::commute();break;
 case 6:life::packing();break;case 7:life::market();break;
 }
 seed=old;
}
void actors(){
 if(stageId<6){cast();return;}
 if(beat==0){Frame f=pose({1.164,0,-.534},.28,0);street::porter(1.01,0);F=f;}
 if(beat!=1)street::actor(0);street::actor(1);
}
int main(int argc,char**argv){
 stageId=atoi(argv[1]);int cam=argc>6?atoi(argv[6]):0;
 setBuild();addProps();if(!getenv("EMPTY"))actors();
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);
 if(stageId<6)townCamera(cam);else cornerCamera(cam);
 if(cam==15)focusOnItem();
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 f=fopen("../letters","rb");if(!f||fread(textMap,1,sizeof textMap,f)!=sizeof textMap)return 2;fclose(f);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

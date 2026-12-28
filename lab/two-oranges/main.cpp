#include "engine.h"
#define surfaces inherited
#include "../kitchen/materials.h"
#undef surfaces
#include "bevel.h"
using suv::soft;
const M ink(0x102f48),mint(0x186955),red(0xde4d28),paper(0xfff6de),gold(0xffac2a),birch(0xe4ac70,WOOD),wheat(0xd69e64,19),navy(0x224871,WOOL),teal(0x12584f,LINEN),lemon(0xfac04b,WOOL);
int loc,beat;
void surfaces(int &k,V &c,V &n,V p){
 if(k==19||k==18){
  float b=N(523*p.x+218*p.z,470*p.y+457*p.z),t=fb(p.x*8+p.z*17,p.y*16+p.z*12);
  c=c*(.77+.27*t+.19*b+(k==19?.022*sin(p.x*1328):0));
  n=(n+V(.075,0,.032)*(b-.5)).unit(); k=PLAIN;
 }else inherited(k,c,n,p);
}
void word(int id,V p,float w,float h,M m=paper){if(getenv("CLEAN"))return;label(20+id+(id<10&&getenv("EN")?10:0),p,w,h,m);}
#include "contact.h"
#include "stock.h"
#include "props.h"
#include "people.h"
#include "shop.h"
#include "lens.h"
#include "camera.h"
int main(int argc,char**argv){
 beat=atoi(argv[1]);loc=beat==2||beat==4;int cam=argc>6?atoi(argv[6]):0;
 scene=2;stepSize=.168;seed=8069;home::begin();
 sun=V(-.42,loc?.427f:1.24f,1).unit();
 street::shop();
 if(beat==0){Frame f=pose({1.164,0,-.534},.28,0);street::porter(1.043,0);F=f;}
 if(beat!=1)street::actor(0);street::actor(1);
 if(getenv("FIT"))return 0;
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 f=fopen("../letters","rb");if(!f||fread(textMap,1,sizeof textMap,f)!=sizeof textMap)return 2;fclose(f);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

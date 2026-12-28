#include "engine.h"
#define surfaces interior
#include "../kitchen/materials.h"
#undef surfaces
#include "bevel.h"
using suv::soft;
int loc;
const M ink(0x162f46),mint(0x248886),red(0xdc4636),paper(0xfff4da),gold(0xefaa36),birch(0xe4ac70,WOOD);
void surfaces(int& k,V& c,V& n,V p){
 if(k==18||k==19){
  float u=p.x+.28*p.z,v=p.z+.11*sin(u*2)+.075*sin(5*u+1.4*p.z);
  float h=N(216*p.x,216*p.z);
  float w=sin(v*46+fb(u,v)*8);
  c=c*(.82+.16*fb(u,v)+.21*h+(k==18?.055*w:0));
  n=(n+V(.06*(h-.5),0,k==18?.105*w:.012*w)).unit();k=PLAIN;
 }else interior(k,c,n,p);
}
void tag(int id,V p,float w,float h,M m=cream){label(id+20,p,w,h,m);}
#include "pupils.h"
#include "town.h"
#include "away.h"
#include "camera.h"
#include "lens.h"
int main(int argc,char**argv){
 loc=atoi(argv[1]);int cam=argc>6?atoi(argv[6]):0;
 scene=2;stepSize=.165;seed=9036;home::begin();
 sun=V(-.75,1,.65).unit();
 if(loc==0)sun=V(-1,.53,-.19).unit();
 if(loc==3)sun=V(-1,.38,-.22).unit();
 if(loc==4)sun=V(-.86,.62,.41).unit();
 switch(loc){case 0:school();break; case 1:mall();break;case 2:sea();break;case 3:dunes();break;case 4:snow();break;case 5:stop();break;}
 if(!getenv("EMPTY")) cast();
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 f=fopen("../letters","rb");if(!f||fread(textMap,1,sizeof textMap,f)!=sizeof textMap)return 2;fclose(f);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

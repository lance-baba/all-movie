#include "engine.h"
#define surfaces indoorSurface
#include "../kitchen/materials.h"
#undef surfaces
#include "../parking/form.h"
#include "../parking/car.h"
#include "../parking/cabin.h"
#include "../parking/gate.h"
#define surfaces vehicle
#include "../parking/surface.h"
#undef surfaces
int loc;
using suv::soft;
const M ink(0x162f46),mint(0x248886),red(0xdc4636),paper(0xfff4da),gold(0xefaa36),birch(0xe4ac70,WOOD);
void surfaces(int &k,V &c,V &n,V p){
 if(loc==1 && (k==17||k==28||k==29||k==30)){vehicle(k,c,n,p);return;}
 if(k==18){
  float grain=N(287*p.x+77*p.z,356*p.y+111*p.z);
  c=c*(.83+.152*grain+.164*fb(p.x*3+p.z,p.y*3+p.z));
  n=(n+V(.037,0,.021)*(grain-.5)).unit();k=PLAIN;
 }else indoorSurface(k,c,n,p);
}
#include "visiting.h"
#include "family.h"
#include "harvest.h"
#include "yard.h"
#include "check.h"
#include "camera.h"
#include "lens.h"
int main(int argc,char** argv){
 loc=atoi(argv[1]);int cam=argc>6?atoi(argv[6]):0;
 scene=2;stepSize=.175;seed=4749;home::begin();
 sun=V(-.538,1,.803).unit();
 bool full=!getenv("EMPTY");
 if(cam==99)return match();
 if(!loc)farm::yard(full);else farm::drive(full);
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

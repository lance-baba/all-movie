#include "engine.h"
#define surfaces indoorSurface
#include "../kitchen/materials.h"
#undef surfaces
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../kitchen/furniture.h"
#include "../kitchen/kitchen.h"
#include "../daylight/green.h"
const M clay(0xb66a48,LINEN);
#include "../day-out-kit/carry.h"
#include "surface.h"
namespace yard { const M petrol(0x265754,CAST); }
#include "../courtyard/yard.h"
#include "../courtyard/planting.h"
#include "parking.h"
#include "form.h"
#include "car.h"
#include "cabin.h"
#include "gate.h"
#include "cargo.h"
#include "camera.h"
#include "lens.h"
#include "clear.h"
int main(int argc,char**argv){
 if(argc<2 || (argc>2&&argc<6))return 2;
 scene=2;stepSize=.158;sun=V(-.67,1,.80).unit();
 int cam=argc>6?atoi(argv[6]):0;
 int take=getenv("TAKE")?atoi(getenv("TAKE")):0;
 if(take<0||take>5)return 3;
 home::begin();seed=7023;
 yard::parking();
 seed=7801;
 size_t first=sets[0].tri.size();
 suv::shell();suv::cabin();
 for(size_t j=first;j<sets[0].tri.size();j++){auto q=sets[0].tri[j];for(auto p:{q.a,q.b,q.c}) if(p.z< -3.987||p.z>.83||p.y<-.001||p.y>1.81||abs(p.x)>1.2){fprintf(stderr,"outside body bounds %.4f %.4f %.4f\n",p.x,p.y,p.z);return 7;}}
 suv::hatch(take==1?0:take==2?.74f:suv::up);
 seed=7654;suv::cargo(take);
 if(cam==99)return inspect(take);
 if(argc==2||atoi(argv[2])==0){
  fprintf(stderr,"slots %zu, geometry %zu + %zu\n",home::bindings.size(),sets[0].tri.size(),sets[1].tri.size());
  exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *fp=fopen("volume.bin","rb");if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 1;fclose(fp);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

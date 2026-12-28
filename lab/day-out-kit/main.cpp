#include "engine.h"
#include "../kitchen/materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "../kitchen/furniture.h"
#include "../kitchen/kitchen.h"
#include "../sunroom-detail/walls.h"
#include "../sunny-home/structure.h"
#include "../sunny-home/daily.h"
#include "../sunny-home/paths.h"
#include "botanics.h"
#include "companion.h"
#include "carry.h"
#include "variants.h"
#include <packed-house.h>
#include "../sunny-home/private.h"
void camera(int i){
 shift=0;exposure=.716;
 switch(i){
 case 0:eye={-2.571,1.073,.332};target={-3.018,.833,-.502};fov=60;break;
 case 1:eye={-3.467,1.211,.12};target={-3.032,.817,-.425};fov=66;break;
 case 2:eye={-4.869,.325,-.514};target={-4.405,.219,.445};fov=53;exposure=.312;break;
 case 3:eye={-4.614,.238,-.538};target={-4.355,.209,.426};fov=57;exposure=.365;break;
 case 4:eye={-4.736,.404,-.332};target={-4.516,.215,.432};fov=31;exposure=.338;break;
 case 5:eye={-2.76,1.437,.186};target={-3.038,.806,-.467};fov=44;break;
 case 6:eye={3.745,1.178,.566};target={3.309,.934,-.04};fov=44;exposure=1.15;break;
 case 7:eye={-4.301,.243,-.122};target={-4.134,.132,.376};fov=68;exposure=.308;break;
 case 8:eye={.019,.422,-3.129};target={.889,.285,-4.579};fov=63;exposure=1.23;break;
 case 9:eye={-3.454,1.074,.047};target={-3.245,.877,-.554};fov=32;break;
 case 10:eye={-3.091,1.637,.064};target={-3.021,.771,-.435};fov=64;break;
 case 11:eye={-5.41,.351,-.066};target={-4.465,.19,.448};fov=55;exposure=.365;break;
 case 12:eye={-4.57,.272,-.396};target={-4.31,.217,.396};fov=41;exposure=.357;break;
 }
}
#include "lens.h"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.155;int cam=argc>6?atoi(argv[6]):0;
 take=getenv("TAKE")?atoi(getenv("TAKE")):0;
 sun=V(-1,.622,-.564).unit();
 home::begin();house();galley();lounge();dining(false);privateRooms();setProps();
 if(cam==99)return checkWalk();
 if(argc==2||atoi(argv[2])==0){
  fprintf(stderr,"bindings %zu, tris %zu\n",home::bindings.size(),sets[0].tri.size());exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 commit();capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

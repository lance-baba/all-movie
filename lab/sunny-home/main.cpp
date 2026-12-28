#include "engine.h"
#include "../kitchen/materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "../kitchen/furniture.h"
#include "../kitchen/kitchen.h"
#include "../sunroom-detail/walls.h"
#include "structure.h"
#include "daily.h"
#include "social.h"
#include "private.h"
void camera(int i){
 shift=0;exposure=.716;
 switch(i){
 case 0:eye={-.933,1.535,.872};target={-3.586,1.108,-1.45};fov=83;break;
 case 1:eye={-5.03,1.48,-1.68};target={-.95,1.025,-.32};fov=82;break;
 case 2:eye={-1.33,1.48,-2.56};target={-3.282,1.26,-5.36};fov=88;break;
 case 3:eye={.08,1.41,-1.189};target={3.484,1.121,-4.284};fov=78;break;
 case 4:eye={-3.342,1.42,.789};target={-2.93,1.047,-3.26};fov=67;break;
 case 5:eye={1.182,1.234,.608};target={.651,1.104,3.154};fov=65;break;
 case 6:eye={-3.306,1.583,1.262};target={-4.41,1.068,3.621};fov=89;break;
 case 7:eye={-.614,1.493,1.593};target={-2.625,1.196,3.109};fov=90;break;
 case 8:eye={2.693,1.498,.468};target={3.704,1.119,3.231};fov=87;break;
 case 9:eye={3.165,1.53,3.979};target={4.55,1.191,.668};fov=79;break;
 case 10:eye={-3.084,1.527,.628};target={-3.051,.826,-.442};fov=46;break;
 case 11:eye={-.062,1.564,-1.054};target={-3.575,1.134,-.327};fov=69;break;
 case 12:eye={-3.62,1.13,2.006};target={-4.51,.83,3.786};fov=40;break;
 case 13:eye={1.123,1.465,3.89};target={.422,1.196,-2.906};fov=73;break;
 case 14:eye={-2.69,1.289,.778};target={-3.002,.843,-.419};fov=46;break;
 case 20:eye={2.778,.883,-2.763};target={4.991,.582,-2.215};fov=66;break;
 case 21:eye={3.89,1.396,-2.09};target={-2.67,1.041,-.308};fov=63;break;
 case 22:eye={1.14,1.374,-2.453};target={4.054,1.195,-.55};fov=85;break;
 case 23:eye={3.797,1.47,.889};target={3.64,1.013,3.685};fov=84;break;
 case 24:eye={-.79,1.293,2.245};target={1.553,1.064,2.245};fov=72;break;
 case 25:eye={-3.584,1.229,-.183};target={2.845,1.14,-1.803};fov=58;break;
 case 26:eye={-.312,1.68,-.648};target={-3.456,1.111,-.869};fov=83;break;
 case 15:eye={0,20.0,2.55};target={0,.69,-.91};fov=37;exposure=.30;break;
 case 16:eye={-.644,1.27,2.62};target={-2.415,1.144,2.177};fov=45;break;
 case 17:eye={4.814,1.34,3.819};target={2.171,1.318,.391};fov=76;break;
 case 18:eye={1.054,1.289,-1.062};target={2.92,1.065,-5.28};fov=44;break;
 case 19:eye={-3.69,1.42,-3.012};target={-3.07,.941,.813};fov=75;break;
 }
 if(i==20)exposure=1.29;
 if(i==5||i==7||i==16||i==24)exposure=1.45;
 if(i==6||i==12)exposure=.46;
 if(i==8||i==9||i==17||i==23)exposure=1.13;
}
#include "lens.h"
#include "paths.h"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.155;int cam=argc>6?atoi(argv[6]):0;
 atlas=cam==15;
 sun=atlas?V(-.52,1.6,-.45).unit():V(-1,.622,-.564).unit();
 home::begin();
 house();galley();lounge();dining(getenv("EXTRA")!=nullptr);privateRooms();
 if(cam==99)return checkWalk();
 if(argc==2||atoi(argv[2])==0){
  fprintf(stderr,"bindings %zu, tris %zu\n",home::bindings.size(),sets[0].tri.size());exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 commit();
 capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

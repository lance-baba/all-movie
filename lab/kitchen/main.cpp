#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "kitchen.h"
void camera(int i){
 shift=0;exposure=.572;
 switch(i){
 case 0:eye={1.46,1.52,2.71};target={-.32,1.29,-1.17};fov=81;break;
 case 1:eye={-1.94,1.47,1.94};target={.56,1.26,-1.25};fov=83;break;
 case 2:eye={.56,1.38,.32};target={-.075,1.208,-1.94};fov=49;break;
 case 3:eye={-.124,1.27,-.89};target={-.12,1.24,-1.974};fov=50;break;
 case 4:eye={-.51,1.55,-.46};target={-2.24,1.103,.21};fov=61;break;
 case 5:eye={.65,1.42,-.34};target={1.32,1.086,-1.74};fov=50;exposure=.736;break;
 case 8:eye={-.12,1.39,1.33};target={2.41,1.321,.39};fov=61;break;
 case 9:eye={.28,1.46,.52};target={-.19,1.16,-1.786};fov=54;break;
 case 6:eye={0,1.44,2.04};target={0,1.26,-1.94};fov=79;break;
 }
}
#include "lens.h"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116f;int cam=argc>6?atoi(argv[6]):0;
 home::begin();
 state=argc>7?atoi(argv[7]):2;kitchen();
 if(argc==2||atoi(argv[2])==0){exportMesh();return 0;}
 flags=atoi(argv[5]);camera(cam);
 FILE *f=fopen("volume.bin","rb");if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 commit();
 capture(atoi(argv[2]),atoi(argv[3]),argv[4],cam);
}

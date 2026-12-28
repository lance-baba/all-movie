#include "engine.h"
#include "materials.h"
#include "../../lib/home/tabletop.h"
#include "../../lib/home/linen.h"
#include "../../lib/home/entry.h"
#include "furniture.h"
#include "room.h"
#include "set.h"
int main(int argc,char**argv){
 scene=3;seed=1731;stepSize=.116f;int cam=argc>6?atoi(argv[6]):0;
 home::begin();
 if(atoi(argv[1])==3){
   room(false);basePad();
   eye=cam?V(1.58,1.163,.629):V(-.71,1.332,1.839);target={.04,.87,-1.288};
   exposure=.797;fov=cam?73:74;
 }else{
   hall();doors(.75);
   eye=cam?V(1.606,1.641,2.24):V(.02,1.383,2.973);target={0,1.19,-.05};
   exposure=1.03;fov=cam?98:92;
 }
 if(argc==2){exportMesh();return 0;}
 flags=atoi(argv[5]);FILE *f=fopen("volume.bin","rb");
 if(!f||fread(probes,1,sizeof probes,f)!=sizeof probes)return 1;fclose(f);
 commit();render(atoi(argv[2]),atoi(argv[3]),argv[4]);
}

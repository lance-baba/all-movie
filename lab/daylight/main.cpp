#include "model.h"
#include "light.h"
#include "green.h"
#include "tower.h"
#include "park.h"
#include "lane.h"
int main(int argc,char**argv){
 if(argc<5)return 1;
 double t=omp_get_wtime();
 auto fp=fopen("letters","rb");if(!fp||fread(textMap,1,sizeof textMap,fp)!=sizeof textMap)return 2;fclose(fp);
 scene=atoi(argv[1]);flags=argc>5?atoi(argv[5]):0;seed=1071+scene;
 if(scene==0)offices();else if(scene==1)park();else lane();
 commit();fprintf(stderr,"build %.2fs\n",omp_get_wtime()-t);
 render(atoi(argv[2]),atoi(argv[3]),argv[4]);fprintf(stderr,"total %.2fs\n",omp_get_wtime()-t);
}

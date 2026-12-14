#include "set.inc"
#include "geometry.h"
#include "camera.cpp"
#include "resolve.cpp"
int main(int argc,char**argv){
 if(argc==2&&!strcmp(argv[1],"--geometry")){setUp();loadBakedFaces();exportMesh();return 0;}
 if(argc!=8)return 2;
 int camera=atoi(argv[1]),lo=atoi(argv[2]),hi=atoi(argv[3]),a=atoi(argv[4]),b=atoi(argv[5]),width=atoi(argv[6]);
 if(lo<0||lo>a||a>b||b>hi||hi>=720||width<160||width%8||camera<0||camera>8)return 3;
 setUp();loadBakedFaces();commit();
 auto fp=fopen("volume.bin","rb");
 if(!fp||fread(probes,1,sizeof probes,fp)!=sizeof probes)return 4;
 fclose(fp);
 loadField();flags=atoi(argv[7]);
 render(camera,lo,hi,a,b,width);
 return 0;
}

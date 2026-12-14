#include "engine.h"
#include "green.h"
#include "materials.h"
#include "camera.h"
#include "scene.h"

// The starter is the daylight path. Keep the V09 shade and V08 probe hooks.
V orbit(V){return {};}
void surfaces(int&,V&,V&,V){}
int main(int argc,char** argv){
 buildSet();
 if(scene!=2 || !(stepSize>0) || !(exposure>0))return 2;
 if(argc==1){exportMesh();return 0;}
 if(argc!=7)return 2;
 int width=atoi(argv[1]),strata=atoi(argv[2]);flags=atoi(argv[3]);
 float t=atof(argv[4]);
 if(t<0 || t>1 || width<16 || width%2 || strata<1)return 3;
 view(t);
 auto read=[](const char* file,void* dst,size_t n){
  FILE* fp=fopen(file,"rb");
  if(!fp || fread(dst,1,n,fp)!=n)exit(4);
  fclose(fp);
 };
 read("volume.bin",probes,sizeof probes);
 read("letters",textMap,sizeof textMap);
 auto report=fopen(argv[6],"w");
 if(!report)return 5;
 V f=(target-eye).unit(),r=f.cross(Y).unit(),b=r.cross(f);
 fprintf(report,"%.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g\n",
         eye.x,eye.y,eye.z,f.x,f.y,f.z,fov,exposure,sun.dot(f),sun.dot(r),sun.dot(b));
 fclose(report);
 commit();
 render(width,strata,argv[5]);
}

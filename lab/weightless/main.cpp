#include "engine.h"
#include <array>
#include <string>
#include "../understory/field.h"
#include "diffuse.inc"
#include "walker.h"
#include "land.h"
int personEnd;
V orbit(V d){return V(.37,.48,.69);}
void surfaces(int &k,V &c,V &n,V p){
 if(k==FABRIC)c=c*(.72+.55*N(812*p.x+246*p.z,p.y*721));
}
Pose pose;
void layout(){
 initNoise();scene=3;flags=0;
 if(zone==1){
  sun=V(.146,.408,-1).unit();stepSize=.46;
  pose={{0,alt[zone],0},.026,.072,.25,.29,.64,1.78};
 }else{
  V suns[]={{},{},{-.873,.39,-.154},{.94,.277,-.385},{-.54,.88,-.32},{.125,.084,-1}};
  sun=suns[zone].unit();stepSize=zone==3?5:zone==4?16:92;
  float pitch[]={0,0,1.18,1.33,1.37,.762},turn[]={0,0,-.18,.62,-.51,.105};
  pose={{0,alt[zone],0},pitch[zone],turn[zone],zone==3?-.68f:zone==4?.56f:zone==2?.52f:.04f,zone==3?.624f:zone==2?.76f:zone==5?.848f:.976f,.46,zone*.61f};
 }
 walker(pose);personEnd=sets[0].tri.size();
 if(zone==1)grove();else terrain();
 fprintf(stderr,"actor %d, all %zu\n",personEnd,sets[0].tri.size());
}
void camera(int side){
 float dist[]={0,5.67,9.35,7.78,8.77,13.51},view[]={0,-.511,1.12,3.94,8.84,3.31},f[]={0,60,64,69,66,64};
 eye=pose.hip+V((side?.62:0)*dist[zone],view[zone]+(side?.61:0),dist[zone]*(side?.75:1));
 if(zone==1&&side)eye=pose.hip+V(-1.36f,.47f,4.11f);
 target=pose.hip+V(zone==4?1.45:zone==3?-1.01:zone==2?-.92:0,zone==1?.463:zone==5?1.06:zone==2?-.66:.59,0);
 fov=f[zone];
}
#include "develop.h"
int main(int argc,char**argv){
 zone=atoi(argv[1]);layout();camera(0);
 if(argc==2){
  exportMesh();auto f=fopen("subject.txt","w");fprintf(f,"%d\n",personEnd);fclose(f);return 0;
 }
 flags=atoi(argv[5]);camera(atoi(argv[6]));
 auto file=fopen("volume.bin","rb");
 if(!file||fread(probes,1,sizeof probes,file)!=sizeof probes)return 4;
 fclose(file);commit();double t=omp_get_wtime();
 expose(atoi(argv[2]),atoi(argv[3]),argv[4]);
 fprintf(stderr,"%.2fs\n",omp_get_wtime()-t);
}

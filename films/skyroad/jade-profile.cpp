// Review the same running pose from fixed positions. No head tracking between versions.
#define JADE
#define JADE_PERFORMANCE
#define JADE_LEAP
#define FOREST_FOCUS
#define JADE_PROFILE
#define main originalMain
#include "main.cpp"
#undef main
int main(int argc,char** argv){
 if(argc!=4)return 2;
 refineProfile=atoi(argv[1]);int w=atoi(argv[2]),s=atoi(argv[3]);
 scene=0;seed=5439;home();commit();dev=rtcNewDevice("threads=2");
 for(int i=0;i<=6;i++){
 T=(372+i)/24.f;
 swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
 seed=716;flash=0;first(T);swap(sets[0],sets[2]);}
 motion();
 V ref=cranial.o-(cranial.z*.014+Y*.004)*(refineProfile?1.f:0.f);
 V target=ref-Y*.014-cranial.z*.029;
 for(float angle:{1.15f,1.5707963f,.65f,0.f}){
 V pos=target+(cranial.x*sin(angle)-cranial.z*cos(angle))*1.14;
 camera(pos,target,0,.39);focusLimit=2.74;
 draw(w,s);}
}

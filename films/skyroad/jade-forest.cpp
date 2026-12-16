#define JADE
#define FOREST_FOCUS
#define main originalMain
#include "main.cpp"
#undef main
// Same road, actor, camera and light for the before/after pair.
int main(int argc,char **argv){
 scene=0;seed=5439;screenTest=true;
 home();commit();dev=rtcNewDevice("threads=2");
 int w=atoi(argv[1]),samples=atoi(argv[2]);
 for(int i=atoi(argv[3]);i<atoi(argv[4]);i+=atoi(argv[5])){
 T=i/24.f;
 swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();seed=716;
 V origin(1.05,0,-36);
 traveller(origin,2.38,0,0,0,0,.12,0);
 swap(sets[0],sets[2]);motion();
 V at=origin+Y*(1.62+.015*sin(T*1.2));
 float angle=2.72-.18*T;
 V cam=at+V(sin(angle),-.077,-cos(angle))*(1.32-.04*T);
 camera(cam,at+Y*.013+disk(angle)*.084,.012*sin(2*T),.39);
 draw(w,samples);}
}

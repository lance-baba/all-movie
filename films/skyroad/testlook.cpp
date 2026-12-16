#define IRIS
#define main filmMain
#include "main.cpp"
#undef main
int main(int argc,char **argv){
 scene=0;seed=5439;
 int mode=atoi(argv[1]);bool motionTest=mode>=3;
#ifdef IRIS
 screenTest=motionTest;
#endif
 if(mode==0)atmosphere({.65,.6,-.77},{1.24,1.12,1.04},{.54,.58,.64},{.55,.55,.55},{.35,.38,.42},.0001);
 else if(mode==2)atmosphere({-.56,.3,.72},{2.8,1.92,1.36},{.51,.61,.72},{.6,.53,.39},{.28,.45,.67},.0001);
 else atmosphere({-.96,.38,-.32},{2.37,1.85,1.29},{.33,.417,.55},{.29,.31,.31},{.18,.27,.39},.0001);
 exposure=.74;panel(V(0),X*200,Z*200,M(0x949494));commit();
 dev=rtcNewDevice("threads=2");
 int start=argc>2?atoi(argv[2]):0;
 for(int i=start;i<(argc>3?atoi(argv[3]):motionTest?72:3);i++){
 T=motionTest?i/24.f:.1f;
 swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();seed=716;
 traveller(V(0),0,0,0,0,0,.12,0);
 swap(sets[0],sets[2]);motion();
 V at(0,1.633,-.048);
 float angle=motionTest?(mode==3?.14:2.25):i*PI*.25;
 camera(at+V(sin(angle),0,-cos(angle))*1.16,at,0,mode==4?.58:.335);
 draw(800,4);}
}

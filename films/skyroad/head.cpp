#define main filmMain
#include "main.cpp"
#undef main
// Three neutral inspection angles in a common lighting setup. No export for exhibition.
int main(int argc,char**argv){
 scene=0; T=argc>1?atof(argv[1]):.1; seed=5439;
 atmosphere({.65,.6,-.77},{1.24,1.12,1.04},{.54,.58,.64},{.55,.55,.55},{.35,.38,.42},.0001);
 exposure=.74; panel(V(0),X*200,Z*200,M(0x949494));commit();
 dev=rtcNewDevice("threads=2");swap(sets[0],sets[2]);
 traveller(V(0),0,0,0,0,0,.12,0);

 swap(sets[0],sets[2]);motion();
 for(V d:{-Z,(X-Z).unit(),X}){camera(V(0,1.633,-.048)+d*1.16,V(0,1.633,-.048),0,.335);draw(800,4);}
}

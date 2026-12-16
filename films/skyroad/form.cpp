#define main filmMain
#include "main.cpp"
#undef main
// Three neutral inspection angles in a common lighting setup. No export for exhibition.
int main(){
 scene=0; T=.1; seed=5439;
 atmosphere({-.46,.76,-.7},{2.1,1.94,1.77},{.54,.58,.64},{.55,.55,.55},{.35,.38,.42},.0001);
 exposure=.8; panel(V(0),X*200,Z*200,M(0x949494));commit();
 dev=rtcNewDevice("threads=2");swap(sets[0],sets[2]);
 traveller(V(0),0,0,0,0,0,.12,0);
 for(auto &m:sets[0].mat)m=M(0xbebebe);
 swap(sets[0],sets[2]);motion();
 for(V d:{Z,X,-Z}){camera(Y*.944+d*4,Y*.944,0,.54);draw(800,4);}
}

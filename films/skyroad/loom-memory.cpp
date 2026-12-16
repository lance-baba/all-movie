// Control and pulse use the same clock, airflow and final static pose.
#define JADE
#define JADE_PERFORMANCE
#define JADE_LEAP
#define FOREST_FOCUS
#define main movieMain
#include "main.cpp"
#undef main
int main(){
 float result[2][72][3]={};
 for(int run=0;run<2;run++){
 loom::sleeves[1]=loom::Cloth();
 for(int i=0;i<72;i++){
 T=20+i/24.f;
 sets[0].tri.clear();sets[0].mat.clear();
 float angle=run*.42*sin(PI*sat((i-16)/12.f));
 V arm(cos(angle),sin(angle),0);
 chiffon::arm(V(0),arm*.302,arm*.571,1,M(0x677378,33));
 auto& m=loom::sleeves[1];V tip=m.x[m.id(24,24)];
 result[run][i][0]=tip.x;result[run][i][1]=tip.y;result[run][i][2]=tip.z;
 }}
 float peak=0;
 for(int i=0;i<72;i++){
 float d=0;for(int j=0;j<3;j++){float v=result[1][i][j]-result[0][i][j];d+=v*v;}
 float mm=1000*sqrtf(d);
 if(i<16&&mm>.001)return 1;
 if(i>=28&&i<34)peak=max(peak,mm);
 if(i>=28&&i%4==0)printf("%d,%.2f\n",i-28,mm);
 }
 return peak>1?0:2;
}

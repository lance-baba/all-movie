// Check rendered sole vertices against the moving support surface.
#define JADE
#define JADE_PERFORMANCE
#define JADE_LEAP
#define WIND_TEST
unsigned soleStart[2],deckStart;
#define main originalMain
#include "main.cpp"
#undef main
int main(){
 scene=0;
#ifdef JADE_WIND
 // Measure the guide in local coordinates to exclude camera and actor travel.
 for(int j:{-1,1}){
 float maxError=0,maxStep=0;V prev;
 for(int i=0;i<144;i++){
 auto p=wind::train(V(),j,(372+i)/24.f);
 float length=0;
 for(int k=1;k<=32;k++)length+=(p[k]-p[k-1]).len();
 maxError=max(maxError,abs(length-(j<0?.81f:.735f)));
 if(i)maxStep=max(maxStep,(p.back()-prev).len());
 prev=p.back();
 }
 fprintf(stderr,"panel %d max length error %.5f mm, tip step %.3f mm\n",j,maxError*1000,maxStep*1000);
 if(maxError>.0001||maxStep>.15||maxStep<.001)return 3;
 }
#endif
 puts("frame,leg,x,y,z,gap");
 for(int i=84;i<144;i++){
 T=(372+i)/24.f;seed=716;
 auto &s=sets[0];s.tri.clear();s.mat.clear();
 first(T);
 V a=s.tri.at(deckStart).a,b=s.tri.at(deckStart).b;
 V n=(b-a).cross(X).unit();if(n.y<0)n=-n;
 for(int leg=0;leg<2;leg++){
 float gap=1e6;V lowest;
 for(unsigned k=0;k<144;k++){
 auto f=s.tri.at(soleStart[leg]+k);
 for(V p:{f.a,f.b,f.c}){
 float d=(p-a).dot(n);
 if(d<gap){gap=d;lowest=p-leapOrigin;}
 }}
 printf("%d,%d,%.6f,%.6f,%.6f,%.7f\n",i,leg,lowest.x,lowest.y,lowest.z,gap);
 }}
}

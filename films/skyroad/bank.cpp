// Conservative test: every terrain vertex within a grid cell diagonal of
// a water rectangle edge must stand above that rectangle.
#define main filmMain
#include "main.cpp"
#undef main
int main(int argc,char**argv){
 scene=0;seed=5439;watershed();
 float lowest=9999,water=0;int samples=0;
 V lo(1e6),hi(-1e6);
 auto &mesh=sets[0];
 for(size_t i=0;i<mesh.tri.size();i++)if(mesh.mat[i].k==WATER){
 auto &f=mesh.tri[i];
 for(V p:{f.a,f.b,f.c}){
 lo.x=min(lo.x,p.x);hi.x=max(hi.x,p.x);
 lo.z=min(lo.z,p.z);hi.z=max(hi.z,p.z);water=p.y;}}
 if(argc>1)water=atof(argv[1]);
 for(size_t i=0;i<sets[0].tri.size();i++){
 auto &f=sets[0].tri[i];
 int k=sets[0].mat[i].k;

 if(k!=37)continue;
 for(V p:{f.a,f.b,f.c}){
 float edge=max(max(lo.x-p.x,p.x-hi.x),max(lo.z-p.z,p.z-hi.z));
 if(abs(edge)<4.1){lowest=min(lowest,p.y);samples++;}}}
 printf("edge samples %d, minimum %.4fm, water %.4fm\n",samples,lowest,water);
 return samples>0&&water>0&&lowest>water?0:1;
}

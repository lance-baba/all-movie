#include "model.h"
#include <string>
constexpr int RUST=16, ENAMEL=17, FABRIC=18, OLD=19, DECK=20, ALLOY=21, FOAM=22;
constexpr int nx=80,ny=56,nz=88;
unsigned char probes[nx*ny*nz*4];
float stepSize;
void exportMesh(){
 FILE *out=fopen("mesh.bin","wb");
 auto &s=sets[0];
 for(int i=0;i<s.tri.size();i++){
  auto f=s.tri[i];auto m=s.mat[i];
  if(m.k==LEAF||m.k==WATER)continue;
  V q=(f.a+f.b+f.c)/3;
  if(scene==2&&(fabs(q.x)>18||fabs(q.z)>20||q.y>18))continue;
  for(auto p:{f.a,f.b,f.c}){
   V c=m.c;if(m.k==LIGHT)c=c*.23f;
   float b[]={p.x,p.y,p.z,0,0,0,c.x,c.y,c.z,m.k==LIGHT?4.f:0.f};
   fwrite(b,sizeof b,1,out);
  }
 }
 fclose(out);
 out=fopen("volume.cfg","w");
 fprintf(out,"%d %.9g %.9g %.9g %.9g\n",scene==4?3:0,stepSize,sun.x,sun.y,sun.z);fclose(out);
}
V indirect(V p){
 V t=p/stepSize+V(39.5,4.5,53.5);
 int x=floor(t.x),y=floor(t.y),z=floor(t.z);
 if(x<0||x>=nx-1||y<0||y>=ny-1||z<0||z>=nz-1)return {};
 V a;
 for(int i=0;i<8;i++){
  int u=i&1,v=i>>1&1,w=i>>2;
  auto b=probes+4*(x+u+nx*(y+v+ny*(z+w)));
  V c=V(b[0],b[1],b[2])/255;
  a=a+c*((1-abs(t.x-x-u))*(1-abs(t.y-y-v))*(1-abs(t.z-z-w)));
 }
 return a*a;
}
V orbit(V d);
void surfaces(int &k,V &c,V &n,V p);
Mesh permanent[3];
void detail(int&,V&,V&,V);
#include "tracer.h"

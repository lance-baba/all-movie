// Story lens, experimental. Reuse Daylight mesh, BVH, visibility and film curve.
#include "model.h"
#include "light.h"
#include <cassert>
unsigned char inks[6][1024][1024][3];
enum {PLASTER=20,CLOTH,SKIN,INK=30};
float T,span;
float at(float a,float b){return smooth(sat((T-a)/(b-a)));}
void cam(V e,V p,float width){eye=e;target=p;span=width;}
void stamp(int i,V p,V x,V y){panel(p,x,y,M(0xffffff,INK+i));}
V exposeRay(V ro,V d){
 RTCRayHit h{};h.ray=ray(ro,d);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&h);
 if(h.hit.geomID==RTC_INVALID_GEOMETRY_ID)return V(.65,.83,1);
 V p=ro+d*h.ray.tfar,n=V(h.hit.Ng_x,h.hit.Ng_y,h.hit.Ng_z).unit();if(n.dot(d)>0)n=-n;
 int id=h.hit.primID;M m=sets[0].mat[id];V c=m.c;
 float x=p.x+p.z*abs(n.x),y=p.y+p.z*abs(n.y),gr=N(820*x,820*y)-.5;
 float rough=.36,shine=.015;
 if(m.k>=INK){
  float u=h.hit.u+h.hit.v,v=h.hit.v;if(id%2){u=1-u;v=1-v;}
  auto b=inks[m.k-INK][int(sat(1-v)*1023)][int(sat(u)*1023)];
  c=V(b[0],b[1],b[2])/255;c=c*c*(1+.085*gr);
 }else if(m.k==PLASTER){
  c=c*(.76+.26*fb(5*x,5*y)+.095*gr+.085*N(200*x,200*y));
  n=(n+X*(gr*.093)+Y*((N(x*412,y*293)-.5)*.11)).unit();
 }else if(m.k==WOOD){
  float u=x+.007*fb(22*x,y*3);c=c*(.61+.54*N(u*462,y*12)+.25*N(u*67,y*2)+.18*gr);
 }else if(m.k==CLOTH)c=c*(.75+.18*N(x*320,y*190)+.32*gr);
 else if(m.k==SKIN)c=c*(.95+.12*gr);
 else if(m.k==METAL||m.k==PAINT){
  rough=m.k==PAINT?.24:.17;shine=m.k==PAINT?.055:.29;
  c=c*(.9+.135*gr+.14*N(x*42,y*33));n=(n+X*(gr*.033)).unit();
 }
 V q=p+n*.00055;
 V key=(V(-.73,.81,1)+ball()*.042).unit(),soft=(V(1,.8,.65)+ball()*.54).unit();
 V hdir=(key-d).unit();
 float nd=sat(n.dot(key)),s=powf(sat(n.dot(hdir)),4/(rough*rough))*shine/(rough*rough);
 float l=x+.53*y+.16*p.z,pattern=.26+.74*smooth(sat((.225-abs(remainderf(l,.56)))*28));
 float w=.38+.62*smooth(sat((y+.23*x-1.58)*6));
 float direct=nd>0&&!blocked(q,key,4)?pattern*w:0;
 float ao=1;
 for(int j=0;j<2;j++){
  V a=(n+ball()).unit();
  if(blocked(q,a,j?.053:.38))ao*=j?.61:.72;
 }
 V ambient=V(.255,.309,.37)*(.82+.32*n.y)+V(.18,.099,.051)*(.68-.6*n.y);
 if(!blocked(q,soft,3))ambient=ambient+V(.235,.304,.365)*sat(n.dot(soft));
 V col=c*ambient*ao+(c*nd+V(s))*V(1.76,1.31,.83)*direct;
 if(shine>.04){
  V ref=d-n*(2*d.dot(n));float f=powf(1-sat(-n.dot(d)),4);
  col=col+V(.8,.91,1)*((shine+f*.36)*(.08+.95*smooth(sat((ref.x-.21)*8)))*ao);
 }
 return col;
}
void raster(int W,int S){
 int H=W*16/9;
 vector<unsigned char> image(W*H*3);
 V front=(target-eye).unit(),right=front.cross(Y).unit(),up=right.cross(front);
 float pitch=span/W;
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
  int i=y*W+x;seed=3173197103u*(1+i);V col;
  for(int a=0;a<S;a++)for(int b=0;b<S;b++){
   float u=x+(a+R())/S-W*.5,v=H*.5-y-(b+R())/S;
   col=col+exposeRay(eye,(target-eye+right*(u*pitch)+up*(v*pitch)).unit());
  }
  float u=x*1.f/W-.5,v=y*1.f/H-.5;
  col=col*V(.82,.82,.81)*((1-.59*(u*u+v*v))/(S*S));
  float grain=R(-.005,.005);
  int j=3*i;for(float f:{col.x,col.y,col.z})image[j++]=255*sat(.015+.98*sqrtf(film(f))+grain);
 }
 fwrite(image.data(),1,image.size(),stdout);
}

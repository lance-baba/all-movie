const M trunk(0x46342a,roots);
#include "botany.h"
void petal(V a,V d,V side,M color){
 if(color.k==amber){
  blade(a,d,side*2.32f,color,2);
  return;
 }
 if(d.len()>.123&&abs(a.z)<10&&abs(a.x)<9.9){
  blade(a,d,side.unit()*d.len()*1.43,color,0);
  return;
 }
 V h=a+d*.447f+Y*(side.len()*.39f);
 V e=a+d;
 tri(a,h-side,e,color);tri(a,e,h+side,color);
}
void leaves(V p,float r,int num,bool gold){
 for(int k=0;k<num;k++){
  V q=ball();V a=p+q*V(1,.692,1)*r*R(.15,1);
  if(gold){
   V e=(a-p).cross(Y).unit()*.0011f;
   quad(p-e*2,p+e*2,a+e,a-e,trunk);
  }
  V v=ball();float len=R(.055,.129);
  V t=v.cross(X).unit();
  M color=gold?M(mix(rgb(0xa53b0c),rgb(0xfeb529),sat(.4f+.31f*q.y+R(-.49,.48))),amber):
    M(mix(rgb(0x295331),rgb(0x93ac3d),R()),LEAF);
  petal(a,v*len,t*len*R(.23,.53),color.scale(R(.53,.99)));
 }
}
void limb(V p,V d,float radius,int level,bool gold){
 V dir=d.unit(),u=ortho(dir),v=u.cross(dir);
 V end=p+d;
 int steps=level>2?7:3;
 int N=level>2?14:6;
 V prev[15],next[15];float phase=R(0,6.28);
 V kink=ball();
 for(int j=0;j<=steps;j++){
  float f=j/float(steps);V pos=p+d*f+kink*(sin(f*PI)*d.len()*.122f);
  for(int i=0;i<N;i++){
   float a=phase+TAU*i/N+.21f*f;
   float r=radius*(1-.32f*f)*R(.902,1.084)*(1+.1f*cosf(5*a));
   next[i]=pos+(u*cosf(a)+v*sinf(a))*r;
  }
  if(j)for(int k=0;k<N;k++)quad(prev[k],prev[(k+1)%N],next[(k+1)%N],next[k],trunk);
  copy(next,next+N,prev);
 }
 if(!level){
  leaves(end,.456f,gold?69:45,gold);
  if(gold)leaves(end-d*.59f,.336f,41,true);
  return;
 }
 float a=R(0,TAU);
 for(int i=0;i<(level==1?4:3);i++){
  a+=R(1.55,2.56);
  V bend=(u*cosf(a)+v*sinf(a));
  V twig=(dir*R(.59,1.53)+bend*R(.46,1.26)+Y*R(-.47,.28)).unit();
  if(level>2&&twig.y<-.1)twig.y+=.54;
  V start=i?end-d*R(.055,.259):end-dir*radius*.25;
  limb(start,twig*d.len()*R(.62,.866),radius*R(.44,.697),level-1,gold);
 }
}
void maple(V p){
 V a=p+V(.038,.93,.083),b=p+V(.43,2.51,.069),c=p+V(.22,3.13,-.25);
 for(int k=0;k<16;k++){
  V d=disk(k*2.4f);float length=R(.75,2.18);
  V last=p+Y*.67;
  for(int i=1;i<=12;i++){
   float f=i/12.f;
   V cur=p+d*(f*length)+d.cross(Y)*(.126*sin(f*7+k))+Y*(.68f*expf(-5*f)-.35f*f);
   pipe(last,cur,.183f*(1-f)+.029f,M(0x4c3d2d,roots),9,.172f*(1-f)+.021f);last=cur;
  }
 }
 auto mainstem=[](V a,V b,float r,float tip){
  pipe(a,b,r,trunk,21,tip);
  for(int i=0;i<15;i++){
   V q=disk(i*TAU/15);
   pipe(a+q*r*.95,b+q*tip*.95,R(.044,.092),trunk,7,.038);
  }
 };
 mainstem(p-Y*.23,a,.569,.42);mainstem(a-Y*.14,b,.422,.334);mainstem(b-Y*.16,c,.32,.246);
 for(int j=0;j<7;j++){
  V q=j<2?b-Y*R(.24,.58):c-Y*R(0,.23);
  V d=disk(j*2.39)*R(1.13,2.12)+Y*R(.58,1.9);
  if(j==6)d=V(-.26,2.35,-.58);
  if(j==0)d=V(-1.67,.91,.37);
  limb(q,d*.76,R(.128,.228),4,true);
 }
}
void wood(){
 for(int i=0;i<43;i++){
  V p=i<17?V(R(-21,21),-.82,R(-34,-16)):V(R(14,28)*(i%2?1:-1),-.82,R(-16,14));
  float h=R(4,11);V q=p+Y*h+ball()*.64;
  pipe(p,q,R(.14,.46),trunk,12,.102);
  unsigned saved=seed;
  forkTip(q,Y*2.7f+ball()*.688f,.103,5);
  seed=saved;
  for(int j=0;j<4;j++){
   V branch=disk(j*2.39+i)*R(1.09,2.314)+Y*R(1,2.77);
   limb(q-Y*R(0,2.12),branch,.104,2,false);
  }
 }
}
void ivy(V p,float span){
 V last=p;
 // Attach to masonry where a course is recessed from the face.
 V back=(p.z<-10.84f)?-Z:(p.x>0?X:-X);
 pipe(p,p+back*.81f,.018f,trunk,6);
 int n=int(span/.083);
 float phase=R(0,7);
 for(int i=1;i<=n;i++){
  V q=p+V(.05*sinf(i*.305f+phase)+.087*sinf(i*.144),-.083*i,.045*cosf(i*.45+phase));
  pipe(last,q,.008f,trunk,4);
  last=q;
  for(int j=0;j<4;j++){
   float r=R(.079,.19)*(1-i*.49f/n);
   V v=disk(i*2.7+j*1.54);
   V a=q+v*r*.37;
   pipe(q,a,.0025,0x374b25,3);
   V b=a+v*r*.57-Y*r*.44;
   V s=v.cross(Y)*r*.495;
   M m=M(R()<.3?0x597122:0x37531f,LEAF).scale(R(.64,1.21));
   blade(a,b-Y*r*.75+v*.15*r-a,s*2.31,m,1);
  }
 }
}
void fern(V p,float width){
 for(int i=0;i<13;i++){
  V d=disk(i*2.4+R(-.26,.26));V u=d.cross(Y);
  float len=width*R(.48,1),h=width*R(.39,.97);
  auto arc=[&](float x){return p+d*len*x+Y*h*(x*1.86f-x*x*1.32f);};
  M m(R()<.5?0x638625:0x47651a,LEAF);
  for(int j=0;j<18;j++){
   float t=j/18.f;
   V q=arc(t);pipe(q,arc(t+1/18.f),.0037,m,3);
   if(j<2)continue;
   for(int s:{-1,1}){
    float w=len*(.057f+.097f*sin(t*PI))*(1-.53f*t);
    petal(q,(u*s+d*.52+Y*R(-.39,.36))*w,(d+Y*(1.1f-t))*.023f*width,m.scale(R(.58,1.23)));
   }
  }
 }
}
void grass(V p,float h){
 M m(0x485128,LEAF);
 V bias=ball()*.39f;
 for(int j=0;j<28;j++){
  V v=disk(j*2.41);V a=p+v*R(0,.127f);
  V u=v.cross(Y)*.005;V d=(Y+v*R(.083,.8)+bias)*h*R(.43,1.32);
  V c=a+d*.47f+Y*h*.137;
  M col=m.scale(R(.33,1.41));
  quad(a-u,a+u,c+u,c-u,col);tri(c-u,c+u,a+d,col);
 }
}

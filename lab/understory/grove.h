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
   // Thin outer crown seeks sky with an asymmetric drooping fringe.
   float sky=sat((p.y-2.91f)*.283f);
   float lean=.1f*(noise(p*2)-.5f);
   a=a+Y*(lean+(.136f*sky-.076f)*abs(q.y)-.085f*sq(q.x))+(sun-Y*sun.y)*(.072f*sky);
   V e=(a-p).cross(Y).unit()*.0011f;
   quad(p-e*2,p+e*2,a+e,a-e,trunk);
  }
  V v=ball();float len=R(.055,.129);
  if(gold){
   V edge=(a-p).unit();
   v=(v*.59+edge*.81+Y*(.24*q.y-.31)).unit();
   len*=.79f+.27f*noise(p*5)+.13f*sat(q.y);
  }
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
 // Preserve the positions of the main limbs after replacing the trunk.
 for(int i=0;i<61;i++)R();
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
  V q=p+V(.226f*sinf(phase)*i/n+.05*sinf(i*.305f+phase)+.087*sinf(i*.144),-.083*i,.126f*cosf(phase)*i/n+.045*cosf(i*.45+phase));
  pipe(last,q,.008f,trunk,4);
  last=q;
  for(int j=0;j<4;j++){
   float r=R(.052,.192)*(1-i*.54f/n)*(.73f+.431f*noise(q*5));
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

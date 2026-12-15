int zone;
float at=0;
V wind;
float alt[]={0,1.87f,2590,128,354,1720};
float ground(float x,float z){return .43f*(fb(x*.31,z*.31)-.5f)+.18f*fb(x*2,z*2)+.036f*max(0.f,abs(x)-1.4f)*abs(x)+.14*sin(z*.68f+x*.34f);}
// Folded, asymmetric leaf blade with an arch at the midrib.
void blade(V o,V a,V b,M m){
 V ridge=Y*(.067f*a.len());
 V f=o+a,h=o-a,top=o+ridge;
 for(int i:{-1,1}){
  V near=o-a*.49+b*(i*.72);
  V mid=o-a*.082+b*i;
  V far=o+a*.41+b*(i*.64);
  tri(h,near,top,m);tri(near,mid,top,m);tri(mid,far,top,m);tri(far,f,top,m);
 }
}
void grove(){
 const M bole(0x79503c,BARK);
 seed=4617;
 for(int i=0;i<140;i++)for(int j=0;j<162;j++){
  float x=(i-70)*.143f,z=(j-138)*.17f;
  auto v=[&](float x,float z){return V(x,ground(x,z),z);};
  quad(v(x,z),v(x+.143,z),v(x+.143,z+.17),v(x,z+.17),M(0x785331,ROCK));
 }
 for(int i=0;i<285;i++){
  float x=R(-17,17),z=R(-51,6);
  if(z>-15&&abs(x)<1.94+.34f*sin(z))continue;
  float y=ground(x,z),r=R(.12,.55)*(z<-16?.65:1),H=R(14,33);
  V base(x,y-.62,z),up=Y+disk(R(0,TAU))*R(.01,.075);
  int J=z<-15?5:16,N=z<-15?7:24;
  V row[2][30];
  for(int j=0;j<=J;j++){
   float l=H*powf(j/float(J),1.84);
   for(int k=0;k<N;k++){
    float a=TAU*k/N;
    row[j%2][k]=base+up*l+disk(a)*(r*(1.02f-.71f*l/H+.74f*expf(-l*1.36f))*(.92+.18*::N(k,i)+.04*sin(l*2+k)));
   }
   if(j)for(int k=0;k<N;k++){
    auto *a=row[j%2],*b=row[(j+1)%2];int m=(k+1)%N;
    quad(a[k],a[m],b[m],b[k],bole.scale(.44+::N(i,k)));
   }
  }
  if(z>-18)for(int j=0;j<9;j++){
   V d=disk(R(0,TAU));V pos=base+d*r*3.5;pos.y=ground(pos.x,pos.z)-.088;
   pipe(base+Y*(.7+r),pos,r*.48,bole,8,r*.19);
  }
  for(int j=0;j<28;j++){
   float a=j*2.399,h=R(3.45,H*.97);
   V p=base+up*h,v=disk(a)*R(.82,3.4),b=p+v+Y*R(-.32,1.65);
   if(h<6&&z>-11&&abs(b.x)<1.3)continue;
   pipe(p,b,r*R(.044,.153),bole,5,.009,false);
   if(R()<.23)continue;
   if(z>-12&&abs(b.x+z*.2)<.8)continue;
   for(int k=0;k<14;k++){
    V pos=mix(p,b,R(.32,1.12))+disk(R(0,TAU))*R(.21,.81)+Y*R(-.27,.35);
    M leaf(mix(rgb(0x235230),rgb(0xc3ad36),R(.07,.96)),LEAF);
    for(int m=0;m<(z<-16?4:14);m++){
     V a=pos+ball()*R(.01,.57),u=disk(R(0,TAU))*R(.037,.12),t=u.cross(Y)*.53+Y*R(-.19,.2);
     if(z>-10&&abs(x)<6.9)blade(a,u,t*.55,leaf.scale(R(.47,1.2)));
     else {tri(a-u,a+t*.73,a+u,leaf.scale(R(.5,1.27)));tri(a-u,a-t*.55,a+u,leaf);}
    }
   }
  }
 }
 for(int j=0;j<490;j++){
  float x=R(-6,6),z=R(-13,3.5);if(abs(x)<1.13)continue;
  float r=R(.06,.47);
  oval({x,ground(x,z)-r*.24f,z},V(1,.82,1.31)*r,M(R()<.43?0x687238:0x675746,ROCK),10,.18);
 }
 for(int j=0;j<11500;j++){
  float x=R(-4,4),z=R(-9,3.6);V q(x,ground(x,z)+R(.004,.025),z),u=disk(R(0,TAU))*R(.023,.111);
  V v=u.cross(Y)*.41;
  M leaf(mix(rgb(0x612b12),rgb(0xf29522),R()),LEAF);
  blade(q,u+Y*R(-.013,.017),v+Y*.009,leaf);
 }
 for(int k=0;k<540;k++){
  float x=R(-5,5),z=R(-11,2.9);
  if(abs(x)<1.08+.31*sin(z*2))continue;
  V root(x,ground(x,z)-.032,z);float r=R(.15,.8);
  for(int i=0;i<8;i++){
   V h=disk(i*2.41+R(-.5,.5)),b=h.cross(Y);
   float g=R(.35,.92);
   auto frond=[&](float u){return root+h*(r*u)+Y*(r*(u*1.75-u*u*1.16)*g*1.8);};
   M leaf(mix(rgb(0x1b4413),rgb(0x98b329),R()),LEAF);
   for(int j=0;j<15;j++){
    float u=j/15.f;V q=frond(u),end=frond(u+.077);
    tri(q-b*r*.008,q+b*r*.008,end,leaf);
    for(int s:{-1,1}){
     V tip=mix(q,end,1.23f)+b*(r*s*(1-u)*.185)+Y*(.024*r);
     tri(q,tip,mix(q,end,.72f),leaf);
    }
   }
  }
 }
 for(int i=0;i<350;i++){
  float x=R(-3.4,3.4),z=R(-7,2.1),y=R(.18,5.9);
  if(z>-.54&&abs(x)<.64)continue;
  V q(x,y,z),a=disk(R(0,TAU))*R(.01,.052),b=a.cross(Y)*.68+Y*R(-.042,.061);
  M tint(0xf2a733,LEAF);blade(q,a,b*.66,tint);
 }
}
inline float gauss(float a){return expf(-a*a);}
float ridge(float x,float z,int n=7){
 float h=0,amp=.55,w=1;
 for(int i=0;i<n;i++){
  float t=1-abs(N(x,z)*2-1);t=t*t*w;
  h+=amp*t;w=sat(t*2.18f);amp*=.524;
  float u=x;x=u*1.91+z*.752+17;z=z*1.91-u*.752+4;
 }
 return h;
}
#include "basin.h"

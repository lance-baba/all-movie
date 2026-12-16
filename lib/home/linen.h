#pragma once
#include "objects.h"
namespace home {
// Unit square around a plump core. Pinch the hems before laying the piping.
void pad(V p,V d,M m,bool upright=false,float load=0){
 auto point=[&](float a,float b){
  auto sp=[](float t){return abs(t)<.000001f?0.f:copysignf(powf(abs(t),.45),t);};
  float x=sp(cos(a))*sp(cos(b)),y=sp(sin(a))*sp(cos(b)),z=sp(sin(b));
  float edge=powf(x,6)+powf(y,6);
  float wrinkle=.022*edge*(sin(25*x+3*y+z)+sin(30*y+4*x+2*z));
  float dent=expf(-4*(powf(x-.24,2)+powf(y+.06,2)));
  z=z*(1+wrinkle-.18*expf(-54*z*z))-load*dent*max(0.f,z);
  if(upright){
   z-=.073*expf(-70*(powf(abs(x)-.45,2)+y*y))*max(0.f,z);
   return p+V(x*d.x,d.y*(y+.025*sin(x*5)*y*y),d.z*(z+.04*sin(x*7+y)));
  }
  return p+V(x*d.x,d.y*z,d.z*y);
 };
 grid([&](float u,float v){return point(TAU*u,(v-.5)*PI);},m,d.x<.09?60:176,d.x<.09?28:84);
 for(float b:{-.29f,.29f}){
  for(int i=0;i<224;i++)pipe(point(i*TAU/224,b),point((i+1)*TAU/224,b),.003,m.scale(.67),7);
 }
}
void scatter(V p,float angle,M m,bool patterned){
 auto f=pose(p,.24*angle,-.25,-.25*angle);
 int slot=bind(Weave);
 // Two convex panels share a continuous cord around the edge.
 auto panel=[](float u,float v,float side){
  float x=2*u-1,y=2*v-1,k=(1-x*x)*(1-y*y);
  float pinch=.006*(sin(33*x+y*4)*powf(y,8)+sin(34*y+x*6)*powf(x,8))*min(1.f,18*k);
  return V(.205*x*(1+.063*y*y),.194*y*(1+.077*x*x)+.008*sin(4*x),
   side*(.004+.105*powf(max(0.f,k),.54)+pinch)+.018*sin(x*3+y));
 };
 for(int s:{-1,1}){
  grid([&](float u,float v){return panel(u,v,s);},M(m.c,slot),120,90);
  if(patterned)for(int j=0;j<7;j++)for(float w:{0.f,.047f})
   grid([&](float u,float v){return panel(.087+j*.132+w+u*(w?.009:.034),v,s)+Z*(.00055*s);},M(w?0xb16433:0x547a78,slot),10,90);
 }
 for(int k=0;k<4;k++){
  auto edge=[&](float t){return k<2?panel(k,t,0):panel(t,k-2,0);};
  for(int i=0;i<80;i++)pipe(edge(i/80.f),edge((i+1)/80.f),.006,M(m.c*.64,slot),9);
 }
 F=f;
}
void blanket(V at,float yaw=0){
 auto saved=pose(at,yaw,0);
 int slot=bind(Weave);
 vector<V> path={{.107,.105,0},{.1,.31,0},{.084,.642,0},{.046,.687,0},{-.06,.707,0},{-.136,.694,0},{-.158,.62,0},{-.178,.501,0},{-.26,.479,0}};
 auto cloth=[&](float u,float v){
  V p=spline(path,v),t=(spline(path,v+.001)-spline(path,v-.001)).unit();
  V n(t.y,-t.x,0);
  float fold=.016*sin(24*u+4*v)+.007*cos(49*u-v*7)+.003*sin(70*u+2*v);
  return p+Z*(.486*(u-.5)+.018*sin(7*v))+n*(.015+fold)+Y*(.046*(1-v)*(u-.6)+.005*cos(12*u));
 };
 for(int j=0;j<144;j++){
  int k=j%36;int tint=k<2?0x844331:k==4||k==32?0xc68849:k>7&&k<13?0xbc5936:0xecd6ac;
  grid([&](float u,float v){return cloth(u,(j+v)/144);},M(tint,slot),108,1);
 }
 for(int k:{0,1})for(int i=0;i<144;i++)pipe(cloth(k,i/144.f),cloth(k,(i+1)/144.f),.003,M(0xd2ab82,slot));
 for(int i=0;i<51;i++){
  V a=cloth((i+.5)/51,0);
  oval(a,{.004,.006,.004},0xc69251);
  for(int s:{-1,0,1}){
   V b=a+V(.003*sin(i),-.029,.002*s);
   pipe(a,b,.0019,0xf0d7ad,6);
   pipe(b,b+V(.008*cos(i),-.027+.01*sin(i*5),.004*s),.0019,0xf0d7ad,6,.001);
  }
 }
 F=saved;
}
}

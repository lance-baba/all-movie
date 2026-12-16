#pragma once
#include "linen.h"
namespace home {
void catchall(V at,float yaw){
 auto f=pose(at,yaw,0);
 M pot(0x51837b,bind(Pottery));
 lathe({{0,0},{.069,0},{.081,.004},{.101,.024},{.102,.03},{.097,.03},{.087,.018},{.071,.008},{0,.008}},pot);
 ring(Y*.03,X,Z,.1,.0017,0xf9d998,96);
 V c(-.02,.011,-.012);
 ring(c,X,Z,.022,.00165,chrome,60);
 for(int i=0;i<2;i++){
  M metal=i?chrome:brass;
  auto g=pose(c+V(.02*i,.002*i,.022-.02*i),.36+1.1*i,0);
  ring(Z*.008,X,Z,.01,.0034,metal);
  box(Z*.031,{.01,.003,.032},metal);
  for(int j=0;j<4;j++)box({.006,0,.026+j*.006},{.003+j%2*.004,.002,.004},metal);
  F=g;
 }
 auto g=pose(c-X*.022,-2.68,0);
 pad(Z*.025,{.014,.004,.033},M(0xb05a35,bind(Hide)));
 oval(Z*.004+Y*.004,{.004,.0015,.004},brass);
 F=g;F=f;
}
void tote(V hook,float yaw=0){
 auto f=pose(hook,yaw,0);
 int slot=bind(Weave);
 M body(0xf5d7a7,slot),trim(0x905133,slot);
 auto panel=[](float u,float v,float s){
  float x=2*u-1;
  return V(.177*x*(1-.09*v)+.012*sin(4*v)+.008*v,-.743+.431*v+.021*x*x+.033*abs(x)*v,
   s*(.014+(.054-.039*v)*(1-x*x)+.009*sin(14*x+v*4))-.028*v);
 };
 for(int s:{-1,1}){
  for(int j=0;j<3;j++)grid([&](float u,float v){
   float cut[]={0,.19,.954,1};return panel(u,cut[j]+v*(cut[j+1]-cut[j]),s);
  },j==1?body:trim,70,32);
  if(s==1)for(int i=0;i<2;i++)grid([&](float u,float v){return panel(i,u,2*v-1);},body,40,4);
  for(int j:{-1,1}){
   V a=panel(.5+.303*j,.84,s);
   form({a,a+Y*.073,V(.053*j,-.125,.006*s),V(.011*j,0,.004*s),V(0,.008,0)},
   {.012,.012,.012,.012,.012},trim,Z,.32,10,30);
  }
 }
 grid([&](float u,float v){return panel(u,0,2*v-1);},trim,72,12);
 auto pocket=[&](float u,float v){return panel(.26+.46*u,.29+.39*v,1)+Z*(.006+.01*v*sin(PI*u));};
 grid(pocket,M(0x497774,slot),44,28);
 for(int i=0;i<30;i++)pipe(pocket(i/30.f,.945),pocket((i+.57)/30,.945),.001,0xf4d5ad);
 box(pocket(.75,.83),{.041,.023,.004},0xefcc8d);
 F=f;
}
void slide(V at,float yaw,int tint,int slot){
 auto f=pose(at,yaw,0);
 pad(Y*.01,{.054,.01,.132},M(0xd5b887,slot));
 pad(Y*.021,{.053,.006,.131},M(0x64412c,slot));
 auto upper=[](float u,float v){
  float a=u*PI;
  return V(.054*cos(a),.018+(.065-.012*v)*sin(a),.007+.09*v-.009*cos(2*a));
 };
 grid(upper,M(tint,slot),42,20);
 for(int j:{0,1})for(int i=0;i<42;i++)pipe(upper(i/42.f,j),upper((i+1)/42.f,j),.0023,0xeacfa3);
 F=f;
}
void outlet(V p,V end){
 box(p,{.086,.086,.012},0xe7ded1);
 box(p+Z*.02,{.032,.032,.036},0x504737);
 form({p+Z*.038,p+V(0,-.024,.062),p+V(-.023,-.18,.074),end+V(.04,-.12,-.153),end-Z*.07,end},
 {.004,.003,.003,.003,.003,.004},0x312f2c,X,1,9,80);
}
}

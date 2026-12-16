#pragma once
#include "objects.h"
namespace home {
void book(V at,float yaw,int color=0x254e51){
 auto f=pose(at,yaw,0);M cover(color,FIBRE);int paper=bind(Paper);
 for(float y:{.0015f,.0235f})box(Y*y,{.235,.003,.275},cover);
 box({0,.0125,0},{.228,.019,.269},M(0xeadfc9,paper));
 box({-.114,.0125,0},{.007,.021,.275},cover);
 for(int i=0;i<12;i++){
  float h=.004+i*.00148;
  box({0,h,.1346},{.225,.00024,.00043},0xc0aa96);
  box({.1141,h,0},{.0004,.00024,.267},0xc0aa96);
 }
 for(float z:{-.098f,.098f})box({-.1176,.012,z},{.0006,.022,.002},0xd7ae69);
 F=f;
}
void journal(V at,float yaw){
 auto f=pose(at,yaw,0);
 M paper(0xfff4d7,bind(Paper));
 box(Y*.0015,{.292,.003,.204},0xba5832);
 for(int s:{-1,1}){
  auto pt=[&](float u,float v,float amount){
   float h=.003+amount*(.005+.008*sin(u*PI)+.005*(1-exp(-u*19))+.002*v*v*u);
   return V(s*u*(.139+.002*amount),h,(v-.5)*.198);
  };
  for(int i=0;i<=10;i++)grid([&](float u,float v){return pt(u,v,i*.1);},i==10?paper:paper.scale(.78+.022*i),45,6);
  auto patch=[&](float x,float z,float w,float l,M m){
   grid([&](float u,float v){return pt(x+w*u,z+l*v,1)+Y*.00026;},m,24,2);
  };
  if(s<0){
   patch(.09,.09,.81,.52,0xd7e4cf);
   for(int j=0;j<3;j++)grid([&](float u,float v){
    float ridge=.29+.082*j+.054*sin(4*u+j*1.84);
    return pt(.09+.81*u,ridge+(.61-ridge)*v,1)+Y*(.00055+j*.00024);
   },j==0?0xe5a44e:j==1?0x689184:0x19484c,36,5);
   for(int i=0;i<7;i++)patch(.125+.07*(i%3),.66+.031*i,.765-.07*(i%3),.005,0x675841);
  }else{
   patch(.115,.097,.35,.018,0xbc5225);
   for(int i=0;i<23;i++)if(i!=7&&i!=14)
    patch(.115,.175+i*.031,(i%7==6?.45:.74)-.008*(i%4),.0046,0x443d39);
   patch(.74,.926,.108,.006,0xa94926);
  }
 }
 stroke3({0,.009,0},{-.014,.008,.142},{-.04,-.017,.157},.0038,0xb73925,.0038);
 F=f;
}
void remote(V at,float yaw){
 auto f=pose(at,yaw,0);
 M shell(0x34353b,bind(Grain));
 auto body=[](float u,float v){
  float a=TAU*u,b=PI*(v-.5);
  auto sp=[](float v){return copysign(powf(abs(v),.2),v);};
  return V(.027*sp(cos(a))*sp(cos(b)),.011+.011*sp(sin(b)),.094*sp(sin(a))*sp(cos(b)));
 };
 grid(body,shell,88,40);
 for(int i=0;i<112;i++)pipe(body(i/112.f,.5),body((i+1)/112.f,.5),.00065,0x0f1215);
 for(int i=0;i<3;i++)for(int j=0;j<4;j++){
  V p((i-1)*.014,.022,.014+.015*j);
  oval(p,{.0053,.0021,.0051},0x151619,20);
  box(p+Y*.0021,{.0034,.00036,.00087},0xdfdcce);
 }
 V c(0,.022,-.027);
 ring(c,X,Z,.014,.0033,0x82858a,50);
 pipe(c,c+Y*.003,.0091,0x16181a,32);
 V p(-.014,.022,-.069);
 oval(p,{.0057,.002,.0057},0xb93627,20);
 ring(p+Y*.002,X,Z,.00255,.00041,0xffffff,20);
 box({.009,.022,-.069},{.015,.003,.006},0x16191b);
 F=f;
}
}

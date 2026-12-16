#pragma once
#include "surface.h"
namespace home {
inline V polar(float a){return V(cos(a),0,sin(a));}
// Revolved profile (radius, height), including the interior where visible.
void lathe(initializer_list<pair<float,float>> path,M mat,int count=100){
 auto edge=path.begin();
 for(auto b=edge+1;b!=path.end();++b,++edge){
  for(int i=0;i<count;i++){
   V u=polar(i*TAU/count),v=polar((i+1)*TAU/count);
   quad(u*edge->first+Y*edge->second,v*edge->first+Y*edge->second,v*b->first+Y*b->second,u*b->first+Y*b->second,mat);
  }
 }
}
void shootLeaf(V root,V dir,V side,float h,M m){
 auto blade=[&](float u,float v){
  float k=sin(PI*u);return root+dir*u+side*(k*(v-.5))+Y*(k*h*(1+.36*abs(v-.5)));
 };
 grid(blade,m,20,8);
 for(int i=0;i<12;i++)pipe(blade(i/12.f,.5)+Y*.00027,blade((i+1)/12.f,.5)+Y*.00027,.0004,m.scale(1.52),5);
}
// Origin is the centre of the underside. The liquid is a separate surface.
void mug(V at,float yaw=0,float fill=.074,int tint=0x297972){
 auto saved=pose(at,yaw,0);
 int ceramic=bind(Glaze);
 M glaze(tint,ceramic),bone(0xf8e8cb,ceramic);
 lathe({{0,.002},{.024,.002},{.025,0},{.03,0},{.031,.003},{.036,.005},{.039,.011},{.043,.028},{.044,.086},{.043,.09}},glaze,152);
 lathe({{.043,.09},{.042,.091},{.040,.091},{.039,.089},{.039,.026},{.033,.012},{0,.01}},bone,152);
 for(int j=0;j<4;j++)ring(Y*(.018+.0028*j),X,Z,.0406+.00048*j,.0008,glaze.scale(.72),112);
 form({{-.04,.073,0},{-.061,.074,0},{-.076,.063,0},{-.074,.045,0},{-.06,.03,0},{-.039,.024,0}},
 {.009,.0068,.006,.0062,.0068,.009},glaze,Z,1.15,32,50);
 for(float y:{.024f,.072f})oval({-.041,y,0},{.008,.009,.011},glaze,32);
 ring(Y*.0898,X,Z,.0425,.00086,M(0xb6824c,ceramic),130);
 if(fill>0){
  float l=clamp(fill,.029f,.084f);
  lathe({{0,l},{.036,l},{.038,l+.0005},{.0393,l+.0018}},M(0x814426,METAL),132);
  ring(Y*(l+.00045),X,Z,.0376,.00065,0xad6732,100);
  for(int i=0;i<175;i++){
   float q=i*.52+.13*sin(i),a=1.63+sin(q)*1.4;
   V p=polar(a)*(.036-.0032*abs(cos(i*4.1)))+Y*(l+.00018);
   oval(p,{.00071,.00021,.00062},i%3?0xc68e51:0x905422,7);
  }
 }
 F=saved;
}
void coaster(V at){
 auto f=place(at);
 pipe({},Y*.005,.077,0x895436,80);
 for(int j=1;j<26;j++)ring(Y*.005,X,Z,.0029*j,.00149,j%3?0xc79867:0xae7145,84);
 F=f;
}
void mandarin(V at,float radius,int variant=0){
 auto f=pose(at,variant*2.43,0);
 M peel(variant%2?0xf58c16:0xff9c15,bind(Peel));
 grid([&](float u,float v){
  float a=TAU*u,b=(v-.5)*PI,s=sin(b),r=cos(b);
  float d=r*(1+.009*sin(9*a)*s*s+.009*cos(4*a+variant)+.004*sin(23*b+a*3));
  return (polar(a)*d+Y*(s*(.895-.128*exp(-r*r*28)+.008*cos(7*a)*r)))*radius;
 },peel,112,72);
 V t=Y*(radius*.776);
 for(int j=0;j<6;j++){
  auto v=pose(t,j*TAU/6,-.36);
  oval(Z*(.087*radius),V(.078,.018,.135)*radius,0x627531,16);F=v;
 }
 pipe(t,t+Y*(.109*radius),radius*.047,0x735027,12,radius*.035);
 if(variant==1)shootLeaf(t+Y*.004,{.045,.013,-.015},{.007,0,.022},.008,0x4e842d);
 F=f;
}
void fruitBowl(V at){
 auto f=place(at);
 M glaze(0xf1e5c8,bind(Glaze));
 lathe({{0,0},{.067,0},{.069,.004},{.085,.009},{.108,.024},{.125,.044},{.125,.047},{.123,.048},{.116,.044},{.106,.032},{.079,.016},{.058,.012},{0,.011}},glaze);
 ring(Y*.046,X,Z,.124,.0016,0x315d69,100);
 mandarin({-.048,.052,-.021},.041,1);
 mandarin({.039,.056,-.026},.044,0);
 mandarin({-.002,.056,.055},.043,3);
 mandarin({-.002,.118,.001},.039,2);
 F=f;
}
void peelStrip(V at,float yaw){
 auto f=pose(at,yaw,0);
 int peel=bind(Peel);
 for(int k=0;k<2;k++)grid([&](float u,float v){
  float a=u*4.65,r=.025+.01*u+.018*(v-.5)*(1+.09*sin(19*u));
  return polar(a)*r+Y*(.0006+.0028*k+.009*sin(a)*sin(a)+.009*powf(u,12)+.002*abs(v-.5));
 },k?M(0xffe1a3):M(0xf49310,peel),60,12);
 for(int k=0;k<2;k++)grid([&](float u,float v){
  float a=u*4.65,r=.025+.01*u+.018*(k-.5)*(1+.09*sin(19*u));
  return polar(a)*r+Y*(.0016+.0028*v+.009*sin(a)*sin(a)+.009*powf(u,12));
 },M(0xf49310,peel),60,2);
 F=f;
}
}

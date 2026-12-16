#pragma once
#include "paper.h"
namespace home {
void planter(V p){
 auto f=place(p);
 int ceramic=bind(Pottery);
 lathe({{0,0},{.053,0},{.06,.005},{.061,.009},{.061,.014},{.051,.015},{.05,.017},{.058,.093},{.06,.096},{.06,.1},{.054,.1},{.05,.079}},M(0xe8c8a6,ceramic));
 for(int i=0;i<5;i++)ring(Y*(.026+.013*i),X,Z,.0526+i*.0014,.00095,M(0xbe865f,ceramic),80);
 pipe(Y*.079,Y*.084,.051,0x39241a,60);
 for(int i=0;i<48;i++)oval(polar(i*2.4)*(.046*sqrt((i+.5)/48.))+Y*.084,{.0035,.002,.003},i%3?0x634535:0x997258,8);
 for(int i=0;i<8;i++){
  V u=polar(i*2.4),a=Y*.082,b=a+Y*(.092+.068*sin(i*2.44))+u*.074;
  pipe(a,b,.0015,0x435a28,7,.0009);
  for(int j=0;j<4;j++){
   V dir=polar(i*2.4+.83*j);
   shootLeaf(mix(a,b,.49+.17*j),dir*.057+Y*(.018*cos(j*4)),dir.cross(Y)*.036,.014,j%2?0x699331:0x477433);
  }
 }
 F=f;
}
void top(V p){
 auto f=place(p);
 auto ellipse=place({},X*1.57,Y,Z);
 lathe({{0,0},{.442,0},{.451,.006},{.454,.012},{.454,.042},{.452,.047},{.446,.049},{0,.049}},M(0x995d38,bind(Board)),180);F=ellipse;
 ring(Y*.011,X*1.57,Z,.454,.0017,0x583118,160);
 F=f;
}
void arrangement(V p){
 auto f=place(p);
 planter({-.354,0,-.118});
 coaster({-.22,0,.18});mug({-.22,.0066,.18},-.58);
 fruitBowl({.124,0,.156});peelStrip({-.063,0,.234},-.9);
 book({.22,0,-.128},-.045);book({.224,.025,-.129},.025,0xb9753c);
 journal({.213,.05,-.126},.085);
 remote({.397,0,.127},.37);
 F=f;
}
}

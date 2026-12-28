#pragma once
#include "../../films/one-hug-final/cat.h"
namespace kit {
// Cat is seated in local +Z, feet based at Y=0. Keep the original face identity.
void sitting(V at,float yaw,float look,float pitch){
 auto origin=pose(at,yaw,0);unsigned save=seed;seed=108753;
 coat({0,.106,-.056},{.101,.106,.112},creamFur,.018,14700,{0,-.47,-1});
 coat({0,.183,-.008},{.091,.131,.092},pelt,.016,16600,{0,-1,-.4});
 coat({0,.236,.038},{.083,.103,.079},snow,.018,15200,{0,-1,.09});
 coat({0,.288,.052},{.061,.072,.066},pelt,.016,7200,{0,-1,.12});
 for(float s:{-1.f,1.f}){
  coat({s*.066,.081,-.037},{.053,.078,.086},pelt,.014,7200,{s*.4,-.55,-1});
  oval({s*.087,.021,.017},{.027,.021,.051},creamFur,38);
  V paw(s*.039,.022,.126+.009*s);
  vector<V> a={{s*.057,.245,.032},{s*.059,.166,.048},{s*.042,.089,.098},paw-Z*.018};
  vector<float> w={.039,.029,.022,.021};
  form(a,w,snow,X,1,36,28,.0006);
  for(int j=0;j<2300;j++){
   float t=R();V v=turn(R(0,TAU));
   guard(spline(a,t)+v*(spline(w,t)-.001),(-Y+v*.39+ball()*.13)*R(.005,.014),v.cross(Y),.00076,snow.scale(R(.76,1.07)));
  }
  coat(paw,{.024,.022,.035},snow,.004,1060,{0,-.6,.7});
  for(int i=-1;i<=1;i++)oval(paw+V(i*.012,-.006,.024-.003*abs(i)),{.01,.013,.014},snow,22);
 }
 vector<V> arc={{.063,.077,-.119},{.146,.043,-.116},{.174,.037,-.029},{.16,.034,.058},{.122,.033,.127},{.089,.027,.172}};
 vector<float> radii={.026,.031,.032,.029,.027,.016};
 form(arc,radii,creamFur,Y,1,24,45);
 for(int j=0;j<13900;j++){
  float t=R(),phi=R(0,TAU);V tangent=(spline(arc,t+.002)-spline(arc,t-.002)).unit();
  V u=tangent.cross(Y).unit(),v=tangent.cross(u),d=u*cos(phi)+v*sin(phi);
  V start=spline(arc,t)+d*(spline(radii,t)-.002);
  V flow=(tangent+d*.85+ball()*.21)*R(.012,.026);
  flow.y=max(flow.y,-start.y+.001f);
  guard(start,flow,d.cross(tangent),.0011,creamFur.scale(R(.73,1.07)));
 }
 auto hd=pose({0,.344,.083},look,pitch,.045);catFace();
 // Fill the sockets and root of each ear for reverse and downward close-ups.
 for(float side:{-1.f,1.f}){
  auto socket=pose({.026*side,.004,.0509},.28*side,.02,.18*side);
  oval({0,0,-.0083},{.022,.019,.0128},pelt,48);
  F=socket;
  coat({.066*side,.017,.024},{.014,.015,.023},pelt,.007,1120,{side,-.5,-.31});
  form({{.071*side,.016,.042},{.07*side,.023,.04},{.068*side,.035,.031},{.066*side,.056,.016}},
       {.0065,.0085,.006,.003},pelt,Z,.96,20,20);
 }
 F=hd;
 seed=save;F=origin;
}
}

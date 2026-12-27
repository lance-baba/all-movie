float t,voice[2]={},syllable[2]={};
float span(float,float,float=.32){return 0;}
float pulse(float p,float a){return sinf(t*TAU/p+a);}
float beat(float u,float d){return gauss((t-u)/d);}
float checkPartner(){return frame>=504?.66f*(1-smooth(sat((t+.8f)/.65f))+smooth(sat((t-4.03f)/.73f))):0;}
float reaction(){return 0;}
#include "cast.h"
const M spice(0xc55431,WOOL),ink(0x125866,WOOL);
void body(V s,int id,bool duo,float lean){
 M cloth=id?spice:ink;
 V at=s*.001f;
 auto save=pose(at,PI+(frame<216?-.345f:frame<360?.419f:0),lean);
 place(-Y*1.356);
 player(id?2:0);
 pipe(Y*1.406,Y*1.61,.059,flesh,28);
 form({Y*.76,Y*.98,Y*1.12,Y*1.29,Y*1.385,Y*1.419,Y*1.456},{.171,.181,.168,.193,.211,.174,.076},cloth,X,.66,40,45,.004);
 for(int i=0;i<4;i++){float h=1.434+i*.016;pipe(Y*h,Y*(h+.017),.086-i*.0011,id?ivory:ink,36);}
 for(int j:{-1,1}){
  V shoulder=V(.181*j,1.356,0);
  oval(shoulder,{.075,.071,.08},cloth,24);
  if(duo&&j==(id?-1:1)){
   V e=shoulder+V(.077*j,-.29,.024);
   form({shoulder,e,e+V(-.036*j,-.21,.026)},{.064,.053,.041},cloth,X,.96,24,32,.003);
  }
 }
 F=save;
}

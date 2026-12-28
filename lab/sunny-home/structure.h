// Room perimeter, openings and fixed joinery. Metres, no camera-dependent hiding.
constexpr float ceilY=2.90;
const M fog(0xdde7dc,PLASTER), sand(0xf9ecd8,PLASTER), blue(0x3c706c,KPAINT), clay(0xb66a48,LINEN);
bool atlas=false;
void segment(float a,float b,float z,float low,float high,M m,float d=.12){
 if(b-a>.001)box({(a+b)/2,(low+high)/2,z},{b-a,high-low,d},m);
}
void solid(float a,float b,M m=sand){
 segment(a,b,0,0,ceilY,m);
 segment(a,b,0,0,.098,porcelain,.154);
 segment(a,b,0,2.811,2.9,porcelain,.165);
}
void opening(float a,float b,float lo,float hi,M m=sand,float head=2.29){
 solid(a,lo,m);solid(hi,b,m);
 segment(lo,hi,0,head,ceilY,m);
 for(float x:{lo,hi})box({x,head/2,0},{.06,head,.182},ashWood);
 segment(lo-.032,hi+.032,0,head-.025,head+.031,ashWood,.182);
}
void windowBay(float a,float b,float lo,float hi,float sill,int bars,bool blind=false){
 solid(a,lo);solid(hi,b);
 segment(lo,hi,0,0,sill,sand);
 segment(lo,hi,0,2.62,ceilY,sand);
 float mid=.5*(lo+hi),yc=.5*(sill+2.62),h=2.62-sill,w=hi-lo;
 M rail=blind?kOak:charcoal;
 panel({mid,yc,0},X*w,Y*h,M(0x526370,GLASS));
 for(int j=0;j<=bars;j++)box({lo+w*j/bars,yc,0},{.043,h,.106},rail);
 for(float y:{sill,2.177f,2.62f})box({mid,y,0},{w,.042,.11},rail);
 box({mid,sill,.037},{w+.138,.061,.241},ashWood);
 if(blind){
  for(int j=0;j<12;j++){auto f=pose({mid,2.617-.033*j,.129},0,.46);box({},{w,.007,.063},ashWood);F=f;}
  for(int s:{-1,1})pipe({mid+s*w*.34,2.211,.13},{mid+s*w*.34,2.627,.13},.002,porcelain);
 }else{
  pipe({lo-.21,2.717,.129},{hi+.21,2.717,.129},.015,brass,24);
  for(int s:{-1,1}){
   float x=mid+s*(w*.5-.067);
   for(int j=-4;j<=4;j++)ring({x+j*.048,2.706,.129},Y,Z,.027,.004,brass,16);
   grid([&](float u,float v){
    return V(x+(u-.5)*(.562-.1*v),.034+v*2.65+.009*sin(27*u),.158+.051*sin(15*PI*u+v*.5)+.01*cos(u*97+v*.3));},M(0xfaf1e1,LINEN),154,28);
  }
 }
}
void flatDoor(float width,bool entrance){
 M varn(entrance?0x996339:0xd6aa7a,OAK);
 box({0,1.126,0},{width,2.252,.053},varn);
 for(int s:{-1,1}){
  if(entrance){
   for(int j=0;j<5;j++)box({0,.33+.386*j,s*.027},{width,.005,.003},ebony);
   pipe({0,1.525,.026*s},{0,1.525,.036*s},.015,brass,20);
  }else{
   trim({0,1.13,.031*s},width-.19,1.98,.019,ashWood);
  }
  V a(width/2-.103,1.04,.028*s);
  box(a,{.059,.195,.018},charcoal);
  pipe(a,a+Z*(.068*s),.018,charcoal,20);
  pipe(a+Z*(.068*s),a+Z*(.068*s)-X*.145,.014,charcoal,18);
 }
}
void yard(){
#include "../kitchen/garden.h"
}
void house(){
 // Continuous floor and shared wall coordinates. Keep ceiling for all eye-level shots.
 box({0,-.092,-.85},{11.47,.134,10.56},walnut);
 for(int j=0;j<60;j++)for(int i=0;i<9;i++){
  float x=-6.88+1.447*i+.357*(j%4);
  float a=max(-5.677f,x),b=min(5.677f,x+1.445f);
  if(b-a>.002)box({(a+b)*.5,-.0125,-5.967+.1735*j},{b-a,.025,.1724},M(0xd7b18b,WOOD).scale(R(.85,1.08)));
 }
 if(!atlas)box({0,2.96,-.85},{11.47,.12,10.56},milk);
 auto f=place({0,0,-6.06});
 solid(-5.71,-.30);windowBay(-.30,5.71,-.025,2.082,.075,3);F=f;
 f=pose({-5.66,0,0},PI/2,0);
 windowBay(2.15,6.07,2.75,5.04,1.05,3,true);
 windowBay(-1.4,2.15,-.92,1.72,.53,3);
 windowBay(-4.36,-1.4,-3.72,-1.94,1.19,2,true);F=f;
 f=pose({5.66,0,0},-PI/2,0);
 windowBay(-6.07,-.50,-4.26,-1.17,.477,4);
 windowBay(-.50,4.36,1.36,3.75,.69,3);F=f;
 f=place({0,0,4.36});
 solid(-5.70,-2.93);windowBay(-2.93,-.31,-1.986,-.75,1.52,2,true);
 opening(-.31,1.58,.022,1.207);solid(1.58,5.7);
 auto e=place({.6145,0,0});flatDoor(1.117,true);F=e;F=f;
 // Between dining, kitchen and lounge. A pair of fixed sidelights.
 f=place({0,0,-2.15});
 opening(-5.61,-.31,-5.276,-.749,sand,2.47);
 for(float x:{-4.75f,-1.275f}){
  panel({x,1.225,0},X*1.018,Y*2.45,M(0x607575,GLASS));
  for(int i:{-1,1})box({x+i*.497,1.222,0},{.029,2.45,.055},charcoal);
  for(float y:{.034f,1.914f,2.422f})box({x,y,0},{1.017,.027,.057},charcoal);
 }
 F=f;
 f=pose({-.31,0,0},-PI/2,0);solid(-6,-2.15,fog);
 opening(1.4,4.3,1.827,2.845,fog);F=f;
 f=place({0,0,1.4});opening(-5.61,-.31,-4.084,-3.11);F=f;
 f=pose({-2.89,0,0},-PI/2,0);solid(1.4,4.3);F=f;
 f=place({0,0,-.5});solid(1.56,5.61,fog);F=f;
 f=pose({1.56,0,0},-PI/2,0);opening(-.5,4.3,-.24,.85,fog);F=f;
 // Sliding leaves stowed beside the openings, not in the walk path.
 for(int i=0;i<3;i++){
  auto q=pose(i==0?V(1.66,0,1.35):i==1?V(-.405,0,3.33):V(-4.568,0,1.5),i==2?0:-PI/2,0);
  flatDoor(i==2?.95:1.04,false);box({0,2.31,0},{2.1,.043,.04},walnut);F=q;
 }
 if(!atlas){
  f=place({0,0,-1.35});yard();F=f;
  f=pose({-.86,0,.88},PI/2,0);yard();F=f;
  f=pose({1.44,0,0},-PI/2,0);yard();F=f;
 }
}

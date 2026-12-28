#include "../../lab/garnish-kit/meal.h"
#include "../../lab/cherry-kit/fruit.h"
#include "../../lab/cherry-kit/mill.h"
using namespace stonefruit;
const M knit(0x264755,WOOL),band(0x162a38,WOOL), cinnamon(0xc05c3f,WOOL);
const V origin(0,.934,.12), mill(-.054,0,-.018),rawBowl(-.366,0,-.079),catcher(.129,0,.116),saucer(-.348,0,.156);
float S(float a,float b){return smooth(sat((frame-a)/(b-a)));}
float bump(float a,float w){return gauss((frame-a)/w);}
int taps[]={82,106,120,130,140,149,158,170,230,237};
float stroke(){
 float x=0;
 for(int k:taps)x+=(S(k-4,k)-S(k,k+4));
 return x;
}
void dish(V p,float size,M glaze){
 auto f=place(p,X*size,Y*size,Z*size);
 home::lathe({{.0,.002},{.038,.002},{.039,0},{.043,0},{.044,.005},{.051,.009},{.066,.021},{.077,.035},{.086,.052},{.091,.069},{.09,.071},{.088,.07},{.083,.055},{.07,.03},{.035,.009},{0,.008}},glaze,112);
 home::lathe({{.088,.070},{.082,.053},{.069,.028},{.03,.01},{0,.009}},garnish::rice,112);
 ring(Y*.0704,X,Z,.0897,.0016,garnish::rice,96);
 ring(Y*.064,X,Z,.0898,.00075,garnish::rice,96);
 ring(Y*.009,X,Z,.051,.0009,garnish::rice,96);
 F=f;
}
V pack(int i){
 int band= i<1?0:i<7?1:i<17?2:i<24?3:i<35?4:5;
 int count[]={1,6,10,7,11,5},first[]={0,1,7,17,24,35};
 float r[]={0,.032,.054,.037,.062,.028},h[]={.024,.029,.046,.062,.077,.091};
 float a=(i-first[band])*TAU/count[band]+.41*band;
 return disk(a)*(r[band]+.002*sin(1.3*i))+Y*(h[band]+.001*sin(2.76*i));
}
void bowlfruit(int n,bool clean){
 V center=clean?catcher:rawBowl;
 for(int i=0;i<n;i++)cherry(center+pack(i),i,clean,i*.6,.7*sin(i*4.13),30);
}
V dropSpot(int j){
 float a=j*2.39996f+.8;
 float rad=j==0?.01:sqrtf((j%23+.35)/23.f)*.049;
 return V(-.014+rad*cosf(a),.031+.002*garnish::rng(j)+.011*(j/23),.003+.70*rad*sinf(a));
}
void process(){
 int start=frame<135?0:4,end=frame<135?4:7;
 int before=frame<135?0:34;
 
 float q=0.f;
 for(int i=start;i<end;i++){
   q+=S(taps[i]+3,taps[i]+9);

 }
 int left=frame<135?6:3;
 int raw=frame<135?31:0;
 bowlfruit(raw,false);bowlfruit(before,true);
 auto f=place(mill);
 pitter(stroke());
 for(int i=0;i<before;i++)pit(dropSpot(i),i);
 for(int j=0;j<left;j++){
  int id=start+j;
  float u=id<end?frame-taps[id]:-200;
  if(u<=2){
   float dist=.033*max(0.f,j-q);
   V p=feed(dist);
   cherry(p,j+1,u>=0,.32*j,.5f*min(1.f,dist*7),54);
  }else{
   V goal=catcher+pack(before+j)-mill;
   float r=sat((u-2.f)/4.5f);
   float a=r*(.63f+.37f*r);
   float b=sat((u-6.5f)/2.15f);
   V p=slide(a);
   if(u>6.5f){
    // The rim is crossed on a shallow ballistic arc, followed by a damped bounce.
    V landing=goal+V(-.006,.0,-.004);
    p=mix(slide(1),landing,b)+V(.006,0,.004)*S(taps[id]+8.65,taps[id]+10.2);
    float after=max(0.f,u-8.65f);
    float bounce=after<1.45f?.0085f*sin(PI*after/1.45f):after<2.35f?.0024f*sin(PI*(after-1.45f)/.9f):0;
    p.y=mix(slide(1).y,goal.y,b*(.15+.85*b))+bounce;
   }
   cherry(p,j+1,true,j*.32,-.76*min(u-2,7.f)-.24*S(taps[id]+9,taps[id]+10.5),54);
  }
  if(u>=0){
   V goal=dropSpot(before+j);
   float span=id==0?4.f:2.38f;
   float b=sat(u/span),c=sat((u-span)/3.f);
   V p(.004*b,.142f-(.142f-goal.y)*b*(.12+.88*b),.011*b);
   p=mix(p,goal,c)+Y*(.010*sin(PI*c)+.0028*sin(PI*sat((u-span-3.f)/1.4f)));
   pit(p,.9*j+.93*min(5.f,u));
  }
 }
 F=f;
}
// Unassisted first fruit. Each hand retains its half as the stone comes free.
V handFruit(){return origin+saucer+Y*(.094+.016*S(0,5)-.064*S(11,19));}
float split(){return .0001+.036*S(1,11)-.018*S(13,19);}
void halves(){
 V p=handFruit();
 float apart=split();
 for(int s:{-1,1}){
  auto f=pose(p+X*(apart*s),s*.48*S(2,12),-.21,-s*.13);
  grid([&](float u,float v){
   float a=u*TAU,b=v*PI*.5;
   return V(.016*s*sin(b),.015*cos(a)*cos(b),.0155*sin(a)*cos(b));
  },M(0xb70821,ENAMEL),44,20);
  // Irregular, recessed pit socket and radial fibres on the cut face.
  auto slice=[&](float u,float v){
   float a=u*TAU,rr=.015*v*(1+.034*sinf(9*a)*(1-v));
   float wall=.0062*(1-smooth(sat((v-.24f)/.26f)));
   return V(s*(wall-.00032+.00029*cosf(17*a)*sin(PI*v)),rr*cosf(a),rr*1.028*sin(a));
  };
  for(int j=0;j<6;j++){
   int color[]={0x6b0714,0x991321,0xee4832,0xd7292b,0xf44a3c,0xad1424};
   grid([&](float u,float v){return slice(u,(j+v)/6);},color[j],62,6);
  }
  for(int j=0;j<35;j++){
   float a=(j+.24*sin(2*j))/35;
   V d=X*(-s*.00018);
   stroke3(slice(a,.46)+d,slice(a+.01,.64)+d,slice(a+.005,.8+.1*sin(j))+d,.000165,j%4?0xf66d4a:0xff9966,.00003,6);
  }
  F=f;
 }
 float b=sat((frame-6)/2.64f);
 V q=origin+saucer+Y*.012;
 // Held in the right half until it releases.
 V stuck=V((apart-.002)*(.94-.76*b),-.002,.003);
 pit(mix(p+stuck,q,b*b)+Y*.009*bump(10,.67),.67*min(12.f,frame));
}
void counter(){
 for(int j:{-1,1})for(int k:{-1,1})box(origin+V(.57*j,-.46,.27*k),{.075,.92,.075},kOak);
 box(origin-Y*.071,{1.238,.094,.619},walnut);
 box(origin-Y*.034,{1.34,.068,.704},M(0xb48254,OAK));
 auto f=place(origin);
 dish(rawBowl,1,garnish::teal);
 dish(saucer,.545,garnish::persimmon);
 dish(catcher,1,garnish::teal);
 if(frame>=18){
  pit(saucer+Y*.012,.64);
  for(int s:{-1,1})oval(saucer+V(.018*s,.012,.004),{.012,.0077,.014},M(0xb91126,ENAMEL),22);
 }
 auto g=pose({.303,0,-.086},.22,0);
 for(int i=0;i<17;i++)for(int j=0;j<26;j++){
  V p(-.094+i*.011,.0034,-.143+j*.011);
  int c=((i%4)<2)+((j%4)<2);
  box(p,{.0111,.006,.0111},M(c==2?0x286e70:c==1?0x89bfaf:0xffeed2,LINEN));
 }
 F=g;
 process();
 F=f;
 if(frame<18)halves();
}

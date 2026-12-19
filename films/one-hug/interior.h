// Layers in metres. Camera looks along negative Z.
V orbit(V){return {};}
const int VARNISH=25, LINEN=26, PLASTER=27;
const M creamWall(0xf1dcca,PLASTER),jade(0x49706b,PLASTER),walnut(0x875034,WOOD),ebony(0x492922,WOOD),gilt(0xe3ac54,METAL),ruby(0xc31e24,LINEN),ivory(0xffedcb,LINEN);
#include "shapes.h"
void surfaces(int &k,V&c,V&n,V p){
 if(k==WOOL||k==SATIN){
  float grain=N(p.x*813+p.z*512,p.y*822);
  float thread=.5f+.5f*cosf(3480*(p.x-.57f*p.y+.32f*p.z));
  c=c*(.83f+.24f*grain+.105f*thread);
  if(k==SATIN)c=c*(.84f+.56f*abs(n.y)+.37f*abs(n.x));
  k=PLAIN;
 }else if(k==SKIN){
  c=c*(.963f+.075f*N(p.x*720+p.z*428,p.y*858));k=PLAIN;
 }else if(k==FIBRE){
  c=c*(.65f+.19f*N(p.x*557+p.y*125,p.z*128+p.y*103)+.04f*N(p.z*410,p.y*576));
  k=PLAIN;
 }else if(k==VARNISH){
  float g=fb(p.x*.97f,p.z*47+N(p.x*.28,p.z*3)*3,5);
  c=c*(.46+1.1*g);n=(n+V(0,0,.032*(g-.5))).unit();k=METAL;
 }else if(k==LINEN){
  c=c*(.81+.26*N(p.x*570+p.z*210,p.y*652)+.086*cosf((p.x+p.z)*1980));k=PLAIN;
 }else if(k==PLASTER){
  c=c*(.83+.29*fb(p.x*3+p.z,p.y*3)+.065*N(p.x*219,p.y*350));k=PLAIN;
 }
}
void trim(V p,float w,float h,float r,M m){
 for(int s:{-1,1}){
  box(p+X*(s*w*.5),V(r,h+r,r),m);
  box(p+Y*(s*h*.5),V(w,r,r),m);
 }
}
void rose(V p,float size,M m){
 for(int i=0;i<26;i++){
  float a=i*2.4f,r=.007+i*.0018f;
  V u=disk(a),v=u.cross(Y);
  V ctr=p+(u*r+Y*(.026-r*.44))*size;
  for(int j=-5;j<5;j++)for(int h=0;h<4;h++){
   auto petal=[&](float x,float y){
    return ctr+(v*(r*.88*x)+u*(y*y*r*.49-x*x*r*.31)+Y*(y*.044f-.02-x*x*.008))*size;};
   quad(petal(.2*j,.25*h),petal(.2*(j+1),.25*h),petal(.2*(j+1),.25*(h+1)),petal(.2*j,.25*(h+1)),m.scale(.65+i*.019));
  }
 }
}
void flowers(V p,float sc){
 Frame old=place(p,X*sc,Y*sc,Z*sc);
 for(int i=0;i<14;i++){
  float y=i*.017f;
  float r=.056+.056*sin(PI*i/13.)-.015*i/13.;
  pipe(Y*y,Y*(y+.017),r,0xe5daca,48,.056+.056*sin(PI*(i+1)/13.)-.015*(i+1)/13.);
 }
 for(float y:{.015f,.213f,.239f})ring(Y*y,X,Z,.057,.004,gilt);
 for(int i=0;i<39;i++){
  V p=disk(i*2.4)*R(.048,.237)+Y*R(.32,.56);
  pipe(Y*.18,p,.0022,0x394725);
  if(i<19)rose(p,R(.72,1.34),i%3==0?ivory:ruby);
  else{
   V a=(p-Y*.18).unit(),b=a.cross(Y).unit();
   for(int j=0;j<8;j++){
    V t=p+a*(j*.019);V q=b*(.007*(j-3)*(j-3)-.056);
    tri(t,t+q,t+a*.03,0x416132);tri(t,t-q,t+a*.03,0x577434);
   }
  }
 }
 F=old;
}
void drape(float x,float direction){
 for(int j=0;j<62;j++)for(int i=0;i<150;i++){
  auto pt=[&](float u,float v){
   float a=.65+.38*powf(abs(v-.36)*1.9,1.2f);
   return V(x+direction*(u-.16)*a,.018+v*3.27+.012*sin(33*u),-1.68+.079*sin(34*u+v*1.7)+.026*sin(76*u+v)-.095*v);};
  float u=i/150.f,v=j/62.f;
  quad(pt(u,v),pt(u+1.f/150,v),pt(u+1.f/150,v+1.f/62),pt(u,v+1.f/62),i<4?gilt:M(0x914239,LINEN));
 }
}
#include "roller.h"
void cabinet(bool prop){
 Frame prev=place({1.124,0,-1.353});
 for(float x:{-.574f,.574f})for(float z:{-.21f,.21f}){
  pipe({x,0,z},{x,.26,z},.031,ebony,24,.047);
  for(float y:{.035f,.174f,.213f})ring({x,y,z},X,Z,.039,.007,gilt);
 }
 box({0,.5,0},{1.31,.60,.54},ebony);
 for(int i=0;i<3;i++)for(int s:{-1,1}){
  V p(.314*s,.316+i*.181,.283);
  box(p,{.605,.166,.045},walnut);
  trim(p+Z*.026,.56,.123,.007,gilt);
  pipe(p+Z*.026,p+Z*.051,.018,gilt,24);
  ring(p+Z*.054-Y*.024,X,Y,.029,.004,gilt);
 }
 for(int i=0;i<4;i++)box({0,.793+i*.013,0},{1.35+i*.026,.014,.59+i*.021},i==1?gilt:walnut);
 V o(.045,1.59,-.56);
 pipe(o-Z*.048,o,.522,{0xcbd6d3,MIRROR},128);
 for(int i=0;i<5;i++)ring(o,X,Y,.524+.012*i,.009,i%2?ebony:gilt,128);
 flowers({.394,.844,.014},1.04);
 if(prop){
  auto previous=place({-.445,.844+radius,.185});
  roller();
  F=previous;
 }
 F=prev;
}
#include "decor.h"
void room(bool prop){
 eye={.45,1.18,4.35};target={.005,1.047,-1.1};fov=62;sun=V(-.52,.59,-1).unit();exposure=1.23;
 box({0,-.072,1},{8,.105,7},ebony);
 for(int i=0;i<44;i++)for(int j=-3;j<3;j++)box({1.54*j+(i%3)*.51,-.014,-2+i*.165},{1.538,.028,.163},M(0x936044,VARNISH).scale(R(.75,1.24)));
 box({0,3.58,1},{8,.14,7},creamWall);
 box({0,1.7,5},{8,4,.1},jade);
 for(int i:{-1,1})box({i*3.8,1.7,i==1?1.5:-1.2},{.2,3.6,i==1?7.3:1.9},jade);
 // panelled rear wall, window -2.67 to -.31
 box({1.75,1.75,-2.08},{4.12,3.5,.16},jade);
 box({-3.25,1.75,-2.08},{1.16,3.5,.16},jade);
 box({-1.49,.172,-2.08},{2.36,.344,.16},creamWall);
 for(int i=0;i<6;i++){
  float x=.06+i*.66;
  for(float y:{.51f,2.09f}){
   trim({x,y,-1.976},.59,y<1?.72:2.19,.032,{0x719087,WOOD});
   trim({x,y,-1.957},.54,y<1?.67:2.14,.009,gilt);
  }
 }
 for(float y:{.08f,.93f,3.28f,3.4f})box({1.74,y,-1.948},{4.1,.08,.115},walnut);
 Frame prev=place({-1.49,0,-2});
 for(int i=0;i<96;i++){
  auto pt=[](float a){return V(1.18*cos(a),2.06+1.18*sin(a),0);};
  V a=pt(PI*i/96.),b=pt(PI*(i+1)/96.);
  quad(a,b,{b.x,3.56,0},{a.x,3.56,0},creamWall);
  pipe(a,b,.056,walnut,16);
  pipe(a+Z*.045,b+Z*.045,.014,gilt,12);
 }
 panel({0,1.8,-.1},X*2.36,Y*3.02,{0x4a5361,GLASS});
 for(int i=-4;i<=4;i++){
  float r=i*PI/8;
  pipe(Y*2.06,Y*2.06+V(sin(r),cos(r),0)*1.17,.016,walnut,10);
 }
 for(int i=-3;i<=3;i++)box({i*.389,1.205,0},{i%3?.035:.083,1.75,.082},walnut);
 for(int i=0;i<=4;i++)box({0,.34+i*.43,0},{2.36,i%4?.034:.074,.091},walnut);
 box({0,.324,0},{2.47,.068,.324},walnut);
 V xi(.47,1.85,.065);
 ring(xi,X,Y,.223,.012,ruby,84);ring(xi,X,Y,.241,.005,ruby,84);label(19,xi+Z*.003,.312,.32,ruby);
 F=prev;
 // Outside: layered foliage on branches. Leave gaps for daylight.
 // Neighbouring sunlit plaster facade and slate roof beyond the courtyard.
 for(int i=-2;i<=1;i++){
  float x=i*4.3f,h=1.29+R(-.32,.42);
  box({x,h-1.98,-12},{4.2,4,1.4},M(0xe7d8b9,PLASTER));
  for(int j=-1;j<=1;j++){
   V p(x+j*1.12f,h-.81,-11.28);
   box(p,{.65,1.27,.034},0x38505a);trim(p,.68,1.32,.08,walnut);
   for(int k=-2;k<=2;k++)box(p+Y*(k*.244)+Z*.028,{.646,.022,.046},walnut);
  }
  for(int k=-22;k<=22;k++){
   V p(x+k*.098,h,-11);
   pipe(p,p+V(0,.63,-1.2),.061,0x526270,8);
  }
  pipe({x-2.2,h+.65,-12.21},{x+2.2,h+.65,-12.21},.09,0x2b3441,12);
 }
 for(int j=0;j<3;j++){
  V base(-6.8+j*3,-1.84,-8-j*.23);
  for(int i=0;i<12;i++){
   V p=base+V(R(-2.05,1.78),R(1.72,4.2),R(-1.04,.83));
   V q=base*.57+p*.43+V(.15,.43,.12);
   pipe(base,q,.065,ebony,8,.032);pipe(q,p,.033,ebony,8,.008);
   for(int k=0;k<460;k++){
    V f=p+ball()*R(.17,1.21);
    V a=ball()*.079,b=ball()*.046;
    M m=M(i%3?0x63812f:0xc68c2d,LEAF).scale(R(.4,1.14));
    quad(f-a,f+b,f+a,f-b,m);
   }
  }
 }
 drape(-2.4,-1);drape(-.43,1);
 cabinet(prop);furnishing();
}

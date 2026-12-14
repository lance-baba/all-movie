const M cement(0x968f85,CEMENT),core(0x897e6c,CORE),bar(0x874628,ROD),metal(0x7a8181,STEEL),tile(0xd6d2bc,PLASTER),coal(0x22262a,ASH);
void rope(V a,V b,V sag,float r,M mat,int n=16){
 V q=a;
 for(int j=1;j<=n;j++){
  float t=float(j)/n;V p=mix(a,b,t)+sag*(4*t*(1-t));
  pipe(q,p,r,mat,6,r,false);q=p;
 }
}
void stoneChip(V p,V size,M mat,int n=6){
 V top=p+V(R(-.23,.23),R(.71,1.12),R(-.24,.24))*size;
 V foot=p-Y*size.y*1.1,l,u;
 float phase=R(0,TAU),tilt=R(-.32,.32);V first,firstU;
 for(int i=0;i<=n;i++){
  float a=phase+i*TAU/n+R(-.17,.17);
  V q=p+(disk(a)*R(.68,1.26)+Y*R(-.43,.23))*size;
  V v=p+(disk(a+.18)*R(.32,.91)+Y*(R(.39,.95)+tilt*cos(a)))*size;
  if(!i){first=q;firstU=v;}
  else{
   if(i==n){q=first;v=firstU;}
   tri(u,v,top,mat);quad(l,q,v,u,mat);tri(q,l,foot,mat);
  }
  u=v;l=q;
 }
}
void grit(V p,float size,int kind=0){
 M m=kind==1?M(0x9d5736,CORE):R()<.28?core:cement;
 stoneChip(p,V(size,size*R(.35,.96),size*R(.44,1.28)),m.scale(R(.36,1.45)),size>.07?9:5);
}
void rebar(V p,V q,float r,bool ribs=false){
 V u=(q-p).unit(),a=ortho(u),b=a.cross(u);float len=(q-p).len();
 pipe(p,q,r,bar,10);
 if(!ribs)return;
 for(float t=r;t<len-r;t+=r*1.31){
  V last;
  for(int i=0;i<=9;i++){
   float z=i*TAU/9;
   V pt=p+u*(t+r*.48f*sinf(z))+(a*cosf(z)+b*sinf(z))*r;
   if(i)pipe(last,pt,.134*r,M(0x965737,ROD),4,r*.15,false);
   last=pt;
  }
 }
}
void pot(){
 Frame old=place(V(0,.30,0));
 const M blue(0x154060,TRIM),milk(0xc7d5d0,SHELL),edge(0x969386,STEEL);
 // Inverted enamel vessel, rolled lip, spun foot and inset base.
 vector<V> profile={{.216,0,0},{.226,.004,0},{.231,.011,0},{.228,.019,0},{.221,.025,0},
 {.217,.027,1},{.216,.047,1},{.214,.053,2},{.214,.059,0},{.214,.070,1},{.203,.427,1},
 {.200,.449,1},{.194,.463,1},{.187,.472,1},{.177,.48,1},{.173,.485,0},{.165,.487,0},
 {.156,.484,1},{.151,.476,1},{.142,.473,1},{0,.473,1}};
 auto point=[](V s,float t){
  float dent=remap(.13,0,abs(t-1.45f))*remap(.18,0,abs(s.y-.22f));
  return disk(t)*(s.x*(1+.0037*sin(4*t)+.0025*sin(7*t)-.059*dent))+Y*s.y;
 };
 for(int i=0;i<240;i++){
  float a=i*TAU/240,b=(i+1)*TAU/240;
  for(int j=1;j<(int)profile.size();j++){
   V r=profile[j-1],s=profile[j];
   quad(point(r,a),point(r,b),point(s,b),point(s,a),s.z==1?milk:s.z==0?blue:edge);
  }
 }
 Frame rot=place(V(),V(.97,0,.243),Y,V(-.243,0,.97));
 V prev;V prevN;
 for(int j=0;j<=76;j++){
  float t=PI*j/76;
  V mid(.194+.177*sin(t),.242+.143*cos(t),0);
  V normal=V(.143*sin(t),.177*cos(t),0).unit();
  if(j){
   for(int s:{-1,1}){
    quad(prev+Z*.033+prevN*(s*.006),prev-Z*.033+prevN*(s*.006),mid-Z*.033+normal*(s*.006),mid+Z*.033+normal*(s*.006),milk);
    pipe(prev+Z*(s*.033),mid+Z*(s*.033),.0058,blue,8,.0065,false);
   }
  }
  prev=mid;prevN=normal;
 }
 for(float y:{.099f,.385f}){
  box({.209f,y,0},{.013,.052,.072},milk);
  for(int s:{-1,1})pipe({.21f,y+s*.021f,0},{.219f,y+s*.021f,0},.0085,edge,12);
 }
 F=rot;
 for(int i=0;i<300;i++){
  float r=sqrt(R())*.145f;V p=disk(R(0,TAU))*r+Y*.473f;
  grit(p,R(.0009,.004));
 }
 F=old;
}
float split(float z){return .323+.28*z+.084*sin(12*z)+.04*(N(55*z,2)-.5)+.024*sin(65*z);}
void macro(){
 sun=V(-.89,.38,-.71).unit();stepSize=.071;
 for(int s:{-1,1}){
  float y=s==1?.23:.3;
  V a,b,c,d;
  for(int i=0;i<=360;i++){
   float z=-2.6+i*.012;
   V p(split(z)+s*.118,y,z),q(s*3,y,z);
   V r=p+V(s*R(.011,.061),-R(.008,.068),0);
   V t=r+V(R(-.08,.08),-.38,0);
   if(i){
    quad(a,b,q,p,cement);quad(a,p,r,c,core);quad(c,r,t,d,core);
   }
   a=p;b=q;c=r;d=t;
   if(R()<.8)grit(r,R(.004,.032));
  }
 }
 for(int i=0;i<12200;i++){
  float x=R(-2.3,2.3),z=R(-2.4,1.42),dx=x-split(z);
  float dist=hypotf(x,z);
  float r=.0013+powf(R(),6)*(.012+.138*remap(.32,1.22,dist));
  if(abs(dx)<.116||dist<.238+r||(.18<x&&x<.45&&abs(z)<.19&&r>.06))continue;
  grit({x,(dx>.0?.23f:.30f)+r*.05f,z},r,R()<.11);
 }
 for(int i=0;i<37;i++){
  V p(R(-1.65,1.7),.30,R(-1,1.23));
  if(p.x>split(p.z)-.15 ||hypotf(p.x,p.z)<.3)continue;
  V dir=disk(R(0,TAU));
  for(int j=0;j<22;j++){
   V q=p+dir*R(.012,.047)+Z*R(-.014,.014)+X*R(-.01,.01);
   if(q.x>split(q.z)-.11)break;
   beam(p,q,.002,.002,coal);p=q;
  }
 }
 rebar({-.89,.168,-.34},{1.4,.162,1.27},.039,true);
 rebar({-.99,.068,.98},{1.38,.044,-.15},.039,true);
 rebar({-1.76,.409,-.82},{-1.04,.39,.77},.055,true);
 rebar({-1.04,.39,.77},{.51,.336,1.02},.055,true);
 for(int i=0;i<250;i++){
  float x=R(-4,4),z=R(-5,-1.36);
  grit({x,.24f+R(-.14,.13),z},R(.09,.69),R()<.24);
 }
 for(int j=0;j<17;j++){
  V p(R(-4,4),-.05,R(-5,-2));
  rope(p,p+V(R(-.9,.83),R(.53,2.73),.2),X*R(-.31,.32),R(.018,.045),bar);
 }
 box({0,-.75,0},{14,.1,14},coal);
 box3({1.72,1.13,-3.5},X*3.6-Y*.95,Y*.4+X*.1,Z*2.1,core);
 box3({-2.8,1.6,-4.1},X*2.9+Y*.77,Y*.73-X*.19,Z*2.3,core);
 for(int i=0;i<6;i++)oval({.48f+i*.23f,1.34f,-6.f},{.05,.045,.05},M(V(22,1,.18),LIGHT));
 pot();
 for(int i=0;i<21400;i++){
  float x=R(-1.25,1.46),z=R(-.83,.92);
  if(hypotf(x,z)<.233||abs(x-split(z))<.11)continue;
  float size=R(.00048,.0036)*(.28+1.32*fbm({x*21,0,z*21},4));
  V p(x,(x>split(z)?.23f:.3f),z);
  if(size>.0012)stoneChip(p,V(size,size*R(.15,.54),size*R(.51,1.22)),cement.scale(R(.59,1.14)),4);
 }
 for(int i=0;i<6;i++){
  V p(.32,.301,R(.19,.3));
  float a=R(1.74,4.62);
  for(int j=0;j<41;j++){
   V q=p+disk(a+R(-.58,.58))*R(.012,.053);
   if(q.x>split(q.z)-.117)break;
   beam(p,q,.003,.0017,coal);p=q;
  }
 }
}
#include "street.h"
void layout(){if(setID==1)macro();else city();}

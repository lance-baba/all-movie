#pragma once
namespace lake {
constexpr float level=-.27f;
const M timber(0x9c3924,CAST),cap(0x462f23,TEAK),granite(0xab9b7b,BLOCK);
float shore(float x){return -4.6+.35*sin(x*1.45)+.12*cos(x*3.3);}
float ground(float x,float z){
 float bank=smooth(sat((shore(x)+1.78-z)/2.18));
 return -.453*bank + smooth(sat((max(abs(x)-1.31f,abs(z)-1.03f))*.68))*(.064*sin(.8*x+z)+.04*cos(2.2*z-.9*x))*(1-bank)*smooth(sat((4-z)*.69));
}
void span(){
 auto f=place({.94,0,-19.5});
 // Arched deck on a central stone arch and short footings at either end.
 auto h=[](float x){return .089f+1.453f*(1.f-x*x/70.56f);};
 auto under=[](float x){return -.39+1.52*sqrtf(max(0.f,1-x*x/30.25f));};
 for(int j=-84;j<84;j++){
  float x=j*.1f,r=x+.1;
  V a(x,h(x),0),b(r,h(r),0),d(x,under(x),0),c(r,under(r),0);
  quad(a-Z,b-Z,b+Z,a+Z,cap);
  quad(d-Z,c-Z,c+Z,d+Z,granite.scale(.68));
  for(int sign:{-1,1}){
   V u=Z*sign;
   quad(d+u,c+u,b+u,a+u,granite.scale(.92+.05*cos(3*j)));
   pipe(a+u,b+u,.073,cap,8);
   if(abs(x)<=5.5f&&abs(r)<=5.5f){
    V k=d+u*1.016,l=c+u*1.016;
    V m=V(x*.046,.201,0),n=V(r*.046,.201,0);
    quad(k,l,l+n,k+m,granite.scale(j%4==0?1.06:1.32));
   }
   for(float k:{.29f,.77f,.96f})pipe(a+u+Y*k,b+u+Y*k,k>.9?.068:.037,timber,9);
   if(j%2==0)pipe(a+u+Y*.29,a+u+Y*.77,.019,timber,6);
   if(j%12==0){
    V p=a+u;
    box(p+Y*.52,{.12,1.15,.12},timber);
    box(p+Y*1.103,{.16,.053,.16},cap);
    oval(p+Y*1.18,.068,M(0xdab66c,METAL),10);
   }
  }
 }
 for(int s:{-1,1}){
  V end(8.4,.089,s);
  box(end+Y*.52,{.12,1.15,.12},timber);
  box(end+Y*1.103,{.16,.053,.16},cap);
  oval(end+Y*1.18,.068,M(0xdab66c,METAL),10);
  box({8.586f*s,-.276,0},{1.16,.732,2.17},granite);
  box({9.82f*s,-.237,0},{1.46,.63,1.97},granite);
  // Landings continue into planted headlands.
  oval({s*14.5,-.59,-.79},{7.8,.73,5.81},M(0x799745,GROUND),66,.026);
  for(int j=0;j<18;j++){
   float x=s*R(8.7,21),z=R(-4.31,1.4);
   yard::shrub({x,-.18,z},R(.84,2.17),j%3?0x799137:0x557e41);
   if(j%4==0)tree({x,-.224,z-1.75f},R(4.93,8.22),j%3?0x68964a:0x338467,false);
  }
  for(int j=0;j<40;j++){
   float x=s*(7.15+.37*j);
   oval({x,-.227,1.43+2.41*sin((j/39.f)*PI)},V(.51,.32,.547)*R(.71,1.21),granite.scale(R(.62,1.1)),11,.19);
  }
 }
 F=f;
}
void valley(){
 panel({0,level,-29},X*120,Z*57, M(0x357675,WATER));
 for(int i=0;i<3;i++){
  auto pt=[&](float u,float t){
   float x=(u-.5)*246,k=.75*sin(5.1+4*u+i)+.28*cos(x*.089+i)+.49;
   float h=7+4*i+5*k+6*fb(x*.054,i*2.37+4*t,5)+sin(x*.317+4*i);
   return V(x,-.86+h*t,-31-i*15+4*cos(.091*x+i)-18*t+fb(.2*x,t*5,4)*3);};
  grid(pt,M(i==0?0x42766a:i==1?0x669692:0x7ba4ac,GROUND),460,43);
 }
 for(int j=-15;j<=15;j++){
  float x=j*2.6f,z=-27.9+2*sin(.186*x)+R(-1,1);
  tree({x,-.5,z},R(3.7,7.4),j%3?0x537d41:0x50805a,false);
  for(int i=0;i<3;i++)bush({x+i-.77,.27,z+1.65},R(.76,1.34),0x729144);
 }
 span();
}
void lilies(){
 for(int side:{-1,1})for(int j=0;j<43;j++){
  V c(side*R(1.6,9),level+.006+R(0,.014),R(-7.7,-5.28));
  float l=R(.085,.22),a=R(0,TAU);
  M leaf=M(j%3?0x4d8932:0x7eab52,LEAF).scale(R(.58,1.12));
  grid([&](float u,float v){float t=a+6.06*u;return c+disk(t)*l*v+Y*(v*v*(.012+.009*cos(t*4)));},leaf,29,3);
  if(j%9==1){
   V top=c+Y*R(.163,.329);
   pipe(c-Y*.04,top,.0044,leaf,8);
   for(int i=0;i<15;i++){
    V d=disk(i*2.4),e=d.cross(Y);float h=.037+.005*i;
    grid([&](float u,float v){
     return top+d*(v*(.091-.0044*i))+e*(sin(v*PI)*.048*(u-.5))+Y*(h*v*v+v*.011);
    },M(i%3?0xffacb9:0xffdbdb,LEAF),5,9);
   }
  }
 }
}
void terrain(){
 grid([](float u,float v){float x=(u-.5)*45,z=-6+v*26;return V(x,ground(x,z),z);},M(0x7e9f42,GROUND),258,182);
 for(int i=-86;i<=86;i++){
  float x=i*.165,z=shore(x)+.147;
  oval({x,ground(x,z),z},V(.245,.122,.176)*R(.56,1.29),granite.scale(R(.65,1.19)),11,.16);
 }
 for(int j=-75;j<=75;j++){
  float x=j*.314;
  float z=shore(x)+.614+R(-.19,.19);
  if(abs(x)<1.9||fb(x*.77,33)<.42)continue;
  for(int i=0;i<9;i++){
   float a=x+R(-.19,.19),b=z+R(-.24,.24);
   tuft({a,ground(a,b)-.02,b},R(.237,.61),i%3?0x8a9e45:0x517738);
  }
 }
 // Inland return angle: a walk with an inset for the seat.
 for(int j=-37;j<=37;j++)for(int i=0;i<4;i++)
  yard::block({(j+(i%2)*.5)*.59,.022,4.4+i*.408},.587,.05,.405,yard::sandstone.scale(R(.82,1.1)));
 for(int j=0;j<6;j++)yard::block({1.985+j*.5,.022,6.362},.497,.05,1.068,yard::granite);
 auto f=pose({3.244,.022,6.44},PI,0);
 yard::bench();F=f;
}
void grass(bool covered){
 // A leafy lawn, shorter and compressed under the footprint of the rug.
 for(int j=0;j<74300;j++){
  float x=j<40800?R(-3.6,3.6):R(-12,12),z=j<40800?R(-2.67,2.7):R(-4.6,4.18);
  if(z<shore(x)+.18)continue;
  float y=ground(x,z)-.0081;
  float gap=max(abs(x)-1.10f,abs(z)-.82f);
  float height=R(.03,.092)*(.71+.59*N(4*x,5*z));
  bool hidden=covered&&gap<.019;
  for(int k=0;k<5;k++){
   V base=V(x,y,z)+disk(R(0,TAU))*R(0,.018),u=disk(R(0,TAU));
   float ht=height*R(.66,1.14);
   V b=u.cross(Y)*R(.0019,.0052),dir=u*R(.012,.052);
   V mid=base+Y*(ht*.62)+dir*.27,end=base+Y*ht+dir;
   float v=R(.64,1.12)+.14*sin(.6*x+.8*z);
   if(hidden||covered&&gap<.074)continue;
   M m=M(k%3==0?0x92ac45:k%3==1?0x6a9731:0x90aa3b,LEAF).scale(v);
   quad(base-b,base+b,mid+b*.71,mid-b*.71,m.scale(.77));tri(mid-b*.71,mid+b*.71,end,m);
  }
 }
 for(int j=0;j<107;j++){
  float x=R(-5.3,5.3),z=R(-2.45,2.62);
  if(abs(x)<1.36&&abs(z)<1.05)continue;
  if(abs(x)<.9&&z<-.8)continue;
  for(int i=0;i<6;i++){
   V p=V(x,0,z)+disk(i*2.4)*R(.038,.186);
   p.y=ground(p.x,p.z)-.006;
   yard::daisy(p,R(.068,.139),j%6==0?2:0);
  }
 }
 for(int i=0;i<33;i++){
  float x=R(-1.76,-1.013),z=R(.97,1.316);
  yard::daisy({x,ground(x,z)-.012,z},R(.095,.183),i%3==1?2:0);
 }
 for(int k=0;k<17;k++){
  V p(R(-2.41,2.41),0,R(-1.62,1.59));
  if(abs(p.x)<1.26&&abs(p.z)<1)continue;
  p.y=ground(p.x,p.z)+.012;
  V d=disk(R(0,TAU));grid([&](float u,float v){
   return p+d*(.081*v)+d.cross(Y)*((u-.5)*sin(PI*v)*.039)+Y*(.015*v*v+.009*abs(u-.5));
  },M(k%2?0xd89429:0xb77e2a,LEAF),7,11);
 }
}
void grove(){
 yard::oldTree({-2.75,ground(-2.75,-1.32)-.047,-1.32});
 for(int s:{-1,1}){
  for(int j=0;j<6;j++){
   float x=s*(4.86+2.58*j),z=R(-1.43,2.9);
   tree({x,ground(x,z)-.068,z},R(5.32,8.62),j%3?0x678b34:0x91ad44,false);
   for(int k=0;k<5;k++){
    float b=z+R(-1.2,1.17),a=x+R(-1.09,1.09);
    yard::shrub({a,ground(a,b)-.057,b},R(.55,1.14),0x558337);
   }
  }
 }
 for(int j=0;j<14;j++){
  float x=(j-7)*2.82,z=R(8,10.5);
  tree({x,-.014,z},R(5.7,9.72),j%3?0x55873d:0x74912e,false);
  for(int i=0;i<5;i++)yard::shrub({x+.61*i,-.062,7.6+.2*cos(x)},R(.74,1.58),0x568541);
 }
}
void park(bool covered){
 terrain();valley();lilies();seed=5691;grove();seed=109;grass(covered);
}
}

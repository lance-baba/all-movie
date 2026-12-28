#pragma once
namespace suv {
const M body(0x43767b,17),onyx(0x18232a,METAL),edge(0x121920),black(0x12181b),wheelmat(0x242830,28),plastic(0x30383a,28),felt(0x5c6569,29),lining(0x626f72,28),leather(0x996449,30),silver(0xa7b1b0,METAL),tint(0x617476,GLASS),rubber(0x202629,28),crimson(0xa51718,METAL),red(0xef3220),iv(0xffdca2);
const float floorY=.674f,up=1.60f;
const V hinge(0,1.669,.255);
// Rounded solid with cylindrical edges and spherical corner patches.
void soft(V p,V size,float r,M m,int n=5){
 r=min(r,.499f*min({size.x,size.y,size.z}));
 V a=size*.5f-r;
 for(int k=0;k<3;k++){
  V u=k==0?X:k==1?Y:Z,v=k==0?Y:k==1?Z:X,w=u.cross(v);
  float b=a.dot(u),c=a.dot(v),d=a.dot(w);
  for(int s:{-1,1}){
   panel(p+w*(s*(d+r)),u*(2*b),v*(2*c),m);
   for(int t:{-1,1}){
    V center=p+u*(s*b)+v*(t*c);
    for(int j=0;j<n;j++){
     float f=PI*.5f*j/n,g=PI*.5f*(j+1)/n;
     V q=center+(u*(s*cosf(f))+v*(t*sinf(f)))*r;
     V h=center+(u*(s*cosf(g))+v*(t*sinf(g)))*r;
     quad(q-w*d,q+w*d,h+w*d,h-w*d,m);
    }
    if(k==0)for(int l:{-1,1})grid([&](float f,float g){
     f*=PI*.5;g*=PI*.5;
     return center+Z*(d*l)+V(cosf(f)*cosf(g)*s,sinf(f)*cosf(g)*t,sinf(g)*l)*r;},m,n,n);
   }
  }
 }
}
template<class T>void trace(T fn,float r,M m,int steps=48,int nn=8){
 V a=fn(0.f);
 for(int j=1;j<=steps;j++){V b=fn(j*1.f/steps);pipe(a,b,r,m,nn,r,false);a=b;}
}
float powr(float v,float n){return copysignf(powf(abs(v),n),v);}
float curve(float t){return t*t;}
float width(float y){return .943-.036*curve((y-.813)/.64)+.012*gauss((y-1.071)*35)-.156*max(0.f,y-1.124f)-.035*gauss((y-.235)*20);}
float w(float y){return .688+.011*gauss((y-1.10)*7)-.128f*max(0.f,y-1.13f)-.026*gauss((y-.701)*31)-.05*gauss((y-1.657)*22);}
float rz(float y){return .714f-.081f*(y-.72f)-.008*gauss((y-.82)*11)-.825f*max(0.f,y-1.166f);}
float zface(float x,float y){return rz(y)-.077f*curve(x/.77f);}
float arch(float z){return min(abs(z+.119f),abs(z+2.901f));}
float halfX(float y,float z){
 float d=arch(z);
 return width(y)+.037*gauss((sqrtf(curve(y-.35)+d*d)-.431)*11)-.04*gauss((y-.487)*9)*smooth(sat((d-.395f)*3))-.024*gauss((y-.94)*10)-.089*smooth(sat((-3.36f-z)*2.31f));
}
void rim(int side,float z){
 auto g=place({.797*side,.35,z},Z*(-side),Y,X*side);
 auto radial=[](float r,float a,float d){return V(r*cos(a),r*sin(a),d);};
 auto lathe=[&](vector<V> profile, M mat){
  for(int j=0;j+1<profile.size();j++) grid([&](float t,float l){
   V k=mix(profile[j],profile[j+1],l);V q=radial(k.x,t*TAU,k.y);q.y=max(q.y,-.35f);return q;},mat,132,1);
 };
 lathe({{.22,-.11,0},{.302,-.119,0},{.34,-.111,0},{.352,-.092,0},{.355,.09,0},{.35,.103,0},{.332,.115,0},{.301,.121,0},{.259,.118,0},{.24,.113,0},{.22,.104,0}},wheelmat);
 for(float r:{.256f,.26f,.305f,.308f,.314f})ring(Z*(r>.27?.121:.118),X,Y,r,.0017,rubber,100);
 for(int i=0;i<80;i++){
  float a=i*TAU/80;
  if(sin(a)<-.969)continue;
  for(int s:{-1,1}) {
   V b=radial(.355,a,.064*s);pipe(b,radial(.349,a+.014,.104*s),.0027,black,5);
   pipe(radial(.349,a+.014,.104*s),radial(.334,a+.026,.114*s),.0023,black,5);
  }
 }
 pipe(Z*(-.11),Z*.008,.231,black,92);
 pipe(Z*.012,Z*.024,.18,iron,96);pipe(Z*.025,Z*.031,.151,plastic,64);
 soft({.129,0,.046},{.071,.149,.049},.02,M(0x554439,METAL));
 lathe({{.23,.0,0},{.24,.106,0},{.237,.113,0},{.223,.114,0},{.211,.097,0},{.208,.042,0}},silver);
 for(int j=0;j<5;j++){
  float a=TAU*j/5;
  for(int s:{-1,1}){
   V p=radial(.049,a+.16*s,.106),q=radial(.224,a+.361*s,.106);
   beam(p-Z*.022,q-Z*.026,.042,.031,onyx);
   V d=(q-p).cross(Z).unit();
   quad(p-d*.015,p+d*.015,q+d*.011,q-d*.011,silver);
  }
  pipe(radial(.044,a,.102),radial(.044,a,.115),.011,iron,16);
  pipe(radial(.044,a,.115),radial(.044,a,.12),.006,silver,6);
 }
 pipe(Z*.056,Z*.103,.065,onyx,48);pipe(Z*.103,Z*.114,.033,silver,48);
 pipe(Z*.114,Z*.115,.028,iron,48);
 F=g;
}
}

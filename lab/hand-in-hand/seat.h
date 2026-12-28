#pragma once
namespace yard {
const M petrol(0x265754,CAST), wood(0xa76841,TEAK), nut(0x877052,METAL);
// Four quarter rounds are extruded in X. Both ends step in to meet a bevel.
void strip(float length,float thickness,float depth,float radius,M m){
 auto pt=[&](int i,float x,float inset){
  int q=(i%36)/9;float a=(q+(i%9)/8.f)*PI*.5;
  return V(x,(q==0||q==3?1:-1)*(thickness/2-radius)+(radius-inset)*cos(a),
             (q<2?1:-1)*(depth/2-radius)+(radius-inset)*sin(a));
 };
 float h=length/2,e=min(.003f,radius*.72f);
 for(int i=0;i<36;i++){
  quad(pt(i,-h+e,0),pt(i+1,-h+e,0),pt(i+1,h-e,0),pt(i,h-e,0),m);
  for(int s:{-1,1}){
   V a=pt(i,s*h,e),b=pt(i+1,s*h,e);
   quad(a,b,pt(i+1,s*(h-e),0),pt(i,s*(h-e),0),m.scale(1.115));
   tri(a,b,X*(s*h),m.scale(.754));
  }
 }
}
void stud(V pos,float radius){
 pipe(pos-Y*.001,pos+Y*.0007,radius*1.23,petrol,32);
 pipe(pos+Y*.0007,pos+Y*.00155,radius,nut,28,radius*.91);
 pipe(pos+Y*.00155,pos+Y*.00174,radius*.42,iron,6);
}
void plank(V at,float pitch,float w,int id){
 auto f=pose(at,0,pitch);
 strip(1.82,.037,w,.0067,wood.scale(1+.115*cosf(id*1.8)));
 for(int s:{-1,1})stud({s*.732,.0185,0},.0066);
 F=f;
}
void bench(){
 for(int j=-2;j<=2;j++)plank({0,.4215,.096*j},0,.087,j+2);
 // Tilt the back 13 degrees. Local top normal now points toward the path.
 float angle=PI*.5-.226;
 V axis(0,sin(angle),-cos(angle));
 for(int i=0;i<4;i++)plank(V(0,.52,-.25)+axis*(i*.105),angle,.095,i+5);
 for(int s:{-1,1}){
  auto f=place(X*(s*.732));
  auto section=[&](V p,V q,float w,float d,M m){
   V u=(q-p).unit(),v=abs(u.x)<.9f?X:Y;box3((p+q)*.5,v*w,u.cross(v)*d,q-p,m);
  };
  section({0,.381,-.26},{0,.381,.227},.053,.044,petrol);
  section({0,.369,-.258},{0,.882,-.376},.054,.046,petrol);
  for(int j:{-1,1}){
   V base(0,.009,j*.204);
   auto foot=place(base);strip(.109,.018,.136,.006,petrol);
   for(int r:{-1,1}){
    V pin(0,.009,.049*r);pipe(pin,pin+Y*.005,.013,iron,16);pipe(pin+Y*.005,pin+Y*.014,.009,nut,6);
   }
   F=foot;
   form({base,{0,.066,j*.193},{0,.255,j*.128},{0,.33,j*.146},{0,.376,j*.189}},
   {.028,.026,.022,.026,.034},petrol,X,1.07,18,25);
  }
  // Continuous outer arm support kept outside sitting space.
  auto g=place(X*(s*.21));
  form({{0,.378,.177},{0,.445,.179},{0,.525,.189},{0,.608,.168},{0,.638,.102},
         {0,.644,-.06},{0,.641,-.221},{0,.626,-.316}},
        {.026,.021,.02,.019,.02,.022,.022,.025},petrol,X,.93,28,52);
  auto arm=place({0,.663,-.053},Z,Y,-X);
  strip(.297,.022,.057,.008,wood.scale(.81));F=arm;
  for(int j:{-1,1}){
   V start(0,.376,.18*j);
   section(start,-X*(s*.21)+start,.04,.036,petrol);
  }
  section({0,.628,-.315},{-s*.21,.628,-.315},.032,.04,petrol);
  F=g;pipe({0,.328,0},{0,.373,0},.026,petrol,24);F=f;
 }
 pipe({-.731,.329,0},{.731,.329,0},.022,petrol,24);
}
void dress(int take){
 if(take==1)return;
 if(take==2){
  kit::gingham({.363,.44,.006},.054);
  kit::lunch({.291,.447,.02},-.06,true,{});
  home::mandarin({.464,.47891,-.048},.041,1);
  home::mandarin({.494,.47933,.037},.037,0);
  kit::flask({.653,.44,0},-.18,true,{});
  return;
 }
 kit::flask({.474,.44,0},.24,true,{});
 kit::lunch({.235,.44,.041},-.21,true,{});
}
}

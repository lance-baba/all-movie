#pragma once
namespace yard {
const M granite(0xb4ad9e,BLOCK),grout(0x655f50,GROUND),sandstone(0xc8bba8,BLOCK);
void block(V p,float w,float h,float d,M m,float r=.004){
 // Chamfer the exposed edges. Origin at top centre.
 V a=X*(w*.5),b=Z*(d*.5),x=a-X*r,z=b-Z*r;
 panel(p,x*2,z*2,m);
 for(int i:{-1,1}){
   quad(p+x*i-z,p+x*i+z,p+a*i+b-Y*r,p+a*i-b-Y*r,m);
   quad(p+z*i-x,p+z*i+x,p+b*i+a-Y*r,p+b*i-a-Y*r,m);
   panel(p+a*i-Y*((h+r)*.5),b*2,Y*(h-r),m.scale(.91));
   panel(p+b*i-Y*((h+r)*.5),a*2,Y*(h-r),m.scale(.91));
 }
}
void paving(){
 // Path z=.72..3.12; 3 m wide, flush rectangular seating bay.
 panel({0,-.042,0},X*100,Z*100,M(0x77924a,GROUND));
 panel({0,-.039,-1.3},X*35,Z*4.08,M(0x76512e,GROUND));
 panel({0,-.037,-6.4},X*35,Z*6.01,M(0x819749,GROUND));
 for(int i=-22;i<=22;i++){
  block({.62*i,.075,-4.85},.617,.12,.109,sandstone);
  block({.62*i,.044,-5.65},.617,.093,1.46,sandstone);
 }
 panel({0,-.009,1.92},X*42,Z*2.4,grout);
 panel({0,-.009,0},X*3,Z*1.44,grout);
 for(int j=-6;j<10;j++){
  float z=.84+.24*j;
  for(int i=-42;i<=42;i++){
   float x=(i+.5*(j&1))*.50;
   float bound=j<0?1.5:20;
   float l=max(-bound,x-.25f),r=min(bound,x+.25f);
   if(l>=r)continue;
   M m=j<0?sandstone:(j==9||j==0)?M(0x9a9387,BLOCK):M(0xc3b5a2,BLOCK);
   block({(l+r)*.5,0,z},r-l-.0034,.05,.2368,m.scale(R(.875,1.096)),.0031);
  }
 }
 for(int s:{-1,1}){
  for(int j=0;j<34;j++){
   block({s*(1.87+.5*j),.084,.66},.496,.135,.12,granite.scale(R(.87,1.12)),.008);
   block({s*(.25+.5*j),.056,3.18},.495,.101,.12,granite.scale(R(.86,1.14)),.007);
  }
  for(int j=0;j<3;j++){
   block({s*1.56,.084,.48-.48*j},.12,.135,.475,granite.scale(R(.9,1.07)),.007);
   block({s*(.27+.54*j),.084,-.78},.536,.135,.12,granite.scale(R(.94,1.12)),.008);
  }
 }
 // Keep windblown leaves close to edges and under the bench.
 for(int i=0;i<115;i++){
  float a=R(-7,7),z=R()<.65?.722+R(.014,.17):3.11-R(.015,.32);
  if(abs(a)<1.44&&z<1)z=R(-.658,-.355);
  V p(a,.0014,z),u=disk(R(0,TAU)),v=u.cross(Y);
  float h=R(.035,.09);
  M m=M(i%3==0?0xc07a26:i%3==1?0x99712e:0xb79935).scale(R(.62,1.21));
  auto q=[&](float t,float f){
   return p+u*(h*t)+v*(f*.225*h*sin(t*PI))+Y*(h*(.105*t*t+.067*abs(f)*sin(t*PI)));
  };
  for(int j=0;j<7;j++)for(int s:{-1,1})quad(q(j/7.f,0),q(j/7.f,s),q((j+1)/7.f,s),q((j+1)/7.f,0),m.scale(s<0?.85:1));
  pipe(p,p-u*h*.21+Y*.004,.00073,m,5);
  for(int j=0;j<4;j++)pipe(q(j*.25,0)+Y*.0003,q(j*.25+.25,0)+Y*.0003,.00053,m.scale(1.43),4);
 }
}
void flats(V at,float yaw,int floors,int units,int tint){
 auto h=pose(at,yaw,0);
 float w=units*3.45;
 M border(0xf6eed9,CONCRETE),paint(tint,CONCRETE),bronze(0x44565d,METAL),vent(0x908f80);
 box({0,floors*1.51-1,-3.55},{w,3.02*floors+2,7.1},paint);
 for(int j=0;j<=floors;j++){
  float y=j*3.02;
  box({0,y,.042},{w+.11f,.153,.19},border);
  if(j==floors)break;
  for(int i=0;i<units;i++){
   float x=(i+.5f)*3.45f-w*.5f;
   bool balcony=(i%3==1);
   float f=balcony?2.312:1.89,b=balcony?.123:.769;
   auto g=place({x,y,.01});
   box({0,(2.565+b)*.5,.05},{f+.14,2.71-b,.103},bronze);
   int col=R()<.54?0x61716f:0x43535a;
   for(int k:{-1,1}){
    panel({k*f*.25,(2.565+b)*.5,.107},X*(f*.5-.062),Y*(2.565-b),M(col,j<2?MIRROR:FARGLASS).scale(R(.53,1.51)));
    if(R()<.49){
     float curtain=R(.3,1.5);
     panel({k*f*.25,2.565-curtain*.5,.115},X*(f*.5-.066),Y*curtain,M(0xa8b9b2,LINEN).scale(R(.46,.92)));
    }
   }
   box({0,2.159,.135},{f,.052,.056},bronze);
   box({0,b-.066,.119},{f+.29,.12,.28},border);
   if(!j&&!balcony){
    for(int l=-4;l<=4;l++)box({.212*l,1.535,.164},{.018,1.47,.017},bronze);
    for(int l=0;l<=1;l++)box({0,.977+l*.979,.172},{1.975,.023,.021},bronze);
   }
   if(balcony){
    box({0,.008,.656},{3.34,.171,1.313},border);
    for(int s:{-1,1}){
     box({1.595*s,1.5,.648},{.137,3,1.281},paint);
     box({.825*s,.566,1.233},{1.61,1,.031},M(0x78807d,j<2?MIRROR:FARGLASS));
    }
    box({0,1.108,1.241},{3.262,.064,.069},bronze);
    for(int l=-2;l<=2;l++)box({.788*l,.61,1.264},{.042,1,.044},bronze);
    if(R()<.51){
     float hoff=R(-.95,.95);
     pipe({-1.54,2.52,.87},{1.54,2.52,.87},.018,bronze);
     box({hoff,2,.87},{.75,1.07,.027},M(i%2?0xcd7753:0xffedda,LINEN));
     box({hoff,1.602,.89},{.75,.041,.011},ivory);
    }
    if(R()<.65)pot({R(-1.19,1.19),.094,.614},.735,0x60863f);
   }else if(i%3==2){
    box({-1.291,.531,.217},{.754,.456,.382},border);
    pipe({-1.193,.537,.40},{-1.193,.537,.425},.185,vent,16);
    for(int r=0;r<6;r++)box({-1.3,.39+.054*r,.433},{.58,.012,.012},border);
   }
   F=g;
  }
 }
 for(int i=0;i<units;i+=3){
  float x=(i+.074)*3.45-w*.5;
  pipe({x,-.03,.174},{x,floors*3.02,.174},.057,border,8);
 }
 F=h;
}
void lamp(V p,float h){
 auto s=place(p);
 cylinder({},.106,.156,petrol,.084);
 cylinder({0,.15,0},.052,h-.146,petrol,.041);
 cylinder(Y*(h-.076),.073,.1,petrol,.188);
 cylinder(Y*(h+.024),.155,.145,M(0xeddcb4,PLASTER),.21);
 for(int j=0;j<6;j++)pipe(Y*(h+.024)+disk(TAU*j/6)*.16,Y*(h+.169)+disk(TAU*j/6)*.215,.009,petrol);
 cylinder(Y*(h+.169),.253,.049,petrol,.246);cylinder(Y*(h+.218),.244,.064,petrol,.052);
 F=s;
}
void doorway(V at,float yaw){
 auto f=pose(at,yaw,0);
 M arch(0xcab291,CONCRETE),door(0x265452,CAST);
 box({0,1.447,.26},{3.28,2.905,.54},arch);
 box({0,2.796,1.107},{3.66,.226,2.314},door);
 box({0,2.903,1.12},{3.76,.085,2.384},arch);
 for(int s:{-1,1}){
  box({1.49*s,1.339,1.929},{.203,2.699,.203},arch);
  box({.537*s,1.217,.59},{1.057,2.423,.166},door);
  panel({.537*s,1.513,.676},X*.904,Y*1.574,M(0x485558,MIRROR));
  box({.537*s,1.691,.699},{.95,.061,.031},door);
  pipe({s*.124,.928,.721},{s*.124,1.469,.721},.018,brass);
  for(float h:{.95f,1.431f})pipe({s*.124,h,.721},{s*.124,h,.645},.017,brass);
 }
 box({0,.016,1.156},{2.461,.032,.815},petrol);
 F=f;
}
void architecture(){
 flats({-5.96,0,-13.7},.092,6,7,0xe7cfad);
 flats({15,0,-17.4},-.25,7,5,0xd4ac8b);
 flats({1,0,32.42},PI,4,7,0xe5d1ad);
 flats({-8,0,23.42},PI,6,6,0xf0d9b5);
 flats({17.2,0,15.38},3.407,5,5,0xccb59d);
 flats({-20,0,.2},PI/2,5,6,0xc3a887);
 flats({21,0,1},-PI/2,5,6,0xe1dbce);
 doorway({-20,0,1.921},PI/2);
 doorway({21,0,1.921},-PI/2);
 flats({-15.2,0,-28.3},.058,5,7,0xffdfbc);
 flats({13.5,0,-31.3},-.14,6,7,0xecd2bb);
 flats({-29,0,-16.31},PI/2,6,8,0xd9c9b3);
 flats({24,0,30.51},-PI/2,6,8,0xd9c9b3);
 flats({-20,0,25.17},PI,6,6,0xe6dabd);
 for(int i=-2;i<3;i++)lamp({4.213+8*i-(i==-1?1.44:0),-.04,.149},2.725);
}
}

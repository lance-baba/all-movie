namespace life {
const M linen(0xf9e8c7,LINEN),lagoon(0x107071,LINEN),coral(0xd24b32,LINEN),denim(0x275a82,WOOL),leather(0x934a2a,WOOL),cork(0xbd804a,PLASTER),sage(0x849846,LINEN),rubber(0x283136,WOOL);
void flask(V p,M m,float s=1){
 Frame f=place(p,X*s,Y*s,Z*s);
 pipe({},Y*.017,.039,rubber,28);
 pipe(Y*.017,Y*.205,.04,m,36);
 pipe(Y*.205,Y*.22,.04,m,36,.028);
 pipe(Y*.22,Y*.236,.028,chrome,24);
 pipe(Y*.236,Y*.259,.032,ink,32);
 ring({0,.266,0},X,Y,.019,.005,m,28);
 ring(Y*.042,X,Z,.04,.0016,paper,36);
 pipe({0,.138,.039},{0,.138,.041},.013,linen,28);
 F=f;
}
void mug(V p,M m,float s=1){
 Frame f=place(p,X*s,Y*s,Z*s);
 pipe({},Y*.099,.041,m,40,.047);
 ring(Y*.1,X,Z,.045,.003,paper,40);
 pipe(Y*.1,Y*.101,.042,ebony,36);
 ring({.05,.056,0},X,Y,.03,.007,m,30);
 F=f;
}
void marker(V p,M m,float a=0){
 Frame f=pose(p,a,0);
 pipe({0,.004,0},{0,.004,-.152},.0045,m,8);
 pipe({0,.004,-.152},{0,.004,-.166},.0045,birch,8,.0011);
 pipe({0,.004,-.165},{0,.004,-.169},.0013,ink,8,.0002);
 pipe({0,.004,-.01},{0,.004,0},.0048,chrome);
 pipe({0,.004,0},{0,.004,.007},.0047,0xe89287);
 F=f;
}
void herb(V p,float h,M pot){
 Frame f=place(p,X*h,Y*h,Z*h);
 pipe({},Y*.705,.424,pot,28,.557);
 pipe(Y*.619,Y*.773,.57,pot,28);
 pipe(Y*.773,Y*.78,.5,ebony,28);
 ring(Y*.605,X,Z,.542,.014,ivory,28);
 for(int i=0;i<16;i++){
  V d=disk(i*2.4),q=Y*.762+d*.14;
  float l=R(.47,1.15),r=R(.53,1.01);
  grid([&](float u,float v){
   float g=sinf(PI*u);
   return q+d*(u*r)+Y*(l*u+.37*g-.122*g*abs(2*v-1))+d.cross(Y)*((v-.5)*.338*g);
  },M(i%3?0x3a7037:0x879642,LEAF),12,6);
 }
 F=f;
}
// A notebook with a stitched spine, lifted fore-edges and pencilled construction lines.
void notebook(V p,float a,float s,bool study){
 Frame f=pose(p,a,0);place({},X*s,Y*s,Z*s);
 soft({0,.006,0},{.353,.012,.237},.005,study?lagoon:coral);
 for(int sign:{-1,1}){
  box({sign*.085,.017,0},{.166,.013,.223},paper);
  auto page=[&](float u,float v){return V(sign*(.002+.168*u),.0238+.009*sinf(u*PI)+.0019*v*u,(v-.5)*.223);};
  grid(page,sign>0?cream:paper,22,8);
  for(int j=0;j<12;j++){
   if(study&&sign==1&&j<8)continue;
   float z=.127+.068*j;
   for(int k=1;k<=12;k++){
    auto q=[&](int n){return page(.093+.066*n,z)+Y*.00026;};
    pipe(q(k-1),q(k),.00046,M(0x8ab6cf),4);
   }
   if(j<7&&j%4!=3)for(int k=0;k<(j%3?3:2);k++){
    auto point=[&](float u){return page(.125+.227*k+.177*u,z-.011-.006*sin(u*18))+Y*.0006;};
    for(int m=0;m<9;m++)pipe(point(m/9.f),point((m+1)/9.f),.00076,denim,5);
   }
  }
  if(study&&sign==1){
   auto point=[&](float t){return page(.5+.326*cos(t),.345+.246*sin(t))+Y*.00054;};
   for(int j=0;j<64;j++)pipe(point(j*TAU/64),point((j+1)*TAU/64),.00085,denim,5);
   for(int j=0;j<3;j++){
    float t=j*TAU/3+.5;
    auto edge=[&](float v){float u=mix(cosf(t),cosf(t+TAU/3),v),z=mix(sinf(t),sinf(t+TAU/3),v);return page(.5+.326*u,.345+.246*z)+Y*.00074;};
    for(int k=0;k<11;k++)pipe(edge(k/11.f),edge((k+1)/11.f),.00112,red,5);
   }
  }
 }
 for(int i=-7;i<=7;i++)ring({0,.023,.014*i},X,Y,.006,.0009,iron,14);
 F=f;
}
void poster(V p,float w,float h,M color,int style=0){
 Frame f=place(p,X*w,Y*h,Z*min(w,h));
 panel({},X,Y,color);
 pipe({.16,.216,.002},{.16,.216,.004},.138,gold,36);
 for(int j=0;j<3;j++){
  M c=j==0?M(0x84bcad):j==1?M(0x247f78):ink;
  grid([&](float u,float v){return V(u-.5,-.5+v*(.54-.095*j+.105*sinf(6.12*u+style+j)),.007+.003*j);},c,30,1);
 }
 for(int j=0;j<3;j++)stroke3({-.31+.108*j,.25-.06*j,.015},{-.27+.108*j,.204-.06*j,.015},{-.228+.108*j,.274-.06*j,.015},.009,ink,.003,7);
 F=f;
}
void pinned(V p,float w,float h,float tilt,M tone,int kind){
 Frame f=pose(p,0,0,tilt);
 panel({},X*w,Y*h,tone);
 if(kind==0)poster(Z*.001,w*.89,h*.91,paper,1);
 else for(int i=0;i<6;i++){
  float l=w*(.51+.22*sin(i*1.6+kind));panel({-.38*w+l*.5,h*(.22-i*.085),.0015},X*l,Y*(i?.022:.045),i?denim:red);
 }
 pipe({0,h*.423,.006},{0,h*.423,.014},.012,red,12);
 F=f;
}
void leaves(V p,int count,float r){
 for(int i=0;i<count;i++){
  Frame f=pose(p+disk(i*2.4)*R(.03,r),R(-3,3),0);
  grid([&](float u,float v){return V((u-.5)*.104,.001+.006*abs(v-.5)+.009*u*u,(v-.5)*.043*sinf(PI*u));},M(i%3?0xbc7d36:0x808339,LEAF),9,4);F=f;
 }
}
void tote(V p,float yaw,M cloth,float scale=1){
 Frame f=pose(p,yaw,0);place({},X*scale,Y*scale,Z*scale);
 auto body=[&](float u,float v){
  float t=u*TAU;
  return V((.176+.027*v)*cos(t)*(1+.051*sin(t*7)),v*(.313+.012*sin(t*6)),(.102+.013*v)*sin(t)*(1+.035*sin(t*7)));
 };
 grid(body,cloth,96,10);
 for(int i=0;i<96;i++)pipe(body(i/96.f,1),body((i+1)/96.f,1),.004,leather,6);
 pipe({0,.015,0},{0,.018,0},.105,cloth);
 for(int s:{-1,1}){
  for(int i=0;i<24;i++){
   auto strap=[&](float n){float t=PI*n/24;return V(.087*cos(t),.274+.221*sin(t),s*(.105+.032*sin(t)));};
   beam(strap(i),strap(i+1),.02,.008,leather);
  }
  for(int j:{-1,1})soft({j*.087,.274,s*.105},{.026,.06,.012},.004,leather);
 }
 pipe({0,.14,.088},{0,.14,.118},.058,denim,36);
 for(int k=0;k<3;k++)ring({0,.14,.118},X,Y,.033+.009*k,.003,linen,36);
 F=f;
}
}

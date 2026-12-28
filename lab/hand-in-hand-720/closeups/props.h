const M mango(0xff9b18,PLAIN), plum(0x433043,WOOL), cork(0x964529,WOOL),
       denim(0x144f59,WOOL), knit(0xffddaf,WOOL), ink(0x242940,WOOL);
M handtone(bool girl){return girl?M(0xffc7a6,SKIN):M(0xecab83,SKIN);}
void carryBar(V p){
 Frame f=place(p);
 // Two rounded open J hooks with a crossbar and a soft ribbed grip.
 for(int s:{-1,1}){
  float a=s;
  form({{a*.052,0,0},{a*.069,-.003,0},{a*.070,-.024,0},{a*.054,-.042,0},{a*.014,-.054,0},{0,-.061,0}},
       {.009,.009,.008,.008,.008,.009},mango,Z,.88,16,32);
  form({{0,-.057,0},{0,-.085,0},{a*.007,-.102,0},{a*.025,-.11,0},{a*.041,-.104,0},{a*.05,-.082,0}},
       {.009,.008,.008,.007,.006,.0055},mango,Z,1.12,20,32);
  oval({a*.05,-.082,0},.0055,mango,16);
  pipe({a*.05,0,0},{a*.06,0,0},.015,mango,24);
 }
 pipe(-X*.054,X*.054,.014,plum,32);
 for(int i=-13;i<=13;i++)ring(X*(i*.00375),Y,Z,.014,.00046,0x825453,24);
 pipe(V(0,-.064,-.009),V(0,-.064,.009),.0057,brass,24);
 F=f;
}
void purse(V p){
 auto save=place(p);
 cushion({0,-.065,0},{.129,.093,.052},cork);
 cushion({0,-.067,.047},{.119,.076,.014},M(0xb75c3a,WOOL));
 for(int i=-17;i<=17;i++)for(int k:{-1,1}){
  float x=.006*i;
  pipe({x,-.065+k*.065,.061},{x+.0035,-.065+k*.065,.061},.00056,ivory,6);
 }
 ring({.087,.016,.057},X,Y,.012,.0023,brass);
 pipe({.087,-.011,.068},{.087,.027,.068},.006,cork);
 pipe({-.097,.012,.056},{-.097,.012,.084},.006,brass,16);
 oval({-.097,.012,.084},.009,brass,16);
 F=save;
}
float sqp(float x){return copysign(powf(abs(x),.48f),x);}
void shopping(V apex,int s,float shiftBag,float swing,float hold){
 M fabric=s<0?M(0xc53833,LINEN):M(0x138e8f,LINEN);
 M rim=s<0?M(0xffb35e,LINEN):M(0xc3f2bd,LINEN);
 M cord=s<0?M(0xf43b25,LINEN):M(0x188477,LINEN);
 float rz=.056,rx=.106;
 auto save=place(apex+V(shiftBag,-.175+.019*hold,swing));
 // Body and sewn edging. Broad bottom, gathered mouth, small cloth folds.
 auto pt=[&](float a,float v){
  float width=1-.106*v+.032*sin(7*a-4*v)+.023*sin(14*a+v*2);
  float z=rz*sqp(cos(a))*(1+.066*sin(8*a-.65*v)+.047*sin(17*a+v*5))*(1-.18*v);
  float y=-.215*(1-v)+.006*sin(5*a+.2)*v*v;
  return V(rx*sqp(sin(a))*width,y,z);
 };
 grid([&](float u,float v){return pt(TAU*u,v);},fabric,88,28);
 grid([&](float u,float v){return pt(TAU*u,.938+v*.064)*V(1.01,1,1.012);},rim,88,4);
 grid([&](float u,float v){return pt(TAU*u,.119+v*.02)*V(1.01,1,1.012);},rim,88,4);
 for(int i=0;i<80;i++)tri(pt(TAU*i/80,0),pt(TAU*(i+1)/80,0),-Y*.217,fabric);
 // Fruit and vegetables mark which bag is transferred.
 for(int j:{-1,1}){
  V q(.039*j,-.012,0);
  oval(q,V(.045,.042,.042),s<0?M(j<0?0xff9712:0xdb3216):M(0xedf4b5),30);
  if(s<0){
   for(int i=0;i<4;i++)oval(q+Y*.043+disk(i*1.67)*.008,V(.011,.003,.008),0x4c852c,16);
  }else for(int i=-2;i<=2;i++){
   V a=q+V(.008*i,.018,.002*i),b=a+V(.009*i,.055-.002*i*i,.007*i);
   pipe(a,b,.0043,0x70b33c,8,.006);
   oval(b,V(.014,.032,.013),i%2?0x5b993b:0x83b62f,16);
  }
 }
 // A simple woven sun/flower on the front.
 for(int j=0;j<6;j++){
  float a=TAU*j/6;
  oval({.026*sinf(a),-.098+.026*cosf(a),.057},{.013,.013,.005},ivory,16);
 }
 oval({0,-.098,.058},{.019,.019,.006},mango,24);
 F=save;
 for(int k:{-1,1}){
  V start=apex+V(shiftBag,-.184+.019*hold,swing)+pt(k*.32,1);
  V end=apex+V(shiftBag,-.184+.019*hold,swing)+pt(PI-k*.32,1);
  V top=apex+X*(k*.0029);
  V cross=top+V(s*.043,-.010,0)*hold;
  vector<V> a={start,mix(start,cross,.44f)+Z*.004,cross+V(.001*k,-.009,.014),top+Z*.009,top-Z*.009,cross+V(.001*k,-.009,-.014),mix(end,cross,.44f)-Z*.004,end};
  form(a,{.004,.0036,.003,.003,.003,.003,.0036,.004},cord,X,.93,10,30);
  for(auto b:{start,end})oval(b,.006,brass,14);
 }
}

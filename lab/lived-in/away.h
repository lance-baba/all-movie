// All water, fabric, terrain, snow and foliage are built in world coordinates.
const M sand(0xe7bc84,18),ice(0xe4f0fb,19);
void parasol(V p){
 Frame a=place(p);
 pipe({},Y*2.257,.023,birch,22);oval(Y*2.263,.047,brass,18);
 for(int i=0;i<14;i++){
  auto cap=[&](float u,float v){
   float t=(i+u)*TAU/14;
   return disk(t)*v*(1.162-.036*sin(PI*u))+Y*(2.24-.46*v*v-.025*v*sin(PI*u));};
  M m(i%2?0xffeed2:0xe0472c,LINEN);
  grid(cap,m,12,22);
  grid([&](float u,float v){return cap(u,1)-Y*(v*(.05+.114*sin(u*PI)));},m,20,2);
  pipe(Y*1.835,cap(0,.646),.008,chrome);
  for(int j=0;j<18;j++)pipe(cap(0,j/18.f),cap(0,(j+1)/18.f),.006,cream);
 }
 F=a;
}
void sea(){
 float coast=-3.3;
 
 auto bank=[&](float u,float v){
  float x=u*62-31,z=6-v*21;
  return V(x,(.041*(z+1.5)+.067*sin(.82*x)+.042*fb(x,z))*smooth(sat(-z-.8)),z);
 };
 grid(bank,sand,220,148);
 panel({0,-.124,-180},X*600,Z*360,M(0x207d93,WATER));
 for(int j=0;j<4;j++){
  for(int i=-98;i<98;i++){
   float x=i*.21,z=coast-2.44-j*1.601+.46*sin(.93*x+j)+.19*N(2*x,j);
   for(int k=0;k<6;k++)if(R()<.64)oval({x+R(0,.2),-.123,z+R(-.12,.16)},{R(.018,.195),R(.005,.039),R(.026,.096)},ivory,8);
  }
 }
 for(int j=0;j<360;j++){
  float x=R(-4,4),z=R(-.82,3);
  oval({x,.001,z},{.013,.006,.009},M(covers[j%7]).scale(.75),8);
 }
 for(int s:{-1,1}){
  V p(s*11,-.021,-21);
  for(int j=0;j<128;j++)oval(p+V(R(-4,4),R(-.56,.09),R(-2,3)),{R(.37,1.65),R(.42,1.24),R(.59,1.1)},M(0x786655,ROCK),12,.23);
 }
 Frame a=place({10.7,0,-20},X*.587,Y*.587,Z*.587);
 for(int j=0;j<6;j++)pipe(Y*(j*1.23),Y*((j+1)*1.23),1.29-.091*j,j%2?paper:red,48,1.29-.091*(j+1));
 pipe(Y*7.37,Y*7.7,1.18,ink,48);pipe(Y*7.7,Y*8.98,.739,M(0xffde87,LIGHT),24);
 for(int i=0;i<8;i++)pipe(Y*7.7+disk(i*PI/4)*.762,Y*8.98+disk(i*PI/4)*.762,.047,iron);
 pipe(Y*8.98,Y*9.986,1.01,red,32,.041);
 F=a;
 for(int j=0;j<3;j++){
  V p(j==0?-7.6:9.3+2.8*j,-.1,-46-j*11);
  pipe(p,p+Y*4.94,.046,walnut);
  tri(p+Y*.73,p+Y*4.89,p+V(2.31,.714,0),paper);
  tri(p+Y*.76,p+Y*3.6,p+V(-1.64,.76,0),j?gold:red);
  oval(p,{2.44,.411,.722},ink,24);
 }
 parasol({-1.46,0,-.464});
 for(int j=0;j<13;j++)box({-1.38,.009,-.48+.103*j},{1.17,.014,.103},j%2?ivory:mint);
 V p(.612,0,.196);
 pipe(p,p+Y*.229,.104,red,36,.138);
 ring(p+Y*.229,X,Z,.138,.008,ivory);
 pipe(p+Y*.23,p+Y*.231,.13,sand,42);
 for(int j=0;j<28;j++){auto grip=[&](int k){return p+Y*.168+V(cos(PI*k/28)*.134,sin(PI*k/28)*.14,0);};pipe(grip(j),grip(j+1),.008,gold,10);}
 for(int s:{1,-1})oval(p+V(.13*s,.168,0),.017,gold,16);
 pipe(p+V(.026,.209,0),p+V(.149,.48,.012),.016,mint,18);ring(p+V(.171,.519,.012),X,Y,.041,.01,mint);
 V b(-.643,.226,.206);
 for(int i=0;i<8;i++)grid([&](float u,float v){return b+(disk((i+u)*PI/4+.77*v)*sin(PI*v)+Y*cos(PI*v))*.226;},i%2?paper:i==2?gold:i==0?red:mint,11,28);
}
void dunes(){
 auto desert=[&](float u,float v){
  float x=u*156-78,z=7-v*95;
  float t=.242*z+.063*x+.69*sin(x*.162+z*.122)+.51*cos(x*.24-z*.083);
  float f=powf(.501+.499*sin(t),.62);
  float y=smooth(sat((-z-.9)/12))*(1.87+(-z)*.092+1.44*sin(.31*x+.17*z)
      -4.59*sqrt(.008+1-f)+1.23*fb(x*.069,z*.056));
  return V(x,y,z);
 };
 grid(desert,M(0xe9a352,18),472,356);
 for(int s:{-1,1})for(int j=0;j<13;j++){
  float x=R(1.82,5)*s,z=R(-.79,1.26);
  for(int i=0;i<47;i++){
   float h=R(.065,.35);
   V p(x+R(-.09,.09),0,z+R(-.09,.09));
   stroke3(p,p+Y*h,p+disk(R(0,TAU))*h+Y*h*.74,.006,M(0xaf742a),0,5);
  }
 }
 Frame luggage=pose({-.876,0,-.292},.43,0);kids::bag({},1.21,M(0x1a6669,LINEN));for(int s:{1,-1})form({{.102*s,.39,-.054},{.119*s,.34,-.161},{.125*s,.21,-.203},{.124*s,.075,-.058}},{.021,.027,.026,.017},ink,X,.45);
 pipe({.292,0,.061},{.292,.26,.061},.049,chrome,32);pipe({.292,.257,.061},{.292,.296,.061},.049,ink,32);ring({.292,.299,.061},X,Y,.025,.006,ink);F=luggage;
 Frame a=pose({.929,0,-.516},-.12,0);
 pipe({},Y*2.236,.055,walnut,18);
 for(int j=0;j<2;j++){
  float y=1.583+j*.318;M m=j?mint:walnut;
  box({0,y,.091},{1.018,.254,.066},m);
  tag(j?9:8,{0,y,.129},.921,.25);
  if(j)tri({-.508,y-.127,.091},{-.718,y,.091},{-.508,y+.127,.091},m);
 }
 F=a;
 for(int j=0;j<9;j++){
  V q(-1.48-j*.541,0,-.79-.023*j);pipe(q,q+Y*.694,.041,walnut,12);
  if(j)stroke3(q+Y*.58,q+V(.27,.37,.012),q+V(.541,.58,.023),.017,ivory,.017,14);
 }
 for(int i=0;i<12;i++){
  float x=-1.52+.736*i,y=6.28+.274*sin(i*1.06);
  V p(x,y,-24.23-i*.475);
  if(i%4==0)for(int s:{1,-1})stroke3(p,p+V(s*.19,.31,0),p+V(s*.66,.224,0),.04,ink,.005,8);
 }
}
void pine(V p,float h){
 Frame old=place(p);
 pipe({},Y*h,.043*h,walnut,12,.004*h);
 for(int l=0;l<9;l++){
  float y=h*(.167+l*.098),w=h*(.268-.025*l);
  for(int j=0;j<10;j++){
   float a=j*.628+2.3*l+R(-.107,.107);
   V q=Y*y+disk(a)*w*R(.72,1.09);
   V b=Y*(y+w*.36);
   pipe(b,q,.094*w,walnut,6,.009*w);
   for(int k=1;k<=4;k++){
    float u=k*.24;V r=mix(b,q,u);
    Frame f=pose(r,a*-1,.0);
    oval({},V(.29,.125,.156)*w,M(0x23433c,LEAF),10,.23);
    oval(Y*(.096*w),V(.284,.111,.166)*w,ice,10,.125);
    F=f;
   }
  }
 }
 F=old;
}
void snow(){
 grid([](float u,float v){
  float x=48*u-24,z=6-41*v;
  return V(x,smooth(sat(-z-1.54))*(.31*fb(x*.6,z*.74)+.041*(-z-2)),z);},ice,134,143);
 for(int j=-9;j<=9;j++){
  V p(j*4.12,-2,-22.5+R(-5,3));float h=R(5,12);
  pipe(p,p+Y*h,7,M(0x6f839d,ROCK),9,0);
  pipe(p+Y*(.619*h),p+Y*h,2.73,ice,9,0);
 }
 for(int i=0;i<13;i++)pine({-12+2.2*i,0,-12+R(-1.96,1.92)},R(4.25,8.1));
 for(int i=0;i<4;i++)pine({-2.16-i*1.02,0,-1.94-i*.748},R(3.58,5.31));
 Frame f=pose({2.08,.08,-6.92},-.21,0);
 box({0,1.49,0},{5.16,2.98,4.1},walnut);
 for(int j=0;j<15;j++)pipe({-2.691,.1+.2*j,2.073},{2.691,.1+.2*j,2.073},.116,j%2?walnut:oak,14);
 tri({-2.6,2.94,2.05},{2.6,2.94,2.05},{0,5.17,2.05},walnut);
 for(int s:{1,-1}){
  Frame g=pose({1.552*s,3.935,0},0,0,-s*.684);
  box({0,0,0},{4.08,.188,5.29},ebony);
  soft({0,.17,0},{4.118,.247,5.27},.109,ice,4);F=g;
  box({s*1.463,1.736,2.204},{1.148,1.24,.146},ebony);
  for(int j:{1,-1})for(int k:{1,-1})
   box({s*1.463+j*.261,1.736+k*.279,2.287},{.464,.493,.043},M(V(2.22,1,.26),LIGHT));
  soft({s*1.463,1.117,2.307},{1.347,.111,.34},.048,ice);
 }
 box({0,1.39,2.264},{1.06,2.349,.184},jade);oval({.38,1.452,2.371},.065,brass,16);
 box({0,2.88,2.266},{1.69,.418,.062},ink);tag(10,{0,2.88,2.305},1.4,.412);
 for(int i=0;i<3;i++)box({0,.242-.079*i,2.389+.32*i},{1.5,.155,.32},walnut);
 F=f;
 f=pose({.653,0,-.218},-.28,0);
 oval(Y*.325,{.418,.415,.412},ice,56,.006);oval(Y*.908,.289,ice,52,.005);
 for(int s:{1,-1}){
  oval({s*.092,.946,.269},.026,ink,16);
  V p(s*.67,.777,.017);
  pipe({s*.243,.499,0},p,.024,walnut,12,.016);
  pipe(p-V(.111*s,.073,0),p+Y*.147,.013,walnut);
 }
 pipe({0,.893,.232},{0,.868,.502},.047,0xf16b19,22,.003);
 for(int j=-2;j<=2;j++)oval({j*.035,.785+.008*j*j,.263},.012,ink,12);
 for(int j=-1;j<=1;j++)oval({0,.363+j*.145,.412-.027*j*j},.024,ink,12);
 ring(Y*.684,X,Z,.241,.061,red,48);soft({.122,.517,.365},{.113,.355,.056},.022,red);
 pipe(Y*1.135,Y*1.361,.207,mint,40,.146);
 ring(Y*1.141,X,Z,.199,.036,ivory);
 oval(Y*1.378,.052,red,20);
 F=f;
}

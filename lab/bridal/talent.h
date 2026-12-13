const M suit(0x373e51,LINEN),lapel(0x475260,LINEN),skin(0xe9a171),curls(0x472a25),pelt(0xf6e9d6,LINEN);
void arc(V a,V b,V c,float r,M m){
 V last=a;
 for(int i=1;i<=20;i++){
  float t=i/20.f;
  V q=mix(mix(a,b,t),mix(b,c,t),t);
  pipe(last,q,r,m,10,r,false);last=q;
 }
}
void tuft(V p,V d,float w,float h,M m){
 V prev=p;
 for(int i=1;i<=14;i++){
  float u=i/14.f;
  V v=p+d*u+Y*(4*h*u*(1-u));
  pipe(prev,v,w*(1-(u-1/14.f)*(u-1/14.f)),m,22,w*(1-u*u),false);
  prev=v;
 }
}
void kitten(){
 oval({0,0,0},{.154,.186,.119},pelt,42);
 arc({-.08,-.13,.02},{-.317,-.16,.084},{-.244,.073,.11},.029,pelt);
 oval({-.244,.073,.11},.029,pelt,16);
 V o(0,.138,.032);
 oval(o,{.165,.135,.13},pelt,60);
 for(float s:{-1.f,1.f}){
  V a=o+V(s*.103,.076,0);
  pipe(a,a+V(s*.035,.103,0),.059,pelt,32,.004);
  tri(a+V(-.043,0,.054),a+V(.043,0,.054),a+V(s*.035,.091,.015),0xf29385);
  V b=o+V(s*.066,.005,.115);
  arc(b-X*.029,b+Y*.023+Z*.009,b+X*.029,.0045,0x45221a);
  for(int j=-1;j<=1;j++){
   V c=o+V(s*.076,-.034,.113);pipe(c,c+V(s*.126,j*.025,.025),.0013,ivory,5);
  }
  oval({.077*s,-.031,.102},{.041,.083,.043},pelt,32);
  oval({.076*s,-.15,.06},{.044,.042,.046},pelt,28);
  arc(o+V(0,-.036,.131),o+V(.014*s,-.056,.135),o+V(.024*s,-.038,.13),.0025,0x512a27);
 }
 oval(o+V(0,-.026,.129),{.014,.009,.006},0xcb7064,28);
 ring({0,.039,0},X,Z,.145,.011,ruby);oval({0,.023,.152},.022,gilt,24);
}
void portraitHead(){
 // groom, simplified proportions. eyes closed during hug
 auto old=place(Y*1.579,X,V(0,.965,.262),V(0,-.262,.965));
 oval({0,0,0},{.225,.212,.206},skin,68);
 for(float s:{-1.f,1.f}){
  oval({s*.218,0,0},{.04,.055,.032},skin,32);
  V p(.087*s,.002,.193);
  arc(p-X*.037+Z*(s*.014),p+Y*.026+Z*.008,p+X*.037-Z*(s*.014),.006,curls);
  p=p+Y*.049-Z*.006;
  arc(p-X*.043+Z*(s*.018),p+Y*.022,p+X*.043-Z*(s*.018),.008,curls);
 }
 oval({0,-.025,.202},{.019,.016,.016},skin,24);
 arc({-.052,-.075,.188},{0,-.115,.193},{.052,-.075,.188},.004,0x68221e);
 oval({0,.12,-.044},{.242,.151,.222},curls,64);
 for(int j=0;j<13;j++){
  V p(-.175+j*.027,.177,.073);
  tuft(p,V(.135-j*.029,-.063-R(.001,.089),.115),R(.034,.065),R(.024,.074),curls.scale(R(.6,1.48)));
 }
 for(int j=0;j<11;j++){
  V p(.049+j*.011,.151+j*.004,.155);
  tuft(p,V(-.25,.002-j*.012,.037),.037,.097-j*.011,curls.scale(R(.78,1.4)));
 }
 for(int j=0;j<36;j++){
  float t=PI*j/35;
  V d=V(cos(t),0,-sin(t));
  tuft(d*.19+Y*.163,d*.021-Y*R(.156,.203),.049,.024,curls);
 }
 F=old;
}
void groom(){
 auto prev=place({-.06,0,.14});
 for(float s:{-1.f,1.f}){
  V p(.113*s,0,0);
  oval(p+V(0,.064,.074),{.094,.061,.178},{0x35242b,METAL},48);
  pipe(p+Z*.076,p+Z*.076+Y*.029,.075,0x22171c,36);
  oval(p+V(0,.026,.129),{.095,.027,.136},0x25191b,48);
  for(int i=0;i<4;i++){
   V q=p+V(0,.091-.006*i,.105+.017*i);
   pipe(q-X*.047,q+X*.047,.0034,0x1f1512,9);
  }
  for(int j=0;j<34;j++){
   auto leg=[&](float u){return p+V(s*.01*sin(5*u),.073+.798*u,.028*sin(u*PI));};
   auto r=[](float u){return .087+.022*u+.005*cos(90*u)*powf(1-u,4)+.003*sin(43*u);};
   float u=j/34.f,v=(j+1)/34.f;
   pipe(leg(u),leg(v),r(u),suit,48,r(v),false);
   pipe(leg(u)+Z*r(u),leg(v)+Z*r(v),.0015,lapel,6);
  }
  pipe(p+Y*.11,p+Y*.157,.092,lapel,40);
 }
 // tailored waist and shoulders
 pipe(Y*.725,Y*1.268,.217,suit,64,.241);oval(Y*1.265,{.263,.117,.214},suit,54);
 pipe(Y*1.32,Y*1.53,.083,skin,40);
 tri({-.137,1.36,.221},{0,1.021,.273},{.137,1.36,.221},ivory);
 for(float s:{-1.f,1.f}){
  quad({0,1.004,.249},{s*.11,1.368,.193},{s*.205,1.272,.173},{s*.145,1.24,.214},lapel);
  pipe({s*.013,1.327,.212},{.078*s,1.337,.208},.019,ruby,12,.047);
  V p(.236*s,1.25,0),e(.278*s,.913,.146),a(.132*s,.998,.366);
  oval(p,{.089,.095,.1},suit,36);
  pipe(p,e,.09,suit,42,.085);oval(e,.086,suit,34);
  pipe(e,a,.083,suit,42,.064);
  pipe(a,mix(a,e,.1f),.065,ivory,36);
  oval(a+V(-s*.037,.012,.033),{.077,.064,.068},skin,42);
  for(int i=0;i<4;i++)oval(a+V(-s*.068,-.021+i*.022,.084),{.053,.015,.024},skin,18);
 }
 oval({0,1.329,.231},.025,ruby,30);
 rose({-.182,1.273,.234},.93,ruby);
 portraitHead();
 auto old=place({0,1.091,.324});kitten();F=old;
 F=prev;
}

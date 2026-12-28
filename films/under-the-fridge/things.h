// Coordinates in metres. The front of the fridge is z=0.
const M rubber(0x202633),alloy(0xd4dbe3,METAL),ink(0x222636),lemon(0xffb11d),aqua(0x13a89e),crochet(0xeb492f,FIBRE);
const V startPos(-.124,.011,.303), ready(-.012,.011,.272), mouthPos(.022,.011,-.078), deep(.052,.011,-.307), landed(.004,.011,.244);
const float nutR=.023f;
void liftBase(){
 // The model includes an integrated refrigerator. Shorten only the lower panels.
 for(auto &tri:sets[0].tri){
  V p=(tri.a+tri.b+tri.c)/3.f;
  auto fridge=[](V v){return v.x>1.995f&&v.x<2.673f&&v.z>-1.99f&&v.z<-1.18f;};if(fridge(tri.a)&&fridge(tri.b)&&fridge(tri.c)){
   for(auto v:{&tri.a,&tri.b,&tri.c})if(v->y<.04f&&v->y>=0&&v->x>=1.99f&&v->x<=2.69f)v->y=.119f+.52f*v->y;
  }
  // Slide the freestanding breakfast cabinet back along its own wall.
  if(p.z>-.55&&p.z<1.308&&p.x>2.02&&p.x<2.69&&p.y>.003){
   for(auto v:{&tri.a,&tri.b,&tri.c})v->z+=.827f;
  }
 }
}
void baseDetail(){
 box({.02,.116,-.366},{.644,.022,.624},rubber);
 box({.02,.125,-.029},{.66,.02,.055},M(0x40555a));
 box({.02,.133,-.004},{.659,.005,.008},alloy);
 for(int i=0;i<42;i++) box({-.27+.014*i,.116,-.0004},{.009,.009,.007},ink);
 for(float x:{-.243f,.283f})for(float z:{-.091f,-.601f}){
  V p(x,0,z);
  pipe(p,p+Y*.021,.031,rubber,34);
  pipe(p+Y*.021,p+Y*.086,.018,steel,20);
  pipe(p+Y*.061,p+Y*.114,.027,ink,20);
  for(int i=0;i<6;i++)ring(p+Y*(.023+.005*i),X,Z,.019,.001,alloy);
  ring(p+Y*.016,X,Z,.03,.0016,teal);
 }
 for(int i=0;i<5;i++)box({.017,.102,-.17-.092*i},{.44,.006,.011},ironK);
 box({.02,.056,-.665},{.642,.12,.009},M(0x142229));
 for(int i=0;i<8;i++)box({-.29f+.074f*i,.069,-.678},{.009,.073,.03},steel);
 // Thin grooves at actual floor joints, plus lint in sheltered spots.
 for(int i=-4;i<6;i++)box({0,.00006f,.087f+.178f*i},{1.92,.00013,.00064},M(0x794023));
 for(int i=0;i<250;i++){
  V p(R(-.29,.319),.0005,R(-.61,.065));
  if(p.z>-.2&&abs(p.x)<.11&&i%4)continue;
  oval(p,V(R(.0004,.0021),.00048,R(.0003,.0009)),i%3?0x825330:0xf2c184,6);
 }
}
void nut(V p,float theta,float lift=0){
 auto f=pose(p,theta,lift);
 M gold(0xf69924,METAL),edge(0xffca62,METAL),bore(0x86532a,METAL);
 auto rim=[](int j,float r,float y){return disk((j+.5)*TAU/6)*r+Y*y;};
 for(int j=0;j<6;j++){
  V p=rim(j,nutR,0),q=rim(j+1,nutR,0);
  quad(p-Y*.0074,q-Y*.0074,q+Y*.0074,p+Y*.0074,gold.scale(j%2?.98:.79));
  for(int s:{-1,1}){
   quad(p+Y*(s*.0074),q+Y*(s*.0074),q*.90+Y*(s*.0105),p*.90+Y*(s*.0105),edge);
   for(int k=0;k<8;k++){
    V a=mix(p,q,k/8.f),b=mix(p,q,(k+1)/8.f);
    V y=Y*(s*.0105);
    quad(a*.9+y,b*.9+y,b.unit()*.0112+y,a.unit()*.0112+y,gold);
    quad(a.unit()*.0112+y,b.unit()*.0112+y,b.unit()*.0096+y*.81,a.unit()*.0096+y*.81,edge);
    quad(a.unit()*.0096+y*.81,b.unit()*.0096+y*.81,b.unit()*.0096,a.unit()*.0096,bore);
   }
  }
 }
 for(int i=0;i<156;i++){
  auto helix=[](int j){return disk(j*TAU/28)*.0094+Y*(.0081-j*.000106);};
  pipe(helix(i),helix(i+1),.0006,edge.scale(.55),5,-1,false);
 }
 F=f;
}
void yarn(V p,float r,int a,int b,float spin){
 auto f=pose(p,spin,.5);
 oval({},V(r*.95),M(a,FIBRE),40);
 for(int k=0;k<4;k++){
  auto save=pose({},k*1.3,.15+.72*k,k*.92);
  for(int i=-5;i<=5;i++){
   float q=i*.081;
   ring(Y*(q*r),X,Z,r*sqrtf(1-q*q),r*.049,M((k==1||k==3)?b:a,FIBRE),36);
  }
  F=save;
 }
 F=f;
}
void lost(){
 yarn({-.155,.029,-.239},.029,0xe84030,0xff9f55,.32);
 yarn({.163,.037,-.283},.036,0x1a9996,0x6fe6b8,1.4);
 yarn({-.023,.025,-.486},.024,0xec963d,0xffdc6e,-.4);
 // Well-worn cloth mouse, piping and tail.
 auto f=pose({-.058,.0255,-.384},.62,0);
 oval({0,0,0},{.026,.025,.048},M(0x72a5c7,FIBRE),38);
 for(float s:{-1.f,1.f}){
  oval({.016*s,.009,.032},{.0035,.004,.0035},ink,18);
  oval({.018*s,.024,.009},{.012,.013,.005},M(0xf0abb3,FIBRE),24);
  oval({.015*s,.010,.035},.0009,ivory);
 }
 oval({0,-.002,.047},.006,redPaint,18);
 stroke3({0,0,-.04},{-.045,-.024,-.07},{-.075,-.024,-.026},.0026,0xf79497,.0014);
 F=f;
 V p(.113,.018,-.45);
 oval(p,.018,brass,40);ring(p,X,Z,.018,.0012,gilt);
 ring(p+Y*.021,X,Y,.005,.0015,gilt);
 for(int j:{-1,1})oval(p+V(j*.009,.006,.014),.0022,ink);
 V s(-.182,.001,-.273);
 stroke3(s,{-.144,.001,-.12},{-.135,.001,-.225},.0016,crochet,.0017,30);
 for(int i=0;i<7;i++)box({-.28+i*.08,.0031,-.57},{.045,.006,.038},i%2?ruby:jade);
}
void repair(){
 auto f=pose({-.434,.033,.517},-.13,0);
 cushion({0,0,0},{.158,.029,.071},M(0x194749));
 cushion({0,.025,0},{.157,.009,.070},M(0xcf5423));
 box({0,.036,0},{.297,.006,.121},M(0x302d32));
 for(int i=0;i<9;i++){
  V c(-.132+.022*i,.039,-.024);
  pipe(c,c+Y*.018,.007,alloy,20);pipe(c+Y*.018,c+Y*.0185,.0055,iron,6);
 }
 for(int j=0;j<2;j++){
  V c(-.06,.046,.011+.022*j);
  pipe(c-X*.081,c+X*.036,.003,alloy);
  pipe(c+X*.036,c+X*.141,.009,j?teal:ochre,18);
 }
 F=f;
 f=pose({-.195,.005,.42},.28,0);
 box({-.039,0,0},{.159,.008,.021},alloy);
 ring({-.116,0,0},X,Z,.016,.005,alloy,40);
 for(float s:{-1.f,1.f})beam({.035,0,.007*s},{.068,0,.019*s},.009,.011,alloy);
 F=f;
}
V rulerTip(){
 float reach=S(8.3,11.5);
 return mix(V(-.316,.004,.328),V(.027,.017,-.057),reach)+
 V(.016,-.004,-.23)*S(11.84,12.82)+V(-.019,.022,.13)*S(12.9,13.65)+V(.02,-.021,-.11)*S(13.7,14.26)+V(-.36,.045,.682)*S(14.53,17.25);
}
V rulerDir(){return V(-.49-.6*(1-S(8,11)),.061,1).unit();}
void ruler(){
 V dir=rulerDir(),ax=Y.cross(dir).unit(),up=dir.cross(ax);
 auto f=place(rulerTip(),ax,up,dir);
 box(Z*.212,{.034,.005,.424},M(0xf4b85f,WOOD));
 box(Z*.212-X*.0165+Y*.0025,{.001,.0006,.424},M(0xf4d998));
 for(int i=0;i<203;i++){
  float l=(i%5==0?.014:.005)+(i%10==0?.007:0);
  box({.017-.5*l,.00257,.002f*i+.003f},{l,.0003,.0007},ink);
 }
 ring({0,.0028,.407},X,Z,.004,.001,brass,22);
 F=f;
}
float grip(){return S(28.78,29.52)-S(38.15,38.84);}
V cargo(){
 float u=S(30.88,37.98);
 return mix(deep,landed,u)+V(.027,.017,0)*(4*u*(1-u))+Y*.005*(H(29.55,30.1)-H(37.97,38.4));
}
V nutPos(){
 float s=sat((t-2.64)/2.37),q=s*(2-s);
 V p=mix(startPos,ready,S(.22,1.57));
 p=mix(p,mouthPos,q)+V(.038,.008,0)*sin(PI*q);
 p=p+Y*(.0032*abs(sin(q*PI*5))*(1-q));
 p=mix(p,deep,S(11.84,12.82));
 if(t>=29.55)p=cargo();
 float up=H(40.72,41.88);
 return p+V(-.155,.181,.004)*up+V(.008,.012,0)*B(43.6,.32);
}
float spinNut(){return -.48+.48*H(.24,1.62)+10.472*(1-powf(1-sat((t-2.64)/2.37),2))+.524*H(11.92,12.8)+.49*H(41,42);}
V toProbe(){return V(-.57,.023,1).unit();}
V headCenter(){
 V p=mix(V(-.510,.023,.322),V(-.089,.039,.096),S(15.94,19.16));
 p=mix(p,V(-.106,.039,-.066),S(19.89,23.43));
 p=p+V(.049,.012,-.036)*B(24.27,.85);
 p=mix(p,cargo()+toProbe()*.058,S(24.5,28.04));
 p=p+V(-.452,.012,.116)*S(38.86,41.61);
 return p;
}
V handle(){return headCenter()+V(-.124,.042,.465)+V(-.006,.006,.009)*sin(1.3*t);}
V hose(float u){
 V a=headCenter()+toProbe()*.071,b=handle();
 return mix(a,b,u)+V(-.065,.013,.008)*sin(PI*u)*sin(PI*u);
}
void probe(){
 V d=toProbe(),ax=Y.cross(d).unit(),up=d.cross(ax);
 V p=headCenter();
 auto f=place(p,ax,up,d);
 pipe({0,.008,0},{0,.008,.074},.012,rubber,40);
 for(int i=0;i<6;i++)pipe({0,.008,.035+.005*i},{0,.008,.037+.005*i},.0125,steel,28);
 pipe({0,.008,.001},{0,.008,.029},.014,ochre,40);
 pipe({0,.008,-.002},{0,.008,.005},.0128,alloy,40);
 pipe({0,.008,-.004},{0,.008,-.002},.0097,rubber,32);
 oval({0,.008,-.004},{.006,.006,.002},M(0x255678,METAL),24);
 for(int i=0;i<6;i++){
  float a=TAU*i/6;
  oval({.0108*cosf(a),.008+.0108*sinf(a),-.003},.00155,M(0xfff8cb,LIGHT));
 }
 for(float s:{-1.f,1.f}){
  float span=.029+.012*(S(27.53,28.33)-S(38.95,40.22))-.021*grip();
  V k(.012*s,.004,.002),m((span+.004)*s,.002,-.028),n(span*s,0,-.067);
  beam(k,m,.005,.006,alloy);beam(m,n,.006,.005,alloy);
  beam(n,n+V(-.004*s,0,-.005),.005,.005,alloy);
  box({span*s,.001,-.054},{.003,.011,.018},rubber);
  pipe(m-Y*.004,m+Y*.004,.0049,brass,14);
  pipe(k-Y*.004,k+Y*.004,.0044,ink,14);
 }
 F=f;
 for(int j=0;j<71;j++){
  V a=hose(j/71.f),b=hose((j+1)/71.f);
  pipe(a,b,.0065,rubber,16);
  pipe(a,mix(a,b,.34),.0074,M(j%8?0x3a4245:0xe58f32),14);
 }
 V centre=handle();
 f=pose(centre,-.32,0);
 pipe({},Z*.138,.023,rubber,24);
 pipe({},Z*.033,.027,ochre,24);
 pipe(Z*.113,Z*.14,.025,ochre,24);
 for(int i=0;i<5;i++)pipe({0,0,.044+.012*i},{0,0,.047+.012*i},.024,iron,20);
 box({0,.039,.073},{.019,.053,.024},ink);
 auto screen=pose({0,.092,.091},.55,.015,0);
 cushion({},{.080,.051,.010},rubber);
 cushion({0,0,.005},{.078,.049,.007},ochre);
 box({0,0,.012},{.146,.086,.003},ink);
 monitor=F;
 panel({0,0,.014},X*.139,Y*.078,M(0xffffff,58));
 F=screen;F=f;
}

// Hooded signal crew, scaled for the long lens across the wet apron.
void watchman(V p,float turn,float height,float gesture){
 V u=disk(turn)*height;
 Frame f=place(p,u,Y*height,u.cross(Y));
 F.y=F.y+V(gesture<0?.045:-.104,0,.091);
 M rubberBoot(0x161713,RUB),coat(0xae601c,IRONPLATE),pants(0x2d352d,BOARD),tape(0x929585,IRONPLATE);
 auto sleeve=[&](V a,V b,float r,float r2,M color){
  V axis=(b-a).unit(),v=ortho(axis),w=v.cross(axis);
  float seed=R()*4;
  skin(19,23,color,[&](float i,float t){
   float ph=i*TAU;
   V line=v*cosf(ph)+w*sinf(ph);
   return mix(a,b,t)+line*(mix(r,r2,t)*(1.016+.038*sinf(22*t+sin(3*ph+seed)*3)+.085*(noise(a+line*5+V(t*8))-.5)+.023*sinf(11*ph+t*4)));
  });
 };
 for(int s:{-1,1}){
  V foot(s*(gesture>.8?.226:.168),.069,s*(gesture>.8?.136:.138)),knee(s*.157,.522,.054+s*.078),hip(s*.11,.89,-.03);
  oval(foot+Z*.062,{.079,.074,.163},rubberBoot,20);
  pipe(foot,foot+Y*.327,.066,rubberBoot,15,.094);
  sleeve(foot+Y*.29,knee,.092,.085,pants);
  sleeve(knee-Y*.034,hip,.087,.129,pants);
 }
 sleeve({0,.747,-.038},{0,1.411,.044},.211,.191,coat);
 oval({0,1.361,.048},{.249,.132,.169},coat,26);
 pipe({0,.936,-.016},{0,.988,-.01},.224,tape,24,.222);
 pipe({0,1.237,.023},{0,1.288,.028},.214,tape,24,.211);
 oval({0,1.554,.076},{.148,.183,.15},coat,24);
 oval({0,1.55,.173},{.105,.132,.061},seal,22);
 oval({0,1.549,.207},{.078,.105,.057},M(0x5e3525,LEATHER),22);
 oval({0,1.535,.263},{.018,.024,.014},M(0x7b432b,LEATHER),14);
 oval({0,1.471,.191},{.124,.054,.062},ink,18);
 for(int j:{-1,1}){
  pipe({j*.084,1.491,.204},{j*.107,1.326,.247},.006,seal);
  box({j*.104,1.155,.172},{.075,.087,.034},coat);
  pipe({j*.029,1.566,.257},{j*.057,1.571,.249},.007,seal);
 }
 rope({0,.795,.186},{0,1.437,.236},{0,.001,.017},.008,ink);
 oval({0,1.656,.173},{.121,.051,.126},coat,22);
 for(int s:{-1,1}){
  V sh(.192*s,1.365,.044);
  float a=s>0?gesture:.722f;
  V elbow=sh+V(s*cosf(a)*.26,sinf(a)*.235,.128);
  if(gesture<0)elbow=sh+V(.179*s,-.239,.114);
  V hand=elbow+V(s*cosf(a+.496)*.267,sinf(a+.496)*.267,.063);
  if(gesture<0)hand=elbow+(s==1?V(-.209,.216,.127):V(-.046,-.218,.17));
  oval(sh,V(.091),coat,16);
  sleeve(sh,elbow,.089,.073,coat);
  oval(elbow,V(.079),coat,16);
  sleeve(elbow,hand,.074,.052,coat);
  pipe(mix(elbow,hand,.58f),mix(elbow,hand,.783f),.077,tape,18,.071);
  oval(hand,{.052,.083,.057},rubberBoot,16);
  if(s==1 && gesture<0){box(hand+Y*.045,{.059,.164,.067},seal);pipe(hand+Y*.12,hand+Y*.232,.005,ink);}
  if(s==1 && gesture>0){
   V axis=V(.58*cosf(a),.845,.09).unit();
   pipe(hand-axis*.11,hand+axis*.11,.025,seal,10);
   pipe(hand+axis*.095,hand+axis*.39,.024,alarmRed,16,.021);
   lamp(hand+axis*.24,{.53,.019,.004},-Y,-.36,.079);
  }
 }
 F=f;
}
void hawser(V p){
 box(p+Y*.058,{.67,.116,.544},ink);
 pipe(p,p+Y*.389,.189,ink,29,.148);pipe(p+Y*.366,p+Y*.463,.253,golden,31,.242);
 for(int i=0;i<4;i++)ring(p+Y*(.155+i*.049),X,Z,.209,.026,walnut,40);
 for(int s:{-1,1})for(int j:{-1,1})pipe(p+V(s*.263,.104,j*.197),p+V(s*.263,.143,j*.197),.032,alu,6);
}
void gantry(V p,float r){
 Frame f=place(p,X*r,Y*r,Z*r);
 for(int s:{-1,1}){
  for(int j:{-1,1})beam({s*1.77,0,j*1.22},{s*1.11,4.689,j*.64},.427,.45,ink);
  for(int j=0;j<13;j++){float y=.25+.35*j,x=s*(1.77-y*.141);pipe({x,y,-1.22+.124*y},{x,y,1.22-.124*y},.036,ink);}
 }
 box({0,4.719,0},{4.47,.62,2.8},ink);
 box({0,5.62,0},{3.24,1.96,1.9},green);opening({.47,5.97,1},1.49,.638,3,ink,true,1);
 beam({-.45,6.23,0},{-3.16,9.68,0},.318,.34,ink);
 for(int j:{-1,1}){
  V a(1.06,4.99,j*.586),b(12.386,12.426,j*.226),v(0,.812,0);
  pipe(a,b,.109,golden);pipe(a+v,b,.11,golden);
  for(int k=0;k<19;k++)pipe(mix(a,b,k/19.f),mix(a+v,b,(k+1)/19.f),.067,ink);
  rope({-3.15,9.68,0},b,-Y*.392,.022,ink);
  pipe(b,b-Y*6.15,.03,ink);
  oval(b,V(.128),alarmRed,10);
 }
 F=f;
}
void quay(){
 rig[0]={{2.144,.996,10.053},{-.206,1.417,-1.247},43,.029,.939};
 rig[1]={{-4.068,1.25,7.771},{-.252,1.385,-1.081},53,.025,1.09};
 box({0,-.647,-12.047},{28,1.294,25.131},tar);
 sea(-1.5);
 box({-3.227,2.418,-5.613},{5.718,4.84,5.138},lime);
 for(int j:{-1,1})opening({-3.215+1.316*j,1.844,-2.993},2.347,1.592,4,jade,true,j<0?0:1);
 for(int j=0;j<2;j++){
  V a(-1.911+.502*j,1.81,-2.788);
  for(int k=0;k<12;k++)box3(a+Y*(.031*k),X*.495,Y*.026+Z*.009,Z*.012,ink);
  box(a-Y*.283,{.395,.219,.01},lime);
 }
 for(int i=0;i<11;i++)box({-3.224,.041+i*.081,-2.986},{5.726,.077,.101},jade.scale(R(.68,1.211)));
 box3({-3.286,3.017,-2.496},X*6.12,Y*.085,Z*1.807-Y*.247,ink);
 for(int j=0;j<49;j++)pipe({-6.22+j*.125,3.074,-3.18},{-6.22+j*.125,2.914,-1.601},.028,green);
 for(float x:{-4.73f,-2.056f,-.623f})downpipe(x,3.97,-2.886,.06,ink);
 box({-3.189,3.757,-2.982},{5.41,.85,.142},green);
 label(24,{-3.189,3.757,-2.899},4.77,.588);
 for(int i=0;i<3;i++)fixture({-5.51+2.251*i,2.747,-1.886},V(8,3.64,1.31),.18);
 for(int i=0;i<6;i++){
  V a(2.063+3.153*i,0,-5.05-.958*i);
  marker(a,true);
  if(i)wire(a+Y*4.11,a+V(-3.153,4.11,.958),3,.371);
 }
 gantry({4.79,0,-12.607},.792);gantry({-5.417,0,-17.3},1.02);
 // Painted warning panel. The red beacon sits over the near post.
 for(int j:{-1,1})pipe({-1.964+j*.71,0,-.149},{-1.964+j*.71,2.103,-.149},.036,metal,12);
 box({-1.964,1.548,-.149},{1.782,.84,.093},creamcoat);
 box({-1.964,1.548,-.093},{1.709,.784,.032},red);
 label(20,{-1.964,1.548,-.066},1.265,.479,M(V(1.1,1.03,.87)));
 for(int s:{-1,1})for(int j:{-1,1})pipe({-1.964+s*.794,1.55+j*.33,-.074},{-1.964+s*.794,1.55+j*.33,-.053},.022,alu,6);
 V bl(-1.254,2.102,-.149);
 pipe(bl,bl+Y*.083,.125,ink,26);
 pipe(bl+Y*.078,bl+Y*.252,.102,alarmRed,24,.093);
 for(int k=0;k<6;k++)ring(bl+Y*(.119+k*.021),X,Z,.104,.004,red,28);
 lamp(bl+Y*.194+Z*.145,{1.97,.044,.011},-Y,-.53,.107);
 lamp({-2.317,3.859,.683},{2.219,1.73,1.088},-Y,-.17,.354);
 lamp({1.962,2.63,-3.183},{5.148,11.31,16.43},Z,-.39,.233);
 rail({-6,.011,.333},{6,.011,.333},.868,1.35);
 for(int j=0;j<9;j++){
  V a(-5.38+1.35*j,0,.332);
  pipe(a,a+Y*.899,.05,ink,12);pipe(a+Y*.839,a+Y*.968,.063,golden,14);
 }
 watchman({.588,0,-.692},.32,1.027,.935);
 watchman({2.694,0,-2.796},.56,.963,-.15);
 
 life({-3.741,.572,.427});
 hawser({-2.783,0,.228});hawser({2.574,0,.171});
 for(int i=0;i<19;i++)rubber({-9.6+i*1.05,-.721,.691},.346);
}

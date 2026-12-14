// Frozen quay pose asset. Include after the ferry materials and rig.
// Reserve 28 for clothing, outside the steel path and below the text slots.
constexpr int RAINWEAR=28;
// Hooded signal crew, scaled for the long lens across the wet apron.
void watchman(V p,float turn,float height,float gesture){
 V u=disk(turn)*height;
 Frame f=place(p,u,Y*height,u.cross(Y));
 F.y=F.y+V(gesture<0?.045:-.104,0,.091);
 M rubberBoot(0x161713,RUB),coat(0xae601c,RAINWEAR),pants(0x2d352d,BOARD),tape(0x929585,RAINWEAR);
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

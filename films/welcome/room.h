const M teak(0x78432a,WOOD),jade(0x13625a,PAINT),dark(0x252d32,METAL),lacquer(0xab271e,PAINT),paper(0xfff5cf),flesh(0xd48a67,SKIN),blue(0x224265,CLOTH),wine(0x9c2724,CLOTH);
void screw(V p,float r,float a=0){
 pipe(p,p+Z*(.28*r),r,chrome,32);
 V u=X*cosf(a)+Y*sinf(a),v=X*-sinf(a)+Y*cosf(a);
 panel(p+Z*(.3*r),u*(1.43*r),v*(.22*r),iron);
 panel(p+Z*(.3*r),v*(1.43*r),u*(.22*r),iron);
}
void room(){
 box({0,1.7,-.07},{18,8,.14},M(0xe7d4ae,PLASTER));
 box({0,-.07,1.8},{9,.14,5},M(0xbda687,PLASTER));
 for(int x=-42;x<43;x++)for(int y=0;y<8;y++){
  box({.152f*x,.152f*y+.076f,.009f},{.149,.149,.018},jade.scale(R(.6,1.18)));
 }
 box({0,1.24,.035},{15,.07,.07},teak);box({0,1.267,.072},{15,.008,.008},brass);
 for(float i:{-.76f,1.03f}){
  box({i,1.58,.032},{.111,3.4,.074},teak);
  box({i,1.58,.071},{.015,3.4,.01},brass);
 }
 box({.12,2.946,.028},{1.534,.43,.064},teak);
 stamp(3,{.12,2.946,.062},X*1.485,Y*.387);
 for(float x:{-1.12f,1.38f,-.41f,.45f}){
  box({x,1.653,.034},{.404,.49,.06},teak);
  stamp(4,{x,1.65,.066},X*.37,Y*.451);
 }
 for(int i=-18;i<=18;i++){
  float x=i*.07;
  box({x,3.34,.072},{.044,.33,.14},teak.scale(R(.74,1.13)));
 }
 for(int k=0;k<10;k++){
  float x=-1.592f-k*.24f;
  box({x,2.06,.041},{.235,1.56,.049},M(0x6b8a83,PAINT));
  box({x-.115f,2.06,.08},{.03,1.61,.113},teak);
  for(float y:{1.37f,2.15f,2.76f})box({x,y,.09},{.236,.025,.074},oak);
 }
 // Recessed letter chute. Front face at 0.235, cavity ends at 0.024.
 box({0,2.37,.019},{.535,.506,.02},iron);
 for(int s:{-1,1}){
  box({s*.258f,2.37,.134},{.024,.49,.196},lacquer);
  box({0,2.37f+s*.246f,.13},{.553,.017,.222},lacquer);
 }
 box({0,2.286,.223},{.521,.306,.024},lacquer);
 box({0,2.565,.223},{.521,.083,.024},lacquer);
 box({0,2.48,.038},{.51,.096,.03},M(0x171719));
 for(int s:{-1,1}){
  box({s*.23f,2.48,.223},{.067,.086,.024},lacquer);
  box({0,2.481f+s*.042f,.241},{.41,.011,.016},brass);
  box({s*.2f,2.48,.24},{.009,.086,.016},brass);
  for(int a:{-1,1})screw({s*.231f,2.279f+a*.126f,.236},.006,a+s);
 }
 stamp(0,{0,2.315,.236},X*.423,Y*.171);
 pipe({0,2.184,.235},{0,2.184,.255},.026,brass,32);
 pipe({0,2.184,.255},{0,2.184,.257},.019,iron,32);
 box({0,2.184,.258},{.005,.021,.003},brass);
}
void ladder(float x){
 auto old=place({x,0,.43});
 for(int j:{-1,1}){
  V axis={0,2.845,-.265};
  box3({j*.248f,1.43,.055},axis,X*.055,Z*.074,teak);
  box({j*.248f,2.797,-.069},{.056,.08,.077},iron);
  for(int k=0;k<10;k++){
   float h=.17+.272*k;
   screw({j*.248f,h,.226f-.093f*h},.008,k);
  }
 }
 for(int k=0;k<10;k++){
  float h=.17+.272*k;box({0,h,.19f-.093f*h},{.47,.046,.085},oak);
 }
 F=old;
}
void sign(){
 box({.576,2.37,.034},{.485,.485,.04},dark);
 stamp(2,{.576,2.37,.055},X*.47,Y*.47);
 for(int x:{-1,1})for(int y:{-1,1})screw({.576f+x*.215f,2.37f+y*.215f,.056},.009,.8*x);
}
void plane(V tip,V axis,float bank){
 V u=(axis.cross(Y)).unit(),v=u.cross(axis);
 V side=u*cosf(bank)+v*sinf(bank),up=v*cosf(bank)-u*sinf(bank);
 for(int j:{-1,1}){
  V tail=tip-axis*.204,crease=tail+side*(.011*j),edge=tail-axis*.014+side*(.091*j)+up*.024;
  tri(tip,edge,crease,paper);
  tri(tip,crease,tail-up*.028,M(0xe0c899));
  tri(tip,edge,edge+up*.008,paper);
 }
}

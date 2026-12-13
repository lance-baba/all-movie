// Anatomical grip: the four fingers reach under the handle, the thumb crosses above.
void gripHand(){
 V hub(.194,-.020,.054);
 V palm=hub+V(.021,-.003,-.03);
 form({palm+V(.064,.025,-.006),palm+V(.029,.0,-.001),palm,palm+V(-.038,0,0),palm+V(-.052,0,.002)},
      {.029,.041,.041,.031,.011},skin,Y,.49,32,34);
 for(int i=0;i<4;i++){
  float width=(1-.09*abs(i-1));
  V a=hub+X*((i-1.5)*.0208);
  V u=a+V(.004,-.012,-.029),v=a+V(.003,-.031,-.009);
  V p=a+V(0,-.028,.013),q=a+V(-.004,-.012,.0285);
  V end=a+V(-.009,.011-.004*abs(i-1),.029);
  form({u,v,p,q,end,mix(q,end,1.27f)},{.013,.011,.011,.0098,.0089*width,.001},skin,X,.99,26,34);
  V n=mix(q,end,.85)+Z*.0081;
  Frame old=place(n,X,Y+X*(-.21),Z);
  oval({},{.0059*width,.007,.0016},0xdca48b,28);
  stroke3({-.004,.004,.001},{0,.006,.0014},{.004,.004,.001},.00046,0xf4dacc,.00048,8);
  F=old;
  for(float t:{.004f,.006f})stroke3(q-X*.005+Z*.008-Y*t,q+Z*.011-Y*t,q+X*.005+Z*.008-Y*t,.00024,0x986452,.00023,7);
  if(i==2){
   V d=(p-u).unit(),x=d.cross(X).unit();
   for(float j:{-.002f,0.f,.002f})ring(v+d*j,x,d.cross(x),.0116,.00126,gilt,44);
  }
 }
 V a=hub+V(.04,.028,-.027),b=hub+V(.004,.034,-.001),c=hub+V(-.029,.032,.023),d=hub+V(-.052,.019,.026);
 form({a,b,c,d,mix(c,d,1.27f)},{.021,.017,.013,.0105,.001},skin,Z,.96,28,28);
 Frame old=place(mix(c,d,.81f)+Z*.0098,(d-c).unit(),V(.51,-.86,0),Z);
 oval({},{.008,.0064,.0022},0xe1ae97,24);F=old;
}
void insertShot(){
 Frame save=place({-.06,0,.14});
 trousers();garment();groomHead(false);
 V origin(-.037,1.18,.144+radius-.00016);
 V axis=V(1,-.237,0).unit(),up=Z.cross(axis);
 V wrist=origin+axis*.275+up*.011+Z*.02;
 sleeve({.205,1.388,0},{.298,.972,.032},wrist);
 sleeve({-.205,1.393,0},{-.227,1.077,.027},{-.214,.824,.079});
 for(int i=0;i<102;i++){
  float x=R(-.136,.132),y=R(1.058,1.326);
  V p(x,y,0);
  if(abs((p-origin).dot(axis))<width*.51 && (p-origin).dot(up)<.002)continue;
  if(y>1.223-abs(x)*.06)continue;
  float a=R(-1,2.2),length=R(.011,.035),bend=R(-.005,.004);
  auto hair=[&](float k){
   float v=k/9;
   V q=p+V(sin(a),cos(a),0)*((v-.5)*length)+V(-cos(a),sin(a),0)*(4*v*(1-v)*bend);
   return facePoint(q.x,q.y,.00048+.00053*sin(v*PI));};
  for(int j=0;j<9;j++)pipe(hair(j),hair(j+1),.00034,pelt,6,.00029,false);
 }
 auto drum=place(origin,axis,up,Z);
 roller();
 for(int i=0;i<27;i++){
  float x=R(-.05,.05),a=R(-.92,1.39),v=R(-.035,.035),u=R(.22,.59);
  auto strand=[&](float s){
   float t=s/14.f-.5,ang=a+t*u;
   return X*(x+t*v+.0036*sin(5*t))+(Z*cosf(ang)+Y*sinf(ang))*(radius+.00045);};
  for(int j=0;j<14;j++)pipe(strand(j),strand(j+1),.00031,0xc7bca2,6,.00031,false);
 }
 gripHand();
 F=drum;F=save;
 eye={-.298,1.295,.852};target={-.037,1.204,.323};fov=53;
}

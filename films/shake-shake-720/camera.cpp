void actor(int id){
 bool dad=id==1, wife=id==2;
 float turnTo=wife?3.59:2.53;
 V center=wife?V(.46,0,-.94):dad?V(-.75,0,-.59):V(-.31,0,-.881);
 auto back=pose(center,turnTo,0);
 M cloth=wife?M(0xc05c3f,WOOL):dad?M(0x784233,WOOL):knit;
 player(id);
 pipe(Y*1.43,Y*1.62,.055,flesh,36);
 form({Y*.89,Y*1.19,Y*1.402,Y*1.46},{.182,.17,.225,.085},cloth,X,.7,48,60,.002);
 pipe(Y*1.431,Y*1.503,.083,wife?ivory:dad?ebony:band,44);
 for(int i:{-1,1}){
  V sh(i*.175,1.39,0);
  oval(sh,{.079,.078,.081},cloth,30);
  pipe(sh,sh+V(i*.084,-.48,.094),.074,cloth,30,.044);
 }
 F=back;
 target=center+Y*1.607+X*(wife?-.025:-.059);
 eye=center+Y*1.63+turn(turnTo)*(wife?.74:.858);
 fov=.805-.109*bump(83,8)-.08*S(220,238)-.033*bump(183,7);
 exposure=1.16;
}

void camera(){
 exposure=.798;shift=0;
 if(frame>=15&&frame<44){actor(frame<30?0:2);return;}
 if((frame>=80&&frame<91)||(frame>=176&&frame<190)){actor(0);return;}
 if(frame>=223){actor(2);return;}
 baseTable();
 V here=origin;
 if((frame>=44&&frame<80)||frame>=190)here=origin-X*.113;
 if(frame>=91&&frame<162)here=origin+X*.113;
 auto f=place(here);
 if(frame<15){
  demonstration();
  target=origin+V(-.001+.043*S(0,14),.059+.06*S(0,14),0);
  eye=target+V(.002,.105,.32);
  fov=1.13-.28*S(0,14);
 }else if(frame<80){
  firstTry();
  if(frame<56){
   target=origin+V(0,.177+.025*S(50,55),0);eye=target+V(.014,.073,.265);fov=.96;
  }else{
   target=origin+V(.016,.151-.059*S(65,76),.002);eye=target+V(-.060,.130+.103*S(65,74),.337);
   fov=1.022-.306*S(66,78);
  }
 }else if(frame<140){
  demonstration();
  float lid=S(123,130);
  target=origin+V(.003,.187+.052*lid+.008*shakeSignal(frame),.001);
  eye=target+V(-.052,.048+.064*lid,.255);
  fov=.917-.052*bump(99,7)-.046*S(107,116)+.064*lid;
 }else if(frame<162){
  sprinkle();
  target=origin+V(.011,.134-.038*S(153,162),0);
  eye=target+V(-.043,.114+.198*S(154,165),.303-.100*S(154,165));
  fov=1.064-.395*S(152,167);
 }else if(frame<176){
  auto g=place(-X*.113);
  noodles(false);frozen({-.005,.081,0},PI);
  F=g;g=place(X*.113);noodles(true);
  for(int i=0;i<28;i++){
   V v=disk(i*2.39)*(.006+.025*rng(i+302));
   v.y=height(v.x,v.z)+.004+.002*rng(i*3+143);
   onion(v,i,4.5,0);
  }
  F=g;
  target=origin+Y*.045+X*.009;
  eye=target+V(.094,.435,.009);
  fov=1.107-.056*S(162,175);
 }else{
  punchline();
  target=origin+Y*(.094+.053*S(203,216));
  eye=target+V(-.067,.168-.093*S(202,219),.29);
  fov=.854-.142*S(199,218);
 }
 eye=eye+(here-origin);target=target+(here-origin);
 F=f;
}

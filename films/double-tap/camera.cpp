void portrait(bool wife){
 bool gag=frame>=189;
 float turnTo=wife?3.59:2.53;
 V center=wife?V(.46,0,-.94):V(-.31,0,-.881);
 auto back=pose(center,turnTo,0);
 M cloth=wife?cinnamon:knit;
 player(wife?2:0);
 pipe(Y*1.43,Y*1.62,.055,flesh,36);
 form({Y*.89,Y*1.19,Y*1.402,Y*1.46},{.182,.17,.225,.085},cloth,X,.7,48,60,.002);
 pipe(Y*1.431,Y*1.503,.083,wife?ivory:band,44);
 for(int i:{-1,1}){
  V sh(i*.175,1.39,0);
  oval(sh,{.079,.078,.081},cloth,30);
  pipe(sh,sh+V(i*.084,-.48,.094),.074,cloth,30,.044);
 }
 if(gag){
  float away=1-S(190,197)+S(207,214);
  point({.175+.264*away,1.465+.05*(1-hits(200))+.062*away,.012});
 }
 target=F.pt(gag?V(.107,1.55,.034):V(wife?-.024:.024,1.604,.041));
 eye=F.pt(gag?V(.094,1.59,.741):V(.0,1.642,wife?.698:.799));
 fov=gag?1.178:(wife?.917:.856);
 exposure=1.16;
 F=back;
}
void camera(){
 exposure=.815;shift=0;
 if(frame>=216){washing();return;}
 if((frame>=31&&frame<50)||(frame>=78&&frame<116)||(frame>=142&&frame<156)){
  tabletop();
  if(frame<50){
   target=origin+V(-.338,.037,-.023);
   eye=target+V(-.012,.451,.212);fov=1.02;
  }else if(frame<95){
   target=origin+keyAt+V(-.018,.009,.001);
   eye=target+V(-.006,.17,.153);fov=.956;
  }else if(frame<116){
   target=origin+mobile+V(-.025,.011,0);
   eye=target+V(-.026,.354,.134);fov=.974;
  }else{
   target=origin+V(.135,.009,.013);
   eye=target+V(.032,.397,.118);fov=.97;
  }
  return;
 }
 portrait((frame>=16&&frame<50)||(frame>=132&&frame<142)||(frame>=178&&frame<189));
}

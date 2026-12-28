void actor(int id){
 bool dad=id==1, wife=id==2;
 float turnTo=wife?3.59:2.53;
 V center=wife?V(.46,0,-.94):dad?V(-.75,0,-.59):V(-.31,0,-.881);
 auto back=pose(center,turnTo,0);
 M cloth=wife?M(0xc05c3f,WOOL):dad?M(0x784233,WOOL):knit;
 player(id);
 pipe(Y*1.43,Y*1.64,.055,flesh,36);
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
 fov=.864-.095*beat(6.65,.62)-.08*ramp(17.5,19.96);
 exposure=1.16;
}
void camera(){
 exposure=.87;shift=0;
 if(frame<16||(frame>=86&&frame<114)){
  weigh();target=origin+V(0,.037,.023);
  eye=target+V(.012-.024*stepAt(86,114),.429,.213);
  fov=1.06-.091*stepAt(86,114);
 }else if(frame>=182&&frame<206){
  box(origin-Y*.034,{1.34,.068,.704},M(0xba8051,OAK));
  dish(origin+V(.022,0,-.122),false);
  dish(origin+V(-.022,0,.114),true);
  target=origin+V(0,.036,-.019+.042*stepAt(183,205));
  eye=target+V(.003,.55,.078);fov=1.062-.056*stepAt(185,205);
 }else actor(frame>=153&&frame<182?1:((frame<31)||(frame>=66&&frame<86))?2:0);
}

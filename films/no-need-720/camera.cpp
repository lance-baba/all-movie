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
 if(!wife&&(frame<26||frame>=141)){
  bool electric=!dad&&frame>=141;
  float lift=dad?stepAt(206,216):electric?stepAt(141,146):stepAt(14,18);
  auto tool=pose({.106,1.245+.187*lift+.012*sin(t*7),.17},-.12,0,-.055+.043*sin(6*t));
  driver(electric,0,0,true,true);
  F=tool;
 }
 F=back;
 target=center+Y*1.607+X*(wife?-.025:-.059);
 eye=center+Y*1.63+turn(turnTo)*(wife?.74:.858);
 fov=.855-.046*beat(11.95,.4)-.056*ramp(17.25,19.62);
 exposure=1.16;
}
void camera(){
 exposure=.86;shift=0;
 if(frame>=120|| (frame>=14&&frame<26)||(frame>=50&&frame<70)){
  actor(frame>=205?1:((frame>=120&&frame<141)||(frame>=155&&frame<169)||(frame>=187&&frame<205))?2:0);
  return;
 }
 bench();
 if(frame>=26&&frame<50){
  V c=basePlate+V(-.01-.107*stepAt(31,45)+.093*stepAt(45,50),-.03,.196);
  auto old=place(c);
  box(Y*.009,{.108,.018,.244},M(0xefddc0));
  for(int i:{-1,1}){
   box({.052*i,.021,0},{.004,.042,.244},mint);
   box({0,.021,.12*i},{.102,.042,.004},mint);
  }
  auto b=place({0,.038,.095},X,-Z,Y);
  driver(true,0,0,false);F=b;
  for(int k=0;k<3;k++)pipe({-.033,.022,.01+.031*k},{-.033,.022,.036+.031*k},.003,steel,6);
  F=old;
  for(int i:{-1,1}){
   float reach=i<0?0:.21*(1-stepAt(39,45));
   V edge=c+V(i*(.063+reach),.032,0);
   oval(edge,{.024,.02,.041},skin,22);
   pipe(edge+X*(i*.015),edge+X*(i*.26)+Y*.062,.031,i<0?ivory:knit,28,.055);
   form({edge+Z*.02,edge+V(-.01*i,.015,.01),edge+V(-.025*i,.017,-.012)},{.015,.011,.009},skin,Z,1,14,14);
  }
  target=basePlate+V(-.015,.015,.128);eye=target+V(.01,.51,.186);fov=1.03;
  return;
 }
 int k=job();
 float depth=drive(k);
 float lift=k==0?.042*stepAt(12,14):k==1?.042*(1-stepAt(70,74)+stepAt(82,87)):k==2?.041*(1-stepAt(88,91)+stepAt(99,103)):.041*(1-stepAt(103,106)+stepAt(114,119));
 V p=basePlate+X*workX(k);
 auto b=place(p+Y*(.0097+(k?.017:.001)*(1-depth)+lift));
 driver(k!=0,k?0:turnAngle(k,depth),k?turnAngle(k,depth):0,true);
 F=b;
 target=p+Y*(k==2?.048:.081)+X*.014;
 eye=target+V(k==3?.082:-.061,.116,k==2?.219:.349);
 fov=k==1?1.08:.97;
}

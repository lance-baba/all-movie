// Preflight only. Shift a fixed portrait set by a path in metres. No frame output.
// Seconds are local to each shot. Anchor 0 and 6 to the opening and closing forest.
struct Flight {Pose actor; V from, look; float angle;};
const int region[]={1,1,2,3,4,5,1};
const int startSec[]={0,3,6,11,16,21,26,29};
Flight flight(int shot,float second,Flight base){
 auto &p=base.actor;
 V H=p.hip,cam=base.from-H,aim=base.look-H;
 float span=startSec[shot+1]-startSec[shot], t=sat(second/span);
 if(region[shot]==1){
  float u=shot==0?.5f*t:shot==1?.5f+.5f*t:.5f+.5f*t;
  bool home=shot==6;
  float rise=smooth(sat((u-.035f)/.465f)),rush=smooth(sat((u-.612f)/.388f));
  float a=home?smooth(t):1-rise,b=home?0:rush;
  p.hip=H+V(.03f*sin(2*PI*u)+.062f*b,-.894f*a+1.52f*b,-.63f*b*b);
  p.pitch+=.493f*b+.046f*a;
  p.bank-=.06f*a+.25f*b;
  p.yaw+=.18f*a-.15f*b;
  p.spread+=-.226f*a+.48f*b;
  p.bend+=-.49f*a-.33f*b;
  p.time+=(u-.5f)*3.4f;
  cam=cam+V(-.5f*a+.17f*b,.81f*a-.4f*b,-1.82f*a+.48f*b);
  aim.y+=-.59f*a+.42f*b;
 }else{
  float u=2*t-1,lead=min(u,0.f),exit=max(0.f,u);
  p.time+=u*span*.5f;
  p.bend+=.21f*sinf(u*3.7f);
  switch(shot){
   case 2:
    p.hip=H+V(271*u-79*u*u,-132*u-70*u*u,-463*u-261*exit*exit);
    p.pitch+=.24f*u-.19f*u*u;p.bank+=.34f*u;
    p.yaw-=.38f*u;p.spread-=.18f*u*u;
    cam=cam+V(-2.28*u,.9*u,1.61*u);
    aim.x+=.52f*u;
    break;
   case 3:
    p.hip=H+V(-31*u-11*u*u,-28*u,-38*u-17*u*u);
    p.pitch-=.22f*u;p.bank-=.41f*exit*exit+.29f*lead*lead;
    p.yaw+=.19f*u;p.spread+=.2f*u;
    cam=cam+V(-1.51*u,-1.75*u,-1.29*u);
    aim.x+=.71f*u;
    break;
   case 4:
    p.hip=H+V(55*u-26*u*u,-68*u+67*u*u,-129*u-58*u*u);
    p.pitch-=.54f*exit*exit;p.bank+=.395f*u;
    p.yaw-=.48f*u;p.spread-=.14f*u*u;
    cam=cam+V(2.84*u,-3.96f*exit*exit+1.97f*lead,1.78*u);
    aim.x-=.79f*u;
    break;
   case 5:
    p.hip=H+V(15*u,194*u-78*u*u,-267*u+118*u*u);
    p.pitch-=.489f*u;p.bank-=.17f*u;
    p.spread-=.17f*u*u;
    cam=cam+V(.72*u,-1.31*u,3.04*u);
    aim.y+=.41f*u;
    break;
  }
 }
 base.from=p.hip+cam;base.look=p.hip+aim;
 return base;
}

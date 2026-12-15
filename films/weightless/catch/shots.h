float ease(float t,float a,float b){return smooth(sat((t-a)/(b-a)));}
float pulse(float t,float c,float w){float x=(t-c)/w;return expf(-x*x);}
struct Shot{
 Body dad,girl;
 V view,drift,grip,beam;
 float t,dep=5,roll=0,down=.05,mist=0,light=0,rain=0,tint=0,haze=0,water=0,waterY=0;
 int env=2,cut;
 bool single=false;
 void join(float angle,float gap,float offset,float effort,float slack){
  V u(cosf(angle),sinf(angle),.055*sin(3*t)),bend(-u.y,u.x,0);
  u=u.unit();
  V A=grip-u*(.586f+.079f*effort+.5f*gap)+bend*(.026f+slack*.5f);
  V B=grip+u*((.578f+.086f*effort)*girl.sc+.5f*gap)-bend*(.024f+slack*.5f);
  dad.orient();girl.orient();dad.anchor(1,A);girl.anchor(-1,B);
  V bias=V(0,0,.024f)*offset;
  dad.reach(1,grip-u*(.5f*gap)+bend*slack*.5-bias);
  girl.reach(-1,grip+u*(.5f*gap)-bend*slack*.5+bias);
  dad.grip=girl.grip=offset;
 }
 void block(float T){
  t=T;auto E=[&](float a,float b){return ease(t,a,b);};
  auto &r=dad,&g=girl;
  g.young=true;g.sc=.765;g.t=t+.61;r.t=t;
  float sw=sinf(5*t),j=sin(3*t);
  r.knee=.18+.06*j;r.split=.3+.16*sw;
  g.knee=.34+.17*sw;g.split=.47+.28*j;
  beam=V(-.68,.6,.21).unit();
  if(t<3.5){
   cut=t<1.5?0:1;
   float blow=E(2.4,2.68),drop=sat((t-2.53f)/1.32f),turn=E(2.49,3.88);
   float recoil=pulse(t,2.56,.13),tw=E(.22,1.47);
   down=.014+.08*drop;drift=V(-3*t,0,-25*t);
   r.bank=.16+.12*j+turn*2.47;r.pitch=.37+.23*j+.38*blow;r.twist=-.15+.06*sw;
   g.bank=-.21-.12*sw-.38*blow;g.pitch=.21+.14*sinf(t*4);g.look=-.045;
   r.arm[0]={-.58,.05+.24*j-.31*blow,.12};
   g.arm[1]={.52,-.3+.33*sw+.3*blow,.06};
   grip=V(.025*sw,-.06-.103*cosf(t*3),0);
   join(.09+.129*sw+.13*blow,2.79*drop*drop,1-E(2.39,2.59),.14+.48*tw+.2*recoil,-3.41*drop*drop);
   if(cut==0){dep=1.32+.27*tw;view=grip+V(-.063+.08*tw,.042*j,-.02);roll=.12-.15*tw;}
   else {dep=5.9+1.23*E(1.5,2.78)+5.1*drop*drop;view={0,-.24f-.27f*turn,0};roll=-.06+.14*turn+.097*recoil*sinf(68*t);}
   light=pulse(t,2.31,.036)+1.55*pulse(t,2.47,.071)+.56*pulse(t,2.65,.032);
   tint=.3+.63*E(.5,2.39);rain=E(1,3.1)*.83;mist=.12+.25*blow;
  }else if(t<5.25){
   cut=2;float u=(t-3.5)/1.75;
   down=.36+.61*u;roll=.26-.65*u;
   r.p={-1.24+.76*u,-1.04-2.74*u,-.7-6*u};r.pitch=.84-.59*u;r.bank=1.76+4.4*u;r.twist=.33*sw;
   r.arm[0]={-.54,.26*sw,.12};r.arm[1]={.54,-.17*j,.12};r.knee=.77;r.split=.93;
   g.p={.79,.42-.42*u,.72};g.bank=.46+.61*u;g.look=-.092;g.pitch=.29+.66*u;
   g.arm[0]={-.61,-.09,.067};g.arm[1]={.41,-.36,.12};
   view={-.04,-.32-.48*u,0};dep=5.9-.44*u;drift=V(-12*t,-t*9,-138);
   mist=.26+.29*u;tint=.89;rain=.9;
  }else if(t<7){
   cut=3;single=true;
   float u=(t-5.25)/1.75,turn=E(5.68,6.86),lunge=E(6.4,7.14);
   down=.49+.66*turn;roll=-.18+.39*u;
   g.bank=.41+.19*sinf(u*7)+2.13*turn;g.pitch=.45+.36*sin(PI*turn)-.19*turn;g.look=-.073;
   g.p=V(.04-.49*lunge,.05+.21*turn-1.08*lunge,0);
   g.arm[0]=mix(V(-.54,-.2,-.18),V(-.21,-.56,-.19),turn);
   g.arm[1]=mix(V(.55,.26*sw,.04),V(.22,-.59,.01),turn);
   g.knee=.55+.76*pulse(t,6.04,.3)-.48*turn;g.split=.6-.52*turn;
   view={-.046,-.13,0};dep=2.82-.25*E(5.25,5.87)+2.03*turn;
   mist=.28+.72*E(6.37,7.08);haze=.42*E(6.71,7);rain=.6+turn;tint=.91;
   drift=V(0,-55*u,-188);
  }else if(t<10){
   cut=4;single=true;
   float u=(t-7)/3,drive=E(7.18,8.13);
   g.bank=2.37+.27*u+.07*sw;g.pitch=.13+.49*u;g.twist=.52*cos(t*3);
   g.p={.37-.76*u,.65-1.37*u,.46f*j};g.look=.044;g.split=.32-.23*drive;g.knee=.29-.24*drive;
   g.arm[0]=mix(V(-.45,-.22,-.16),V(-.205,-.608,.023),drive);
   g.arm[1]=mix(V(.52,-.23,.06),V(.196,-.616,.03),drive);
   view={-.06,0,0};dep=3.58-1.37*pulse(t,8.39,.67)+1.32*u;roll=.31*(u-.5);
   down=1.02;mist=.986;rain=1.4+.41*drive;tint=1;haze=.44*pulse(t,7.05,.14)+.42*E(9.51,10);
   light=.6*pulse(t,7.61,.08)+.35*pulse(t,7.81,.039);
  }else if(t<12.5){
   cut=5;env=4;float u=(t-10)/2.5,v=E(10.2,12.66);
   r.p={-.69+.28*u,-1.99+1.24*u,-4.25+3.84*u};r.bank=6.4+5.48*u;r.pitch=.6+.33*j;r.split=.83;r.knee=.66;
   r.arm[0]={-.48,-.16+sw*.29,0};r.arm[1]={.52,.26*cosf(t*6),.15};
   g.p={.99-.58*u,1.64-.83*u,1.79-1.42*u};g.bank=2.72-2.3*E(11.38,12.75);g.pitch=.36+.8*v;g.split=.16+.28*v;g.knee=.09+.47*v;
   g.arm[0]=mix(V(-.23,-.56,.03),V(-.54,-.29,-.1),v);g.arm[1]=mix(V(.21,-.62,.03),V(.59,-.13,.12),v);
   down=.934+.37*u;roll=-.15+.24*v;dep=10.8-5.98*u;view={.13,.12,0};
   mist=.91*(1-E(10,10.97));haze=.42*(1-E(10,10.47));rain=.97-.82*u;tint=.72-.46*u;
   drift={13*u,-87*u,-48*u};beam=V(-.53,.75,.3).unit();
  }else if(t<14.25){
   cut=6;env=4;float u=(t-12.5)/1.75,p=E(12.51,13.41),q=E(13.4,14.35);
   r.bank=-.54-.34*u;r.pitch=.55+.3*u;r.twist=.3;
   g.bank=.51-.29*p-.88*q;g.pitch=.49+.18*u;g.twist=-.1;
   r.arm[0]={-.44,.3,.17};g.arm[1]={.44,-.33,.19};
   join(.72+.28*q,.085+.53*(1-p)+.74*q,0,.94,.088-.58*q);
   down=1.12+.21*u;roll=-.26+.43*u;dep=2.89-1.27*p+.55*q;
   view={.012,.04*j,0};drift={14,-85-u*40,-48};
   rain=.41;tint=.26;
  }else if(t<18){
   cut=t<16.5?7:8;env=4;
   float u=(t-14.25)/3.75,drive=E(14.25,15.7),near=E(15.18,16.79),pull=E(17.39,18.35);
   r.bank=-1.1-5.29*drive+.3*pull;r.pitch=.53+.12*j;r.knee=.6;r.split=.96-.66*near;
   g.bank=-.66+3.03*drive-2.01*E(15.34,16.55);g.pitch=.39+.51*pulse(t,15.6,.51);g.twist=.18;
   r.arm[0]={-.57,.25*sw,.08};g.arm[1]={.31+.24*near,-.48+.42*near,.11};
   g.knee=.42-.32*drive+.35*near;g.split=.55-.29*drive;
   float meet=E(16.52,17.36);
   join(.43+.44*near-.12*pull,.315f*(1-meet)+.72*(1-near),meet,.6+.37*pull,-1.49*(1-near));
   if(cut==7){dep=6.38-2.06*near+.37*j;view=V(-.15,-.08,0);roll=.26-.41*drive;}
   else {dep=1.82-.46*meet+.29*pull;view=V(.02,.015,0);roll=-.12+.28*meet;}
   down=1.37-.61*u;drift={9,-130-105*u,-61};tint=.26;rain=.37+.18*u;
  }else if(t<22.5){
   cut=t<20.25?9:10;env=4;
   float a=E(18,19.98),lift=E(21.19,22.66),u=(t-18)/4.5;
   g.pitch=.31+.87*a-.73*lift;g.bank=.44-.7*a+.25*lift;
   r.pitch=.47+.78*E(18.27,20.33)-.68*lift;r.bank=.19-.46*pulse(t,18.9,.36)+.31*a;
   g.knee=.26+.32*pulse(t,18.77,.48);r.knee=.38+.2*sw;
   r.arm[0]={-.48-.14*a,-.27+.33*a,.07};g.arm[1]={.46+.17*a,-.31+.52*a,.09};
   join(.76-.62*a+.12*lift,0,1,1-.46*a+.17*lift,0);
   down=.72*(1-a)+.094-.24*lift;roll=.16-.41*pulse(t,19.2,.58)-.17*lift;
   if(cut==9){dep=5.85+1.08*a;view=V(-.12,-.18,0);}
   else{dep=5.83+1.49*lift;view=V(0,.04+.19*lift,0);}
   drift={0,-206-132*a,-31-46*u};
   water=E(18.21,19.57);waterY=2.36f+22*(1-a)+7*lift*lift;
   tint=.26*(1-a);rain=.41+.5*a;mist=.64*E(22,22.51);haze=.85*E(22.01,22.5);
   beam=V(-.59,.58,-.45).unit();
  }else{
   cut=t<24.25?11:12;env=5;
   float u=(t-22.5)/4.5,p=E(22.5,24.38),lead=E(24.28,26.69);
   r.bank=.09+.092*j;r.pitch=.34+.35*lead;r.look=-.029;
   g.pitch=.28+.77*lead;g.bank=-.18-.15*lead;g.knee=.43+.17*sw;
   g.arm[1]={.39+.21*lead,-.43+.68*E(23,24.57),.01};r.arm[0]={-.37-.21*lead,-.46+.52*lead,.19};
   join(.16+.051*j+.15*lead,0,1,.21+.54*lead,0);
   mist=.47*(1-E(22.5,23.3));haze=.89*(1-E(22.5,22.98));beam=V(.14,.21,-1).unit();
   down=.057-.089*u;roll=.04*j;
   if(cut==11){dep=4.65+1.05*p;view={-.01,.069,0};}
   else {dep=6.52+6.49*lead;view=V(.46,.77+.65*lead,0);}
   drift=V(0,2,0);
  }
  r.orient();g.orient();
 }
};

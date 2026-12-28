#include "arms.h"
V grip,red,teal,boyPalm,wifePalm;
void action(){
 outfit(false);outfit(true);
 const V pouch=body(true)+V(.071,1.167,.178);
 purse(pouch);
 float pull=go(70,83),lift=go(122,132);
 V start=pouch+V(-.048,.018,.095);
 grip=mix(start,V(-.17,1.133,1.191),pull)
   +V(.010*bump(76,4),.105*bump(76,4)-.008*bump(97,1.8)-.009*bump(111,1.8),.028*bump(76,4));
 grip=grip+V(-.347*lift,-.128*lift+.042*bump(128,4)+.034*bump(166,6),-.224*lift);
 grip=grip+V(.009*sin(t*4),.006*cos(t*4),0)*lift;
 carryBar(grip);
 float pause=go(130,131)-go(144,154);
 float offer=go(33,46)-go(56,71);
 for(int s:{-1,1}){
  bool first=s<0;
  float a=first?84:98,h=go(a-4,a+6),seat=go(a+6,a+12);
  V home=first?V(-.537,.846+.048*bump(7,2.7)-.017*bump(12,3),.981):
      V(-.054+.060*offer,.858+.136*offer,1.015+.146*offer);
  V to=grip+V(.023*s,-.099,.0);
  V q=mix(home,to+V(.072*s,.032,.0),h);
  q=mix(q,to,seat)+Y*(.022*bump(a+8,2.1)*(1-seat));
  if(first)red=q;else teal=q;
  float slide=go(a+12,a+16);
  float swing=.012*sin(t*7+s)+.031*bump(a+4,3);
  shopping(q,s,s*(.091*seat+.027*bump(a+7,3)),swing,h*(1-slide));
  V fistPos=q+V(s*(.009+.040*h),.006-.017*h,.0);
  if(shot<a+17){
   fistPos=fistPos+V(.081*s,.032,-.076)*slide;
   arm(false,s,fist(fistPos,false,s,slide,1));
  }else if(first){
   float get=go(106,122),center=go(124,130);
   V hand=mix(V(-.431,1.106,1.121),grip+X*(-.027+.027*center),get)+Y*(.073*bump(115,3.5));
   arm(false,-1,fist(hand,false,-1,1-get));
  }else{
   float reach=go(175,186),wave=(go(189,199)*.5+.5*go(250,255))*sin((fc-191)*.281);
   boyPalm=mix(V(-.023-.039*pause,.791-.021*pause,.987-.017*pause),V(-.025,1.074,1.169),reach)+V(.013*wave,.022*wave,.065*wave)-Y*(.107*go(248,253));
   arm(false,1,palm(boyPalm,false,go(189,196),-.96+1.0*reach-.33*pause));
  }
 }
 float come=go(12,30)-go(51,64),take=go(60,70),detach=go(122,128);
 if(shot>=61&&shot<130){
  V q=grip+X*.04+V(.017,.036,.104)*(1-take)+V(.121,.04,.01)*detach;
  arm(true,-1,fist(q,true,1,1-take+detach));
 }else{
  float again=go(144,155),land=go(178,189);
  wifePalm=mix(V(.148+.048*pause,.811+.045*pause,1.013),V(.154,.909,1.198),come);
  wifePalm=mix(wifePalm,V(.129,1.013,1.149),again);
  wifePalm=mix(wifePalm,boyPalm+V(.047,.034,-.004),land)+Y*(.074*bump(183,3)*(1-land*.4));
  float flip=go(173,179);
  V w=palm(wifePalm,true,.066+.92*go(188,194),-.95+1.07*come+.96*again-.22*pause,shot>=176?-1:1);
  arm(true,-1,w);
 }
 V w=palm(body(true)+V(.262,.954,.026),true,.28,-1.16);
 arm(true,1,w);
}

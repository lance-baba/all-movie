#include "../../lab/garnish-kit/meal.h"
#include "../../lab/garnish-kit/pots.h"
using namespace garnish;
const M knit(0x264755,WOOL),band(0x162a38,WOOL), cinnamon(0xc05c3f,WOOL);
const V origin(-.15,.934,-.81);
float S(float a,float b){return smooth(sat((frame-a)/(b-a)));}
float bump(float a,float w){return gauss((frame-a)/w);}
void baseTable(){
 box(origin-Y*.034,{1.34,.068,.704},M(0xbb8455,OAK));
 seed=7812;
 auto f=place(origin);
 home::mug({-.284,0,-.135},.3,.056,0x326870);
 auto tray=pose({-.037,0,-.155},.2,0);
 home::lathe({{.00,.001},{.031,.001},{.042,.018},{.044,.019},{.043,.021},{.040,.021},{.025,.006},{0,.006}},rice,62);
 pipe(Y*.007,Y*.014,.034,0x95290f,50);
 for(int i=0;i<40;i++)oval(disk(i*2.4)*R(.01,.032)+Y*.014,{.0019,.0009,.001},i%3?0xa63b09:0xffcf70,8);
 F=tray;
 for(int i=0;i<2;i++){
  auto nap=pose({.303,.003+i*.0015,-.104},.25,0);
  box({},{.152,.002,.196},M(0xe0d2ad,LINEN));
  for(int k=0;k<3;k++)box({-.069f+.004*k,.0014,0},{.0015,.0002,.195},teal);
  F=nap;
 }
 F=f;
}
void grip(bool special){
 // Right hand wrapping the heel, far knuckles behind the pot, thumb across near wall.
 auto f=place({special?.049f:.036f,special?.046f:.030f,0});
 M sleeve=special?cinnamon:knit;
 if(!special && frame>=56){
   V w(.023,-.053,-.016);
   form({w,{.039,-.077,-.026},{.067,-.141,-.045},{.13,-.24,-.072}},
   {.026,.035,.046,.057},sleeve,Z,.93,25,22);
   pipe(w,w+V(.012,-.018,-.008),.029,band,32,.031);
   form({w,{.016,-.028,-.012},{.014,-.007,-.025},{.003,.003,-.028}},
    {.023,.03,.022,.015},flesh,X,.87,24,23);
   for(int j=0;j<4;j++){
    float y=-.021+.015*j;
    form({{.009,y-.006,-.017},{-.01,y,-.033},{-.036,y,-.040},{-.056,y,-.034},{-.064,y,-.026}},{.010,.009,.0085,.007,.0059},flesh,Y,.98,18,22);
    oval({-.064,y,-.026},.0059,flesh,14);
   }
   form({{.017,-.029,-.007},{.012,-.019,.018},{.002,-.011,.032},{-.009,.001,.036},{-.016,.011,.036}},
    {.018,.015,.012,.011,.0088},flesh,X,1,20,22);
   oval({-.016,.011,.036},.0088,flesh,18);
   oval({-.015,.011,.044},{.005,.006,.001},0xf2bd9c,16);
   F=f;return;
 }
 V wrist(.073,-.008,-.026);
 form({wrist,{.091,-.013,-.034},{.153,-.02,-.068},{.245,-.051,-.13}},
 {.027,.034,.041,.055},sleeve,Y,.88,22,24,.001);
 pipe({.066,-.008,-.023},{.083,-.012,-.03},.030,special?ivory:band,32,.031);
 form({wrist,{.049,-.005,-.015},{.023,0,-.006},{.015,.004,-.018}},
 {.024,.030,.034,.022},flesh,Y,.79,26,24);
 for(int i=0;i<4;i++){
  float y=.025-i*.016,x=.049-i*.003;
  form({{.025,y*.8,-.011},{.009,y,-.028},{-.009,y,-.039},{-x*.71,y+.003,-.044},{-x,y+.007,-.041}},
    {.011,.009,.0084,.0076,.0054},flesh,Y,1,18,20);
  oval({-x,y+.007,-.041},.0055,flesh,14);
 }
 float z=special?.040:.043;
 form({{.042,.003,.003},{.025,.01,.02},{.005,.01,.035},{-.016,.015,z},{-.032,.017,z}},
   {.021,.018,.013,.0108,.0084},flesh,Y,.86,24,22);
 oval({-.032,.017,z},{.0097,.009,.0074},flesh,18);
 auto nail=pose({-.031,.017,z+.007},0,0,-.07);
 oval({},{.007,.0058,.0012},M(0xffc4af,SKIN),18);F=nail;
 F=f;
}
void capFinger(V tip,float swing,bool female){
 M sleeve=female?cinnamon:knit;
 V p=tip+V(-.055,.039,.006);
 form({p+V(-.125,.073,.02),p+V(-.054,.021,.02),p+V(-.028,.013,.006)},{.041,.029,.025},sleeve,Y,.9,20,24);
 oval(p,{.04,.024,.032},flesh,24);
 for(int j=0;j<3;j++){
  V a=p+V(-.012*j,.011,-.007-.01*j);
  form({a,a+V(.021,.015,-.005),a+V(.030,.009,-.014),a+V(.024,-.003,-.015)},{.012,.009,.008,.006},flesh,Y,1,12,20);
 }
 form({p,p+V(.026,-.01,.001),tip+V(-.014,.005,0),tip},{.016,.011,.008,.0076},flesh,Z,.96,16,23);
 oval(tip,.0077,flesh,16);
 oval(tip+V(-.003,.0065,.003),{.006,.001,.0048},0xffc6aa,16);
 if(!female)form({p,p+V(.018,-.017,.022),tip+V(.009,-.009,.035),tip+V(.020,-.010,.036)},{.015,.013,.009,.007},flesh,Y,.96,18,22);
}
void firstTry(){
 bool opened=frame>=56;
 float rise=S(51,55),shake=(1-S(48,51))*sin((frame-44)*1.12f);
 float a=opened?.40+1.91*S(56,64)+.22*bump(65,1.1)-.58*S(70,77):.078*shake;
 float retract=S(70,78);
 V c=opened?V(.078-.043*S(56,63)+.124*retract,.218+.014*cos(a)+.070*retract,.0):
 V(0,.173+.026*shake,0);
 V foot=c-V(-sin(a),cos(a),0)*.036;
 auto f=pose(foot,0,0,a);
 ordinary(opened?.5f:rise*.094f);
 grip(false);
 if(frame>=49&&frame<56)capFinger({-.029-.065*(1-S(48,51)),.085+rise*.094,0},0,false);
 // The whole cluster slides to the mouth before dropping as one mass.
 V held=F.pt({-.007*S(58,63),.015+.067*S(62,65)+.003*abs(shake),0})-f.o;
 F=f;
 float k=sat((frame-65)/4.f);
 // Release from the exact lip pose and preserve the clump orientation at contact.
 const float a0=2.53f;
 if(frame>=65)held=V(.035-.007*cosf(a0)-.046*sinf(a0),.218+.060*cosf(a0)-.007*sinf(a0),0);
 V p=mix(held,V(-.005,.081,0),k);
 p.y=mix(held.y,.081f,k*(.14f+.86f*k));
 float hop=sat((frame-69)/1.8f);
 p.y+=.0045f*4*hop*(1-hop);
 frozen(p,(frame<65?a:a0+(PI-a0)*k+.035f*sinf(2*PI*hop)));
 if(opened)noodles(false);
}
float shakeSignal(float j){
 float amp=sat((j-101)/3)*sat((124-j)/4);
 return sin((j-101)*1.13)*amp;
}
// Keep both sides of the cut on the same bed of loose rings.
V rested(float u,float v,float w){
 V p={-.033f+.066f*u,.014f+.014f*v,(w-.5f)*.041f};
 if(abs(p.x-.005)<.0085&&abs(p.z)<.0085)p.z=copysignf(.0095,p.z);
 return p;
}
void sprinkle(){
 // release, decelerate and return upright
 float turn=S(140,148),homeward=S(155,163);
 float angle=turn*(2.05+.115*bump(151,1.8)+.081*bump(155,1.2))-.99*homeward;
 V c=V(.071-.008*turn+.116*homeward,.201+.005*turn+.060*homeward,0);
 V foot=c-V(-sin(angle),cos(angle),0)*.05;
 auto f=pose(foot,0,0,angle);
 shaker(.005*turn,2.97);
 grip(true);
 Frame pot=F;pot.o=pot.o-f.o;
 F=f;
 noodles(true);
 // Distribute through the opening in a loose stream; remainder slides back.
 for(int i=0;i<156;i++){
  float u=rng(i+302),v=rng(i*3+143),w=rng(i*17+32);
  V q=rested(u,v,w)+Y*(.005*turn);
  float slide=S(141+v*2+.8*w,146+v*2+.8*w);
  V bank=V(-.039+.014*v,.021+.067*u,(w-.5)*.033);
  V p=mix(q,bank,slide-.74*homeward);
  float spin=angle;
  if(i<28){
   float start=148+i*.316;
   V spout(-.039+.007*v,.099,(w-.5)*.028);
   p=mix(p,spout,smooth(sat((frame-start+3.7)/3.7)));
   if(frame>=start){
    float a0=2.05+.115*gauss((start-151)/1.8)+.081*gauss((start-155)/1.2)-.99*smooth(sat((start-155)/8.f));
    V exitPt=V(.063+.116*smooth(sat((start-155)/8.f)),.206+.060*smooth(sat((start-155)/8.f)),0)
      +V(cos(a0),sin(a0),0)*spout.x+V(-sin(a0),cos(a0),0)*(spout.y-.05)+Z*spout.z;
    float flight=3.32+.46*v,k=sat((frame-start)/flight);
    V to=disk(i*2.39)*(.006+.025*u);
    to.y=height(to.x,to.z)+.004+.002*v;
    float hop=sat((frame-start-flight)/1.18f);
    V pt=mix(exitPt,to,k);pt.y=mix(exitPt.y,to.y,k*(.18+.82*k))+.012*hop*(1-hop);
    onion(pt,i,mix(a0,4.5f,k),0);continue;
   }
  }
  onion(pot.pt(p),i,spin);
 }
}
void demonstration(){
 bool start=frame<15;
 float wave=shakeSignal(frame),pull=start?S(0,14):1;
 float tilt=(start?-.14f:.018f)*pull+.057*wave;
 float y=start?.000+.072*pull:.144+.023*wave;
 V base=V(start?.045:0,y,0);
 if(start){
  auto g=place(V(-.064,0,-.002));
  ordinary(0);frozen({0,.015,0},0);F=g;
 }
 auto f=pose(base,start?-.12:.06,0,tilt);
 float lid=2.97*S(130,137),move=.005-.0048*cos((frame-101)*1.13-.6);
 move*=S(101,103)*(1-S(121,125));
 shaker(move,lid);grip(true);
 if(frame>=126){
  float k=1-S(126,130),release=S(137,139);
  // Pad rides the underside of the tab, then peels away above the hinge.
  float along=.054-.007*S(133,137),under=.007+.004*S(131,136);
  V finger=V(-.009,.105,0)+V(-along*cos(lid)-under*sin(lid),along*sin(lid)-under*cos(lid),0)+V(-.126*k-.085*release,.046*k+.073*release,.002);
  if(frame<=138)capFinger(finger,lid,true);
 }
 for(int i=0;i<156;i++){
  float u=rng(i+302),v=rng(i*3+143),w=rng(i*17+32);
  float onset=102.3f+5.48f*(i/39)/3+.96f*v;
  float loosen=S(onset,onset+6.4f+1.7f*w);
  V packed=bunch(i)+Y*.020+X*(-.015);
  V p=mix(packed,rested(u,v,w),loosen);
  // The outer layers release on different strokes, then settle under gravity.
  float phase=(frame-102.85f-.74f*v-.63f*w)*1.13f/TAU;
  float flight=sat((phase-floorf(phase))/(.63f+.27f*u));
  float bounce=4*flight*(1-flight)*S(102,105)*(1-S(120,125));
  float lump=max(0.f,-shakeSignal(frame-.88f))*.009f;
  p.y+=move+mix(lump,(.018f+.034f*w)*bounce,loosen);
  p.x+=.004f*sin(6*u+frame)*bounce*loosen;
  if(abs(p.x-.005)<.008&&abs(p.z)<.008)p.z=copysignf(.008,p.z);
  p.y=clamp(p.y,.0095f+move,.088f);
  onion(p,i,loosen*bounce*(2.45f+3.65f*v));
 }
 F=f;
}
void punchline(){
 noodles(false);
 float down=1-S(190,198),pinch=S(198,203),up=S(204,217);
 float settle=up*sinf((frame-216)*1.19f)*expf(-.35f*max(0.f,frame-216));
 V center={-.005+.012*up+.001*settle,.081-.0011f*pinch+.082*up+.0022*settle,0};
 frozen(center,PI+.164*up+.025*settle);
 sticks(center+V(.001+.05*down,-.002+.089*down,0),.035-.015*pinch+.0003*up,up);
}

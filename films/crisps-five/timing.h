#include <cstring>
struct Shot{int start,end;char loc;const char* name;};
#include "board.h"
Shot shot;
bool cue(const char* name){return strcmp(shot.name,name)==0;}
float u;
void mark(int i){
 frame=i;t=i/15.f;
 for(auto a:shots)if(i>=a.start&&i<=a.end){shot=a;break;}
 u=smooth(float(i-shot.start)/(shot.end-shot.start));
 night=shot.loc=='N';lounge=shot.loc!='K';tv=1+.065*sin(10.4*t)+.08*sin(4.9*t+.4)+.04*sin(1.5*t);
}
float hold(float a,float b,float c,float d){return S(a,b)-S(c,d);}
float segment(){
 return sat((t-264.55)/.723f);
}
float peelIndex(){return clamp((t-264.55f)/.723f,0.f,6.f);}
int taken(){return int(peelIndex());}
V nightSlice(){
 float d=peelIndex()-taken();
 V p(-.10,.427+.012+.00785*(11-taken()),-.11);
 return p+V(-.165,.245,-.074)*smooth(sat((d-.26)/.68));
}
float reaction(){
 float q=0;for(float x:{4.2f,6.1f,13.7f,35.6f,41.3f,46.2f,58.6f,72.1f,84.4f,98.8f,102.6f,124.6f,135.1f,145.2f,153.7f,181.1f,190.8f,196.7f,216.7f,228.65f,238.4f,252.9f,255.4f,276.8f,283.4f,291.8f})if(abs(x-t)<1.6)q+=beat(x,.38);
 return q;
}
V jar(int j){
 V a=origin+V(j==0?-.119:j==1?.036:.183,.002,j==1?.105:.066);
 if(j==1)a=a+V(-.007,.122,-.06)*hold(35.8,37.1,40.6,41.45)+V(-.036,.215,-.096)*hold(241.3,242.6,255.2,256.3);
 if(night){
    a=V(-.232+.12*j,.427,-.044);
    if(j==1)a=a+V(.012,0,-.066);
    if(j==2)a=a+V(-.011,0,-.012);
 }
 return a;
}
V cover(int j){
 V p=jar(j)+Y*.129;
 if(j==0){
    float h=S(161.6,163.2),m=S(163.1,165.85);
    p=mix(origin+V(-.306,.021,.063),p,m)+Y*(.128*(h-S(165.45,166.38)));
 }else if(night){
    p=p+V(-.026,-.108,.086);
 }
 return p;
}
V startPump(){return V(-.947,.539,-1.014);}
V highPump(){return V(-.509,.972,-.663);}
V actorsHandCarry(){float x=S(154.98,157.9);return V(-.525, .966+.233*S(153.54,154.86),-.662)+V(1.225*x,0,-.029*x);}
V pump(){
 if(lounge){
    float lift=night?1-ease(146.5,148.7):ease(124.4,127.2);
    if(!night&&t>153.5)return actorsHandCarry();
    return mix(startPump(),highPump(),lift)+Y*(.11*sin(PI*lift))+V(.01*sin(t*3),.009*sin(t*4),0)*lift;
 }
 V a=origin+V(-.429,.048,.066);
 V q=cover(0)+Y*.062;
 a=a+Y*(.21*(1-S(157.1,158.44)));
 a=mix(a,q,hold(169.17,171.45,217.47,218.85));
 a=a+Y*(.146*(hold(168.38,169.26,171.05,172)+hold(216.74,217.5,218.58,219.4)));
 a=a+V(-.018,.137,-.029)*hold(193.45,194.98,204.04,205.26);
 return a;
}
float flipPump(){return -1.12*hold(193.92,195.63,203.55,204.71);}
float run(){return hold(140.14,140.28,144.63,144.81)+hold(175.34,175.53,192.2,192.4)+hold(206.5,206.63,215.84,216.1);}
float sit(){return night?1:hold(104.9,106.35,153.56,154.66);}
float walkAmount(){
 if(shot.loc=='D')return t<24?span(18.7,21.13,.5):span(283.36,288.38,.46);
 if(shot.loc=='L')return span(92.2,99.5,.77)+span(155,157,.42);
 if(!lounge)return span(24,27.13,.42)+span(28,31.5,.44)+span(65.2,68,.51)+span(75.1,78.9,.5)+span(88,92.5,.69);
 return 0;
}
struct Actor{
 V p;
 float turn,lean,roll,seated,gait,phase,look,down,smirk;
 bool here;
};
Actor actors[2];
void block(int id){
 Actor &a=actors[id];float s=id?1:-1;
 float move=walkAmount(),step=t*10.75+id*2.83;
 a={V(.317*s,0,-.363),-s*.241,.091,.018*pulse(4.4,id),0,0,step,-s*.28,.32,.22,true};
 if(!lounge){
    a.here=id?(t<67||t>=84.5):(t>=28&&t<60||t>=63.5);
    float partner=span(41.5,48.43)+span(53.6,63.4)+span(84,93)+span(178,186)+span(225.7,245)+span(254.2,286);
    float work=span(34,40.95)+span(48,52.9)+span(160,176.5)+span(186.4,225)+span(244,253.9);
    a.lean+=work*.083+.125*span(188.4,193.4);
    a.look=-s*(.156+.417*partner);a.down=.345*work+.11-.208*partner;
    a.smirk=id?.12+.55*span(57,62)+.56*span(82,89)+.48*span(178,182)+.64*span(232,240)-.28*span(267,280):
      .1+.54*span(40,44)+.48*span(49,54)+.6*span(182,187)-.48*span(228,242)-.37*span(250,269)+.58*span(280,283.5);
    float crowd=work*.046+span(165,219)*.056;
    a.p.x-=s*crowd;
    if(t<34){
       float come=id?1-S(23.9,27.75):1-S(27.86,32.3);
       a.p.x+=s*come*1.075;a.turn-=s*come*.83;a.gait=come>.003?move:0;
    }
    if(!id&&t>63&&t<93){
       float left=hold(65,68.7,74.9,79.5);
       float right=hold(75.65,79.4,86.83,90.31);
       a.p.x-=left*1.042-right*1.742;
       a.p.z-=.516*hold(66,68.7,86,91);
       a.turn-=1.69*hold(64.7,66.67,74.62,76.4);
       a.turn+=1.19*hold(75.64,77.19,83,85.41);
       a.turn-=1.72*hold(84.1,86.53,88.26,90.98);
       a.look=.29*pulse(3.1,0);a.down=.23+.2*pulse(3.8,1);a.gait=move;
       a.lean+=.16*span(70,73)+.178*span(80.46,83);
       if(t>88){a.p.x-=1.17*S(89.2,92.9);a.turn-=1.31*S(88.3,90.3);}
    }
    if(id&&t>84&&t<92.6){a.look=.47-1.12*S(87.4,90);a.turn=.16-.43*S(88,90);}
    if(!id&&t>157&&t<160)a.p.x-=.28*(1-S(157,159.8));
 }else if(shot.loc=='D'){
    a.here=(id?t>282:true)&&!cue("Reveal")&&!cue("Bag");
    float m=t<24?S(18,21.8):S(282.36+id,288.34+id);
    a.p=V((id?1.49:1.86)+m*(id?.94:1.048),0,(id?.768:.33)-(t<24?.922:1.05)*m);
    a.turn=1.67+1.02*m-2.88*S(289.1,290.27)*(1-id);
    a.down=t<24?.23:.02;a.look=.34*pulse(4,id);a.gait=move;a.smirk=.37;
    if(id&&t>=290)a.here=false;
 }else if(id){
    a.here=!night&&t>=110;
    a.p=V(.933-.079*span(126,135),0,-.519);
    a.turn=-1.13;a.look=-.43;a.down=.23;a.smirk=.25+.39*span(130,136)+.22*span(150,157);
    a.lean+=.133*span(124,135);
 }else{
    float seat=sit(),walk=night?1:S(92.5,99.54);
    float out=night?0:S(154.98,157.9);
    a.p=V(1.755-2.221*walk+out*1.24,-.402*seat,-.564-.57*seat+.217*(1-walk));
    a.seated=seat;a.turn=-1.39*(1-walk)+out*1.2+.38*span(100,104);
    a.gait=move;
    float search=night?0:span(107,111,.91)+span(116,124,.62);
    a.lean=.046+.49*beat(105.66,.67)+.35*beat(154.4,.59)+.26*search;
    a.roll-=.134*search+.22*beat(124.58,.68)+.153*beat(147.94,.65);
    a.look=night?.07+.62*span(5.6,14,.42)-.66*span(145,150,.5):.76*span(99,104)+.77*span(112,116)+.69*span(129,136)+.732*span(149,157)-.52*search;
    a.down=night?.209-.345*span(3.7,13.9)-.37*span(140,144):.48*search-.27*span(128,135)-.185*span(149,157)+.1;
    a.smirk=.19+.41*span(1,3)-.47*span(124,129)-.41*span(140,148)+.35*span(150,154);
 }
 a.p.y+=.004*pulse(3.35,id)+.006*syllable[id]+.021*a.gait*abs(sin(step));
 a.p.x+=.013*pulse(4.84,id);a.p.z-=.039*reaction();
 a.lean-=.071*reaction();
}
V chipPoint(){
 V a=actors[0].p;
 float q=t<18?S(1.3,2.76):S(271.86,274.31);
 return a+mix(V(.157,1.343,.371),V(.028,1.586,.212),q);
}

#include <cstring>
struct Shot{int start,end;char loc;const char* name;float take,endTake;};
#include "board.h"
Shot shot;
bool cue(const char* name){return strcmp(shot.name,name)==0;}
float u;
void mark(int i){
 frame=i;now=i/15.f;
 for(auto a:shots)if(i>=a.start&&i<=a.end){shot=a;break;}
 u=smooth(float(i-shot.start)/(shot.end-shot.start));
 // Each shot samples a bounded range of the original performance rig.
 // Dialogue, Foley and the new blocking use the edit clock (now).
 float blend=(i-shot.start)/float(shot.end-shot.start+1);
 t=shot.take+(shot.endTake-shot.take)*blend;
 night=shot.loc=='N';lounge=shot.loc!='K';tv=1+.065*sin(10.4*t)+.08*sin(4.9*t+.4)+.04*sin(1.5*t);
}
float E(float a,float b){return smooth(sat((now-a)/(b-a)));}
float windowT(float a,float b,float c,float d){return E(a,b)-E(c,d);}
float accent(float a,float d){return gauss((now-a)/d);}
float hold(float a,float b,float c,float d){return S(a,b)-S(c,d);}
float segment(){
 return sat((t-264.55)/.723f);
}
float peelIndex(){return clamp((t-264.55f)/.723f,0.f,6.f);}
int taken(){return int(peelIndex());}
V nightSlice(){
 float d=peelIndex()-taken();
 V p(-.10,.427+.012+.00785*(11-taken()),-.11);
 return p+V(-.046,.261,-.141)*smooth(sat((d-.23)/.69));
}
float reaction(){
 float q=0;for(float x:{5.48f,13.58f,17.96f,21.32f,35.36f,40.79f,44.5f,48.92f,57.62f,60.23f,70.37f,76.9f,84.55f,88.07f,93.8f,113.6f,118.19f,122.64f,139.01f,151.72f,154.02f,157.44f,163.46f,174.83f,177.06f})
     if(abs(x-now)<1.5)q+=accent(x,.31);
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
    p.y=jar(j).y+.129;
 }
 return p;
}
bool dance(){return t>=291.4f;}
float musicBeat(int id){return (t-291.56f-.19f*id)*TAU/1.15f;}
V startPump(){return V(-.906,.526,-1.258);}
V highPump(){return V(-.513,.99,-.743);}
V actorsHandCarry(){float x=S(154.98,157.9);return V(-.513, .99+.293*S(153.65,154.96),-.755)+V(1.223*x,0,.053*x+.385*S(153.44,154.99));}
V pump(){
 if(lounge){
    float lift=night?1-ease(146.25,148.46):ease(125.09,127.03);
    if(!night&&t>153.5)return actorsHandCarry();
    return mix(startPump(),highPump(),lift)+Y*(.156*sin(PI*lift))+X*(-.082*sin(PI*lift))+V(.01*sin(t*3),.009*sin(t*4),0)*lift;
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
float run(){return windowT(109.62,109.81,121.95,122.16)+windowT(132.55,132.76,138.04,138.24);}
float sit(){return night?1:hold(104.54,106.05,153.93,155.14);}
float searching(){return night?span(146.27,148.95,.57):hold(115.5,117.24,125.51,126.95);}
float walking(int id,float start,float stop,int n, float &phase){
 float p=sat((t-start)/(stop-start));
 phase=PI*(n*p-.5);
 return S(start-.08,start+.29)*(1-S(stop-.28,stop+.04));
}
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
 float move=walkAmount(),step=0;
 a={V(.317*s,0,-.363),-s*.241,.091,.018*pulse(4.4,id),0,0,step,-s*.28,.32,.22,true};
 if(!lounge){
    a.here=id?(t<67||t>=84.5):t>=28;
    float partner=span(41.5,48.43)+span(53.6,63.4)+span(84,93)+span(178,186)+span(225.7,245)+span(254.2,286);
    float work=span(34,40.95)+span(48,52.9)+span(160,176.5)+span(186.4,225)+span(244,253.9);
    a.lean+=work*.083+.125*span(188.4,193.4);
    a.look=-s*(.156+.417*partner);a.down=.345*work+.11-.208*partner;
    a.smirk=id?.12+.55*span(57,62)+.56*span(82,89)+.48*span(178,182)+.64*span(232,240)+.24*span(267,276)-.53*span(277,282):
      .1+.54*span(40,44)+.48*span(49,54)+.6*span(182,187)-.48*span(228,242)-.37*span(250,269)+.65*span(277,283.5);
    float crowd=work*.046+span(165,219)*.056;
    a.p.x-=s*crowd;
    if(t<34){
       float come=id?1-S(23.9,27.75):1-S(27.86,32.3);
       a.p.x+=s*come*1.075;a.turn-=s*come*.83;a.gait=walking(id,id?24.53:28.34,id?27.42:31.9,5,a.phase);
    }
    if(!id&&t>63&&t<93){
       float left=hold(65,68.7,74.9,79.5);
       float right=hold(75.65,79.4,86.83,90.31);
       a.p.x-=left*1.042-right*1.742;
       a.p.z-=.516*hold(66,68.7,86,91);
       a.turn-=1.69*hold(64.7,66.67,74.62,76.4);
       a.turn+=1.19*hold(75.64,77.19,83,85.41);
       a.turn-=1.75*hold(84.1,86.53,91.2,93);
       a.look=.29*pulse(3.1,0);a.down=.23+.2*pulse(3.8,1);if(t<72)a.gait=walking(0,65.3,68.54,6,a.phase);
       else if(t<83)a.gait=walking(0,75.27,79.08,8,a.phase);
       else a.gait=walking(0,87.5,92.1,9,a.phase);
       a.lean+=.16*span(70,73)+.178*span(80.46,83);
       if(t>88){a.p.x-=1.17*S(89.2,92.9);a.turn-=1.24*S(91.2,93);}
    }
    if(id&&t>84&&t<92.6){a.look=.47-1.12*S(87.4,90);a.turn=.16-.43*S(88,90);}
    if(!id&&t>=157&&t<160)a.p.x-=.192*(1-S(157,159.8));
    if(id&&t>=275){a.down=.22-.28*S(276,277);a.look=-.08-.51*S(276.85,277.39);}
    if(!id&&t>=275){a.look=.18+.545*S(276.15,277.15);}
    if(!id){a.p.z+=.081*(span(34.82,41.63)+span(47.84,51.72)+span(159.63,221.82)+span(240.61,256.7));}
    if(id)a.p.z+=.056*(span(196,202)+span(218.7,221.8)+span(245,255));
 }else if(shot.loc=='D'){
    a.here=(id?t>282:true)&&!cue("Reveal")&&!cue("Bag");
    float m=t<24?S(18,21.8):S(282.36+id,288.34+id);
    a.p=V((id?1.49:1.86)+m*(id?.94:1.048),0,(id?.768:.33)-(t<24?.922:1.05)*m);
    a.turn=1.67+1.02*m-2.88*S(289.1,290.27)*(1-id);
    a.down=t<24?.23:.02;a.look=.34*pulse(4,id);a.gait=t<24?walking(id,18.4,21.54,5,a.phase):walking(id,284.6+id*.63,288.2+id*.67,6,a.phase);a.smirk=.37;
    if(id&&t>=290)a.here=false;
 }else if(dance()){
    float b=musicBeat(id),damp=1-id*.77*S(296.74,297.57);
    a.p=V(.74*s+.061*sin(b)*damp,-.042+.037*cos(2*b)*damp,1.102+.034*sin(b*.5));
    a.turn=-s*.123+.116*sin(b*.5);a.roll=.112*sin(b)*damp;
    a.look=-s*(.04+.78*S(296.49,297.69));a.down=.06+.05*cos(b);
    a.lean=.035+.046*sin(2*b);a.smirk=id?.36-.45*S(296.6,297.72):.79;
 }else if(id){
    a.here=!night&&t>=110;
    a.p=V(.933-.079*span(126,135),0,-.519);
    a.turn=-1.13;a.look=-.43;a.down=.23;a.smirk=.25+.39*span(130,136)+.22*span(150,157);
    a.lean+=.133*span(124,135);
 }else{
    float seat=sit(),walk=night?1:S(93.11,97.66);
    float out=night?0:S(155.04,157.88);
    float sink=night?0:.019*beat(106.05,.145)-.004*beat(106.35,.15);
    a.p=V(1.771-2.259*walk+out*1.223,-.306*seat-sink,-.739-.474*seat+.09*(1-walk));
    a.seated=seat;a.turn=-1.526*(1-S(96.37,98.08))*(night?0:1)+out*1.17+.355*span(99.75,103);
    if(!night)a.gait=t<150?walking(id,93.24,97.59,8,a.phase):walking(id,155.06,157.68,5,a.phase);
    float search=searching();
    a.lean=.036+.508*beat(105.32,.71)+.52*beat(154.34,.622)+.172*search+.12*beat(120,.63);
    a.roll+=.279*search+.075*beat(124.51,.7);
    a.turn-=.263*search;
    a.look=night?.07+.62*span(5.6,14,.42)-.66*span(145,150,.5):.68*span(99,104)+.62*span(108,116)+.69*span(129,136)+.732*span(149,155)-.64*search;
    a.down=night?.18-.296*span(3.7,13.9)-.22*span(140,144)+.38*search:.56*search-.23*span(108,116)-.27*span(128,135)-.185*span(149,157)+.094+.17*span(104,106.2);
    a.smirk=.19+.41*span(1,3)-.47*span(124,129)-.41*span(140,148)+.35*span(150,154);
 }
 if(!lounge){
    if(cue("Dish"))a.here=false;
    if(cue("WideK")){
        if(!id){
           // Lead with the eyes. Step back to clear the island before turning.
           float turnAway=S(88.29,89.68);
           a.p=V(-.317-1.54*S(88.84,92.48),0,-.363-.287*S(88.01,89.74));
           a.turn=.241-1.79*turnAway;a.lean=.091-.065*turnAway;
           a.look=.544-.79*S(88.07,88.94);a.down=.054;a.smirk=.51;
           a.gait=walking(0,88.61,92.5,6,a.phase);
        }else{
           a.look=-.49-.35*S(88.26,90.46);a.turn=-.241-.54*S(89,91.87);a.smirk=.16;
        }
    }
    if(cue("Realize")||cue("Thought")||cue("Prove")||cue("Stare")||cue("Ask")||cue("Confess")){
       a.look=-s*(.44f+.15f*E(14.36,15.34));a.down=-.015;a.lean=.036;
    }
    if(cue("Realize")){a.down=.33-.31*E(6.29,7.25);a.look=.12+.36*E(6.47,7.27);a.smirk=-.43;}
    if(cue("Thought")){a.look=.47-1.1*E(40.72,41.51);a.smirk=-.24+.48*E(41.04,41.61);}
    if(cue("Prove")){a.smirk=-.22;a.down=.51*E(16.55,17.44);a.look=.52-.35*E(16.72,17.51);}
    if(cue("Stare")){a.down=.3-.35*E(174.66,175.6);a.look=.08+.56*E(174.87,175.71);a.smirk=-.63;}
    if(cue("Confess"))a.smirk=(now>170?.21+.72*E(177.31,178.49):.08-.25*accent(157.87,.39)+.48*E(158.76,159.81));
    if(cue("Man")&&now>18&&now<22){a.look=.17+.45*E(19.28,20.57);a.down=.33-.39*E(19.22,20.42);a.smirk=-.13;}
    if(cue("Man")&&now>150)a.smirk=.45+.32*E(160.33,161.23);
    if(cue("Ask")||cue("Replay")){a.down=.46;a.look=-s*.22;}
    if(cue("Pair")&&now>150)a.smirk=id?-.21:.72;
    if(cue("Answer")&&now>160){a.down=.3*E(163.14,164.1);a.look=-.52+.35*E(163.13,163.99);a.smirk=.79;}
    if(cue("Prove")||cue("SideCount")||cue("CountIn"))a.down+=.085;
 }else if(night){
    if(cue("Accomplice")||cue("Whisper")){
        if(id){
          a.here=true;a.p=V(.266,0,-.61);a.turn=-1.21;a.lean=.258+.054*pulse(3.9,2);
          a.look=-.63;a.down=.36;a.smirk=cue("Whisper")?.46:.18;
        }
    }
    if(cue("Sleeper")||cue("SleepTalk")||cue("Whisper")){
       a.lean=id?a.lean:-.203-.027*sin(2.21*now);
       if(!id){
          a.p.y+=.007*sin(2.2*now);
          a.look=.147+.10*E(167.96,168.43);a.roll=-.26+.03*sin(now*1.75);
          a.down=.04+.17*accent(171.87,.37);a.smirk=cue("SleepTalk")?-.18:.01;
       }
    }
 }else if(cue("Bet")){a.smirk=.13+.57*E(95.04,96.49);}
 else if(cue("Ear")&&!id){a.look=.52-.33*E(68.1,69.1);a.smirk=-.12;a.down=.24*E(68.7,69.38);}
 else if(cue("Sofa")&&!id){a.smirk=now<61?-.27:.13;}
 a.p.y+=(.0024*pulse(3.35,id)+.0028*syllable[id])*(1-a.seated)-(.008-.011*cos(2*a.phase))*a.gait;
 a.p=a.p+turn(a.turn+PI*.5)*(.024*a.gait*cos(a.phase));
 a.roll+=.025*a.gait*cos(a.phase);
 a.turn+=.055*a.gait*sin(a.phase);
 a.lean+=.048*a.gait;
 a.p.x+=.008*pulse(4.84,id)*(1-a.seated);a.p.z-=.022*reaction()*(1-a.seated);
 a.lean-=.071*reaction();
 if(!id&&night&&t>257&&t<270){
    // Perch at the leading edge for the fast recollection at the end.
    a.p=V(-.35,-.306,-.971);
    a.turn=.082;a.lean=1.009+.053*pulse(.723,0);a.look=-.13;a.down=.33;
 }
}
V chipPoint(){
 V a=actors[0].p;
 float q=t<18?S(1.3,2.76):S(271.86,274.31);
 return a+mix(V(.139,1.417,.311),V(.022,1.533,.197),q);
}
V stolen(){
 auto p=actors[1].p;
 return p+mix(V(-.145,1.321,.308),V(-.052,1.468,.213),ease(275.32,276.6))+Y*(.012*beat(276.15,.2));
}

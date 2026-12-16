void roof(V,float,float,int,bool);
#include "surfaces.h"
void hut(V p,float w,float h){
 float ang=R(-.26,.26);Frame back=place(p,disk(ang),Y,disk(ang+PI/2));
 M mud=M(0x9f906d,CONCRETE).scale(R(.69,1.1));
 box({0,h*.5f,0},{w,h,5.3},mud);
 for(int j:{1,-1}){
 V a=Y*(h+1.46),b=X*j*(.5*w+.7)+Y*(h-.22);
 box3((a+b)*.5,b-a,Y*.24,Z*6.92,M(0x735131,WOOD));
 tri(a+Z*2.65,Y*h+Z*2.65,X*j*w*.5+Y*h+Z*2.65,mud);
 for(int i=0;i<380;i++){
 float z=R(-3.46,3.46);V q=b+Z*z+Y*R(-.14,.14);
 tri(q,q+Z*.067,a+Z*z+Y*.18,M(0x796038,WOOD).scale(R(.48,1.16)));
 tri(q,q+Z*.069,q+X*j*R(.03,.25)-Y*R(.1,.34),M(0x916930));}
 for(int side=0;side<2;side++){
 V n=(side?X:Z)*j;Frame f=place(n*(side?w*.5:2.65),Y.cross(n),Y,n);
 doorstep();
 box({0,1,0},{1.25,2,.06},ebony);
 for(int i=-3;i<=3;i++)box({i*.16f,1,.05},{.147,2,.04},old.scale(R(.54,.86)));
 for(float k:{-.39f,.39f}){
 box({k*5.2f,h*.5f,.06},{.16,h,.18},old);
 box({k*4,1.62,.05},{1,.83,.04},0x1d1510);
 for(int u=-2;u<=2;u++)box({k*4+u*.18f,1.62,.11},{.05,.93,.065},old);}
 for(int i=0;i<12;i++)oval({R(-2.5,2.5),.08,.15},{.32,.21,.24},rock,6,.21);
 F=f;}}
 F=back;
}
void home(){
 atmosphere({-.29,.39,-1},{3.47,2.85,2.04},{.381,.46,.51},{.78,.724,.62},{.127,.244,.369},.0034);
 trackDust();
 ridge();exposure=.732;for(int j:{-1,1})for(int i=0;i<10;i++)willow({j*R(6.4,10.6),0,-R(0,154)},R(6,13),0x525d39);
 panel({0,0,-91},X*740,Z*630,M(0x78654d,28));
 for(int j:{-1,1}){
 for(int i=0;i<12;i++){
 float s=8*i-2;
 if(i%4!=2&&i%5!=0)hut({j*R(6.6,9.3),0,-s},R(4.7,6.5),R(2.15,4.05));
 if(i%3==2)twig({j*R(5.66,6.83),0,-s},Y*R(2.1,3.3)+X*R(-.6,.6),.27,5,0);
 if(i%2)hut({j*R(13.4,18),0,-s},6,3.2);
 }
 for(int i=0;i<3700;i++){
 V a(j*R(1.74,33),0,-R(0,170));float h=R(.18,.75);
 for(int k=0;k<8;k++){V r=disk(k*2.4);tri(a+r*.12,a+r*.12+X*.034,a+r*R(.14,.43)+Y*R(.16,h),M(0xbd8b3e,LEAF));}}
 for(int i=0;i<128;i++){
 V p(j*(2.67+.27*sinf(i*.7)),0,-float(i));if(i%8<4||i>95)continue;
 pipe(p,p+Y*R(.83,1.33)+X*.1,.051,old);
 for(float y:{.33f,.73f})pipe(p+Y*y,p+Y*y-Z*1.21,.043,old);}
 for(int k=0;k<90;k++){
 V a(j*R(3,64),-.1,-R(98,185));
 outcrop(a,{R(1,5),R(.6,2),R(1,4)});}
 box({j*16.f,1.56,-105},{32,3.12,1.1},M(0x886244,CONCRETE));
 box({j*16.f,3.2,-105},{32,.26,1.41},old);
 pipe({j*2.f,0,-105},{j*2.f,5.1,-105},.16,old);
 }
 box({0,4.55,-105},{5.52,.28,.3},ebony);
 for(int j:{1,-1}){
 for(float s:{11.f,36.f,68.f,86.f}){
 V a(j*4,0,-s);
 for(int k=0;k<20;k++)pipe(a+V(R(-.37,.37),k*.068,-.75),a+V(R(-.42,.42),k*.069,.75),.126,old.scale(R(.5,1.1)));
 V u=a+Y*3.6;pipe(a,u,.071,old);
 for(int k=0;k<12;k++){
 V r=u+V(-.041*k*j,.05*sin(k*.67),.079*k);
 V q=u+V(-.041*(k+1)*j,.05*sin((k+1)*.67),.079*(k+1));
 quad(r,q,q-Y*R(.46,.71),r-Y*.56,vermilion);}}
 for(float s:{28.f,52.f,77.f,97.f}){
 V p(j*3.96,0,-s);
 pipe(p,p+Y*1.88,.99,old,11,.17);
 for(int k=0;k<248;k++){
 V a=p+disk(.21*k)*R(.9,1.22);
 tri(a,a+disk(.21*k+1.57)*.11,p+Y*R(1.81,2.3)+ball()*.26,M(0xb9964e).scale(R(.52,1.13)));}}}
 for(int i=0;i<2700;i++){
 V a(R(-5,5),0,-R(0,122));oval(a,V(R(.018,.12))*V(1,.57,1),rock.scale(R(.53,1.41)),6,.27);}
 // Side thickets, wild millet and chipped stone foundations.
 for(int j:{-1,1}){
 for(int i=0;i<42;i++){
 V p(j*R(7.2,27),-.34,-R(-6,165));
 twig(p,Y*R(2.1,4.32)+ball(),.26,4,i%4?0x606337:0xb3853c);}
 for(int k=0;k<13000;k++){
 V p(j*R(1.42,5.1),0,-R(-6,113));float l=R(.063,.49)*(.31+N(p.z,p.x));
 for(int n=0;n<5;n++){V u=disk(2.4*n+k);tri(p,p+X*.016,p+Y*l+u*l*.56,M(k%3?0x736944:0x505731,LEAF).scale(R(.49,1.38)));}
 }
 for(int i=0;i<23;i++){
 V p(j*R(2.12,3.75),0,-R(12,88));
 for(int k=0;k<12;k++)oval(p+ball()*.33,V(.31,.18,.42)*R(.34,1.12),rock,8,.18);}
 }
 for(int i=0;i<4;i++)pipe({-2,.12f+i*.06f,-23.1f+i*.11f},{2,.08f+i*.064f,-23.18f+i*.11f},.113,old,12);
 for(float s:{51.15f,72.05f})for(int x=-5;x<5;x++)for(int j=0;j<(s>60?5:3);j++)box({x*.53f,.135f+j*.257f,-s+R(-.043,.043)},{.51,.25,.46},M(0x876951,ROCK).scale(R(.61,1.13)));
}
#ifdef JADE_LEAP
V leapOrigin;
#endif
void first(float t){
 float s=t*5.5+max(0.f,t-19)*max(0.f,t-19)*1.92;
 float h=0,tuck=0,run=1,crouch=0;
 for(auto j:vector<V>{{4.2,.38,.71},{9.3,.546,1.46},{13.1,.708,2.48}}){
 float f=(t-j.x)/j.y;
 h+=j.z*sat(1-f*f);
 tuck+=.91*pulse(0,.71,f);
 run*=1-ease(1.22,.43,abs(f));
 crouch+=.145*(pulse(-1.04,.21,f)+pulse(1.06,.19,f));}
 float r=t-16.73;
 if(r>=0)h=r<2.27?11.52*r-3.13*r*r:10.016-1.26*sinf(min(PI,(r-2.27f)*1.46f))+14*ease(19.9,24.6,t);
 run*=1-ease(16.51,17.18,t);
 tuck+=ease(16.68,17.21,t)*(1-ease(18.47,19,t));
 crouch+=.22*pulse(16.65,.16,t)+.246*pulse(19.105,.209,t);
 float phase=t*TAU*1.82;
#ifdef SERENE
 h+=33*ease(21.5,28.3,t);
#endif
 V p(.21*sinf(.91*t),h,-s);
#ifdef JADE_LEAP
 leapOrigin=p;
#endif
 V base=p-Y*min(.96f,h*.26f);
 float ang=.248*sin(t*.74)+1.11*pulse(18.91,.98,t);
 float dist=3.66+1.83*ease(2,9,t)+1.16*sin(.63*t)-.97*pulse(0,2,t)+1.49*pulse(17.76,2.36,t);
 dist=max(dist,2.39f);
 V cam=p+V(sin(ang)*dist,1.26+.28*sin(t*1.09)-.79*pulse(0,1.56,t)+.62*sinf(.57*t)+.035*run*sin(phase*2),cos(ang)*dist);
 cam.y=max(1.112f,cam.y)+1.53*pulse(10.1,.68,t)+1.79*pulse(14.31,.88,t);
 camera(cam,p+Y*(.98+.18*pulse(17.6,1.26,t)) - Z*.34,.048*sin(1.84*t)-.16*pulse(18.25,1.13,t),.797+.094*ease(12,18,t));
 traveller(p,-.07f*cos(.91*t)*run,phase,run,tuck,crouch,ease(17.32,19.38,t)*.72,0);
 if(t>17.53){
 float u=1-ease(17.58,19,t);
#ifdef WIND_TEST
 deckStart=sets[0].tri.size();
#endif
 mount(p+V(12*u,-4.2*u+.027,5.6*u),.8*u,0);}
 for(int i=0;i<103;i++){
 float z=fmodf(i*.015+.87*t,1.53);
 V a=p+V((hash2(i,1)-.5f)*(.42+z),.043+z*.53*hash2(i,2),z*5.53);
 float k=.013*sinf(z*2.044);
 if(t<16.75&&h<.12)tri(a,a+X*k,a+Y*k,M(0xdbb379));}
}

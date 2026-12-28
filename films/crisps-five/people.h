#include "arms.h"
void person(int id){
 Actor a=actors[id];if(!a.here)return;
 float h=id?.964:1,dir=id?1:-1;
 V at=a.p;float lean=a.lean,turnTo=a.turn,roll=a.roll;
 auto floor=pose(at,turnTo,0);
 M pants(id?0x623637:0x233342,WOOL);
 for(int j:{-1,1}){
    float s=j*sin(a.phase)*a.gait,air=sat(j*cos(a.phase))*a.gait;
    V hip(.093*j,.869*h,0);
    V foot(.118*j,.085+.403*a.seated+.093*air,.237*s+.355*a.seated);
    V knee(.116*j,.485+.113*air+.377*a.seated,.094+.105*s+.1*air+.282*a.seated);
    form({hip+Y*.063,hip,mix(hip,knee,.62),knee,mix(knee,foot,.44),foot},{.104,.103,.091,.079,.073,.061},pants,X,.92,16,18,.002);
    oval(foot+V(0,-.028,.044),V(.078,.058,.138),id?M(0xf2ddb6):M(0x202637),18);
    oval(foot+V(0,-.063,.044),V(.078,.02,.139),ivory,18);
 }
 F=floor;
 auto back=pose(at+Y*(.96*h),turnTo,lean,roll);
 place(-Y*(.96*h),X*h,Y*h,Z*h);
 M cloth=id?cinnamon:knit;
 if(!getenv("ONLY_HANDS")){
 player(id?2:0);
 pipe(Y*1.411,Y*1.647,.058,flesh,28);
 form({Y*.76,Y*.98,Y*1.12,Y*1.29,Y*1.385,Y*1.419,Y*1.456},{.171,.181,.168,.193,.211,.174,.076},cloth,X,.66,40,45,.004);
 for(int i=0;i<4;i++){float h=1.434+i*.016;pipe(Y*h,Y*(h+.017),.086-i*.0011,id?ivory:band,36);}
 for(int j=0;j<3;j++)ring(Y*(1.447+.018*j),X,Z,.085-j*.001,.0015,id?gilt:knit,42);
 }
 V sh[2];
 for(int i:{-1,1}){
  V s(i*.173,1.356+.011*syllable[id],.012);
  if(!getenv("ONLY_HANDS"))oval(s,{.066,.067,.073},cloth,24);sh[(i+1)/2]=F.pt(s);
 }
 F=back;
 for(int i:{-1,1})arm(sh[(i+1)/2],i,id,cloth);
}
void cast(){person(0);person(1);}

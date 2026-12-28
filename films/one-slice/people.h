#include "hands.h"
void person(int id){
 float h=id?.964:1,dir=id?1:-1;
 float flinch=beat(30.56,.22)+beat(54.64,.27)+beat(155.24,.24)+beat(161.73,.32);
 float wrench=span(81,96.6)+span(129.2,146.22);
 float press=(!id)*wrench;
 float side=dir*(.332-.037*span(82,95)-.046*span(132,147)+.072*flinch);
 float move=id?.378*on(49.05,50.46,50.48,54.06)-.146*span(52.4,54.94,1.33)-.159*on(146.67,148.28,168.6,171.31)-.093*on(13.76,14.94,16.14,17.36)-.065*on(98,98.77,99.26,100.21)+.082*span(139.1,142):.078*span(119,125)-.079*span(61.1,62.6)-.071*span(14,16.5);
 V at(side+move+.011*pulse(3.64,id),.005*pulse(2.43,id)+.009*syllable[id]+.011*press*cos(rotation()),-.384-.052*flinch+.051*(id?greenOffer():showRed())*(1-(id?greenOffer():showRed()))*4+.029*span(0,51,.5)+.014*pulse(4.7,id)+.052*span(52.7,55,1)+id*.064*span(147.1,150,1)+.073*span(37.96,43,.79)+.055*span(170.72,172,.8));
 float lean=.078+.10*span(37.6,43)+.143*span(60.2,66.3)+.091*span(70.42,76)+.087*span(81,96)+.143*span(105,113)+.097*span(129,147)-.119*flinch;
 float turnTo=-dir*(.299+.094*checkPartner()-.127*span(50.1,52.78)*id);
 float roll=.021*pulse(3.94,id)+.043*flinch+.024*press*sin(rotation());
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

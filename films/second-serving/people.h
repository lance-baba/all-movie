#include "arms.h"
void person(int id){
 float h=id?.964:1,dir=id?1:-1;
 float leanIn=(id?span(139,155,.62)+span(195,232,1)+span(348,395,1):span(99,132,.99)+span(172,185,.94)+span(371,382,.73));
 float side=dir*(.303-.04*sat(showTable())-.045*leanIn+.025*reaction());
 V at(side+.014*pulse(3.64,id),.005*pulse(2.43,id)+.009*syllable[id],-.366-.035*reaction()+.013*pulse(4.7,id)+.041*leanIn);
 float lean=.069+.081*sat(showTable())+.089*leanIn-.08*reaction();
 float turnTo=-dir*(.207+.125*checkPartner()+.055*leanIn);
 float roll=.018*pulse(3.94,id)+.022*reaction();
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

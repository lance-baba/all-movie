#include "legs.h"
#include "arms.h"
void person(int id){
 Actor a=actors[id];if(!a.here)return;
 float h=id?.964:1,dir=id?1:-1;
 V at=a.p;float lean=a.lean,turnTo=a.turn,roll=a.roll;
 M pants(id?0x54343d:0x222f41,WOOL);
 if(!getenv("ONLY_HANDS"))legPair(id,a,h,pants);
 auto back=pose(at+Y*(.96*h),turnTo,lean,roll);
 place(-Y*(.96*h),X*h,Y*h,Z*h);
 M cloth=id?cinnamon:knit;
 if(!getenv("ONLY_HANDS")){
 player(id?2:0);
 if(dance())tutu(id);
 form({Y*1.414,Y*1.46,Y*1.493,Y*1.536+Z*.009,Y*1.604+Z*.016},{.091,.079,.061,.054,.058},flesh,X,.94,36,18);
 form({Y*.791,Y*.98,Y*1.12,Y*1.29,Y*1.396,Y*1.433,Y*1.466},{.171,.181,.168,.193,.215,.172,.079},cloth,X,.66,40,45,.004);
 for(int i=0;i<4;i++){float h=1.446+i*.013;pipe(Y*h,Y*(h+.017),.086-i*.0011,id?ivory:band,36);}
 for(int j=0;j<3;j++)ring(Y*(1.456+.014*j),X,Z,.085-j*.001,.0015,id?gilt:knit,42);
 }
 V sh[2];
 for(int i:{-1,1}){
  V s(i*.173,1.382+.006*syllable[id]+(dance()?.046*sat(cos(musicBeat(id))):0),.012);
  if(!getenv("ONLY_HANDS"))oval(s,{.066,.067,.073},cloth,24);sh[(i+1)/2]=F.pt(s);
 }
 F=back;
 for(int i:{-1,1})arm(sh[(i+1)/2],i,id,cloth);
}
void cast(){person(0);person(1);}

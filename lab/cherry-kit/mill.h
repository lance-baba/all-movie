#pragma once
// Table origin is directly below the punch. Store fruits in a single inclined lane.
// Chute, press, fork, return spring, discharge and seed box are one assembly.
namespace stonefruit {
const M mint(0x117976,ENAMEL),rubber(0x113e42),bone(0xffefcb,KPAINT),amber(0xffa928,ENAMEL);
float cap(float stroke){return .312f-stroke*.052f;}
V feed(float x){return V(-x,.170+.279*x,0);}
V slide(float t){return V(.092*t,.170-.037*t*t-.005*t,.072*t);}
void rails(V a,V b,float width,M material){
 V tangent=(b-a).unit(),side=Y.cross(tangent).unit(),n=tangent.cross(side);
 box3((a+b)*.5-n*.018,side*width,b-a,n*.005,material);
 for(int s:{-1,1}){
  V delta=side*(s*(width*.5-.001))-n*.009;
  box3((a+b)*.5+delta,side*.003,b-a,n*.016,material);
  pipe(a+delta+n*.008,b+delta+n*.008,.00148,bone,14);
 }
}
void pitter(float stroke){
 float top=cap(stroke);
 // Open viewing window at the front of the stone collection drawer.
 for(int i:{-1,1})for(int k:{-1,1})
    pipe({-.019+.055*i,0,.035*k},{-.019+.055*i,.011,.035*k},.009,rubber,20);
 cushion({-.019,.013,0},{.079,.008,.055},mint);
 cushion({-.019,.020,0},{.075,.004,.051},bone);
 box({-.019,.076,-.044},{.14,.107,.005},bone);
 for(int s:{-1,1}){
  box({-.019+.069*s,.076,0},{.004,.109,.089},mint);
  pipe({-.019+.068*s,.020,.043},{-.019+.068*s,.133,.043},.0034,mint,20);
 }
 panel({-.019,.075,.044},X*.134,Y*.104,M(0x345968,GLASS));
 for(int s:{-1,1})pipe({-.019+.067*s,.023,.044},{-.019+.067*s,.13,.044},.0014,cream,12);
 for(float y:{.026f,.123f}){
  box({-.019,y,.044},{.135,.003,.0035},bone);
 }
 for(int j=0;j<4;j++)box({-.072,.044+.016*j,.0442},{j%2?.01f:.005f,.001,.001},cream);
 // Open throat, no plate crossing the pit trajectory.
 for(int q:{-1,1}){
  box({-.019,.133,.033*q},{.151,.012,.034},mint);
  box({q==1?.035f:-.054f,.133,0},{q==1?.037f:.074f,.012,.042},mint);
 }
 pipe({0,.140,0},{0,.155,0},.017,bone,48,.02,false);
 ring(Y*.155,X,Z,.014,.0035,mint,44);
 ring(Y*.155,X,Z,.009,.0019,rubber,44);
 // Cantilever on a rear spine keeps the fruit visible from the front.
 cushion({0,.192,-.040},{.022,.062,.011},mint);
 cushion({0,.242,-.015},{.024,.013,.037},bone);
 pipe(Y*.223,Y*.257,.019,mint,44);
 for(int j=0;j<4;j++)ring(Y*(.227+j*.007),X,Z,.019,.0008,rubber,48);
 pipe(Y*.256,Y*.262,.015,amber,40);
 pipe(Y*(top-.114),Y*(top-.008),.005,chrome,32);
 pipe(Y*(top-.086),Y*(top-.01),.009,amber,36);
 for(int i=0;i<4;i++){
   V a=disk(PI*.5*i)*.0034;
   pipe(a+Y*(top-.114),a+Y*(top-.119),.00132,steel,12,.0007);
 }
 pipe(Y*(top-.018),Y*(top-.011),.021,mint,48,.036);
 pipe(Y*(top-.012),Y*(top-.005),.036,mint,54);
 ring(Y*(top-.006),X,Z,.034,.0027,amber,48);
 oval(Y*(top-.005),{.034,.005,.034},mint,54);
 for(int k=0;k<4;k++)ring(Y*(top-.001-.0003*k),X,Z,.007+.005*k,.00056,mint,44);
 rails(feed(.181),feed(.016),.045,bone);
 for(int s:{-1,1}){
   box3(feed(.1)+Z*(.022*s)-Y*.006,feed(.18)-feed(.02),Y*.011,Z*.003,mint);
   pipe(feed(.181)+Z*(.022*s)-Y*.001,feed(.016)+Z*(.022*s)-Y*.001,.002,bone,16);
 }
 box(feed(.184),{.005,.034,.046},mint);
 pipe({-.083,.138,0},feed(.083)-Y*.016,.009,mint,24,.012);
 for(int i=1;i<8;i++)rails(slide(i/8.f),slide((i+1)/8.f),.041,mint);
}
}

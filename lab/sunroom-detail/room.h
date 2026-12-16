#include "walls.h"
#include "birthday.h"
void partyDress(){
 party();
 // A sagging cord with cut-paper pennants.
 for(int i=-10;i<10;i++){
  auto knot=[](float x){return V(x,2.71+.105*x*x,-1.394);};
  V a=knot(.255*i),b=knot(.255*(i+1));
  pipe(a,b,.005,walnut);
  tri(mix(a,b,.06),mix(a,b,.94),(a+b)*.5-Y*.256+Z*.042,partyTone[(i+11)%5]);
 }
 parcel({-.61,.017,.367},.264,2);parcel({-.456,.017,.59},.174,0);
 parcel({.562,.017,.417},.241,1);parcel({.42,.017,.58},.15,3);
 for(int i=0;i<72;i++){
  auto f=pose({R(-.93,.93),.019,R(.28,1.23)},R(0,6),0);
  box({},{.013,.001,.033},partyTone[i%5]);F=f;
 }
}
void room(bool birthday){
 sun=V(-.52,.59,-1).unit();
 const M milk(0xf3efe4,PLASTER);
 box({0,-.069,.75},{7.7,.11,5.8},walnut);
 for(int i=0;i<32;i++)for(int j=-4;j<4;j++){
  box({1.47*j+(i%4)*.3675,-.012,-1.914+i*.172},{1.468,.024,.171},M(0xd6ae89,WOOD).scale(R(.87,1.09)));
 }
 box({0,3.56,.75},{7.69,.12,5.76},milk);
 box({0,1.75,3.57},{7.6,3.5,.14},milk);
 box({1.735,1.75,-2.07},{4.13,3.5,.14},M(0xe0efec,PLASTER));
 box({-3.55,1.75,-2.07},{.46,3.5,.14},milk);
 box({-1.825,3.36,-2.07},{2.99,.28,.14},milk);
 panel({-1.825,1.61,-2.08},X*2.99,Y*3.22,{0x4a5361,GLASS});
 for(float x:{-3.32f,-2.32f,-1.32f,-.33f})box({x,1.61,-2},{.039,3.22,.095},charcoal);
 for(float h:{.033f,2.63f,3.21f})box({-1.82,h,-2},{3,.045,.099},charcoal);
 auto f=place(-Z*2);shutters(-3.17);shutters(-.53);F=f;
 f=pose({-3.7,0,.75},PI/2,0);
 for(int s:{-1,1})box({s*2.116,1.75,-.07},{1.27,3.5,.14},milk);
 box({0,.24,-.07},{3,.48,.14},milk);box({0,3.22,-.07},{3,.56,.14},milk);
 panel({0,1.71,-.072},X*2.98,Y*2.49,{0x4a5361,GLASS});
 for(int i=-2;i<=2;i++)box({.74*i,1.71,0},{.036,2.52,.106},charcoal);
 for(float y:{.48f,2.46f,2.94f})box({0,y,0},{3,.04,.098},charcoal);
 box({0,.45,.074},{3.18,.065,.292},ashWood);shutters(1.414);shutters(-1.414);
 F=f;
 for(int i:{-1,1}){
  box({i*3.68,.062,.75},{.041,.124,5.5},linen);
  box({0,.061,.75+i*2.73},{7.37,.122,.041},linen);
  box({i*3.664,3.451,.75},{.074,.093,5.5},linen);
  box({0,3.451,.75+i*2.71},{7.39,.093,.084},linen);
  for(int j=-1;j<=1;j++)cylinder({2.68*i,3.484,.75+1.89*j},.069,.02,charcoal);
 }
#include "garden.h"
 auto ext=pose({0,0,.4},PI/2,0);
#include "garden.h"
 F=ext;
 characterWall();reading();media();entrance();
 comforts();
 lantern({-.16,2.669,.08},.474,.831);
 V c={-.072,0,.203};
 cylinder(c,1.365,.017,biscuit);
 for(int i=0;i<9;i++)ring(c+Y*.017,X,Z,1.186+i*.019,.006,i==1||i==5?0x964c33:0xc89e70,160);
 for(int k=0;k<108;k++){
  V v=turn(k*TAU/108),u=v.cross(Y);
  pipe(c+Y*.018+v*1.212-u*.014,c+Y*.018+v*1.255+u*.014,.005,ivory,6);
 }
 if(birthday)partyDress();else table();personal(birthday);
}

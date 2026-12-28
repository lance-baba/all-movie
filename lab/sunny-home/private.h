#include "utility.h"
void vestibule(){
 auto f=pose({1.5,0,2.402},-PI/2,0);
 for(int j=-13;j<=12;j++)box({j*.049-.684,1.31,.016},{.033,2.62,.028},kOak);
 auto g=place({.79,0,0});credenza(.736);home::catchall({-.193,.57,.231},-.21);
 sprig({.394,.57,.196},.653,10,porcelain);
 pipe({0,1.421,.015},{0,1.421,.059},.511,M(0xa4bab6,MIRROR),96);
 ring({0,1.421,.059},X,Y,.514,.023,kOak,128);F=g;
 g=place({-.68,0,.022});
 for(int k:{-1,1})box({k*.485,.202,.215},{.051,.404,.396},ashWood);
 box({0,.09,.224},{1.02,.034,.389},ashWood);box({0,.415,.216},{1.117,.029,.422},ashWood);
 cushion({0,.462,.227},{.549,.045,.208},clay);
 int cloth=home::bind(home::Weave);
 for(int j:{-1,1}){
  home::slide({.166+j*.069,.107,.233},j*.037,0x3a6c5f,cloth);
  home::slide({-.122+j*.096,0,.686+j*.052},3.05+j*.165,0xb55337,cloth);
 }
 box({0,1.79,.031},{1.171,.101,.061},ashWood);
 for(int i=-2;i<=2;i++)pipe({i*.232,1.782,.057},{i*.232,1.836,.148},.02,walnut,22);
 home::tote({-.232,1.834,.145},.02);
 F=g;F=f;
 hallRun();
 f=pose({-.249,0,3.536},PI/2,0);
 landscape({0,1.579,.026},.924,0);F=f;
 if(atlas)return;
 for(int j=-1;j<=1;j+=2){
  box({1.457,1.449,3.174+.591*j},{.089,.342,.039},M(V(2.55,1.847,1.263),LIGHT));
 }
 for(int j=0;j<3;j++){
  cylinder({.617,2.861,-.284+1.791*j},.089,.039,charcoal);
  cylinder({.617,2.859,-.284+1.791*j},.081,.003,M(V(1.53,1.23,1.05),LIGHT));
 }
}
void nightstand(V p,int side){
 auto f=place(p);
 for(int s:{-1,1})for(int j:{-1,1})pipe({s*.186,0,j*.158},{s*.159,.222,j*.15},.015,walnut,24,.022);
 box({0,.352,0},{.486,.319,.414},kOak);
 for(int s:{-1,1}){
  box({0,.355+s*.077,.21},{.468,.14,.019},ashWood);
  pipe({0,.355+s*.077,.22},{0,.355+s*.077,.249},.017,brass,16);
 }
 cylinder({0,.513,-.031},.091,.028,walnut);
 cylinder({0,.54,-.031},.011,.254,brass);
 cylinder({0,.742,-.031},.142,.176,M(V(1.42,1.177,.794),LIGHT),.102);
 ring({0,.742,-.031},X,Z,.142,.003,walnut,72);
 if(side==1){
  auto g=pose({-.081,.519,.135},-.104,0);
  slab({},.155,.012,.071,.005,ironK);box(Y*.006,{.147,.002,.065},M(0x24303c,MIRROR));F=g;
 }
 F=f;
}
void bedroom(){
 // The headboard faces -Z. Pinched piping and folded striped linen at the foot.
 auto w=pose({3.71,0,4.299},PI,0);
 box({0,1.222,.015},{3.863,2.444,.03},M(0xa6bbb0,PLASTER));
 for(int i=-13;i<=13;i++)box({.14*i,.772,.053},{.014,1.544,.04},M(0x94ac9d,PLASTER));
 box({0,1.554,.045},{3.86,.052,.089},M(0x94ac9d,PLASTER));
 landscape({-.318,2.057,.06},.78,1);
 landscape({.31,2.057,.06},.78,0);
 for(int i:{-1,1}){
  for(int j:{-1,1})cylinder({i*.791,j>0?.012:0,1.11+j*.806},.041,.21,kOak);
  nightstand({1.333*i,0,.357},i);
 }
 cylinder({0,.012,1.154},.15,.16,walnut);
 box({0,.222,1.149},{1.866,.163,2.09},kOak);
 home::pad({0,.412,1.15},{.904,.119,1.013},linen);
 home::pad({0,.686,.13},{.991,.501,.061},M(0xb86849,LINEN),true);
 for(int i:{-1,1}){
  auto a=pose({i*.44,.742,.366},i*.08,.42);
  home::pad({},{.411,.238,.135},ivory,true,.122);F=a;
  home::pad({i*.391,.603,.583},{.339,.101,.179},i<0?seafoam:biscuit);
 }
 auto quilt=[](float u,float v){
  float x=2*u-1,z=.672+1.608*v;
  float edge=max(0.f,(abs(x)-.86f)*7.143f),bottom=max(0.f,(v-.918f)*12.195f);
  float r=.008*cos(38*x+7*v)+.007*sin(28*v-8*x)+.013*sin(15*x+8*v)+.011*cos(52*x-13*v)*edge;
  return V(x*1.03-copysignf(.092*edge*edge,x),.625+r-.34*edge*edge-.319*bottom*bottom+.292*edge*bottom,z-.072*bottom*bottom);
 };
 grid(quilt,M(0xead7b8,LINEN),180,118);
 grid([&](float u,float v){return quilt(u,.611+.254*v)+Y*.008;},M(0x588a80,LINEN),160,55);
 for(float start:{.642f,.653f,.821f,.834f})grid([&](float u,float v){return quilt(u,start+.005*v)+Y*.009;},biscuit,156,5);
 {
  grid([&](float u,float v){return quilt(u,.041*v)+Y*(.023-.024*v);},ivory,120,7);
 }
 auto mat=place({0,0,1.702},X*1.5,Y,Z);cylinder({},1.045,.012,M(0xc8956d,LINEN));F=mat;F=w;
 auto f=place({3.588,0,-.436});
 for(int i:{-1,1})for(int j:{-1,1})pipe({.656*i,0,.38+.244*j},{.589*i,.728,.38+.22*j},.021,walnut,22,.032);
 box({0,.736,.373},{1.53,.046,.647},ashWood);
 sprig({.524,.761,.235},.469,11,porcelain);
 books({-.527,.76,.231},5,2);
 box({.064,.7685,.479},{.392,.019,.249},steel);
 auto m=pose({.064,.899,.335},0,-.192);
 slab({},.395,.244,.015,.013,charcoal);
 box(Z*.009,{.372,.218,.004},M(0x324245,MIRROR));F=m;
 for(int j=0;j<5;j++)for(int i=0;i<13;i++)box({-.083+.024*i,.780,.397+j*.021},{.021,.004,.018},charcoal);
 box({.11,1.817,.157},{1.544,.032,.242},ashWood);
 books({-.238,1.835,.158},8,2);sprig({.596,1.835,.149},.376,9,blue);
 for(int i:{-1,1})box({.114+.519*i,1.741,.084},{.024,.157,.12},brass);
 for(int j=0;j<4;j++){
  auto v=pose({-.483+j*.193,1.43-.095*(j%2),.01},0,0,.153*sin(j+1));
  box({},{.151,.194,.006},j%3==0?ivory:sunflower);
  box({0,.063,.006},{.092,.007,.001},ebony);
  for(int k=0;k<6;k++)box({0,.034-k*.017,.006},{.064+.038*sin(k),.004,.001},walnut);
  box({0,.092,.006},{.048,.028,.002},seafoam);F=v;
 }
 cylinder({.555,.76,.595},.077,.022,blue);
 pipe({.555,.78,.595},{.555,1.127,.595},.01,brass,16);
 pipe({.555,1.127,.595},{.369,1.288,.546},.009,brass,16);
 cylinder({.369,1.168,.546},.123,.121,blue,.046);
 cylinder({.369,1.167,.546},.11,.003,M(V(1.7,1.27,.78),LIGHT));
 sprig({1.43,0,.622},1.657,14,ashWood);
 
 benchChair({.033,0,.931},2.88,blue);
 F=f;
 auto g=pose({1.625,0,2.911},PI/2,0);
 box({0,1.274,.278},{2.484,2.548,.518},walnut);
 for(int i=0;i<4;i++){
  float x=(i-1.5)*.618;
  box({x,1.275,.555},{.611,2.53,.037},M(0xead6b4,KPAINT));
  x+=(i%2?-.23:.23);pipe({x,.892,.594},{x,1.277,.594},.01,brass,16);
  for(float h:{.892f,1.277f})pipe({x,h,.572},{x,h,.594},.009,brass,16);
 }
 F=g;
}
void privateRooms(){vestibule();laundry();bath();bedroom();}

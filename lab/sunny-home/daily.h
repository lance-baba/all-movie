// Removable foreground and continuity marks. Scratching post and a wool mouse.
void pet(V at){
 auto f=pose(at,-.204,0);
 M cord(0xdcb280,LINEN),fuzz(0xc58756,WOOL);
 cylinder({},.314,.037,kOak);
 cylinder(Y*.037,.305,.014,biscuit);
 for(int j=0;j<2;j++){
  V p((j?1:-1)*.152,.046,.012);
  float h=j?.526:1.025;
  cylinder(p,.062,h,cord);
  for(int i=0;i<h/.009;i++)ring(p+Y*(.009*i),X,Z,.062,.0042,i%5?cord:biscuit,30);
  V a=p+Y*h;
  cylinder(a,.216,.032,ashWood);
  cylinder(a+Y*.032,.213,.031,biscuit);
  if(!j){
   ring(a+Y*.067,X,Z,.211,.024,clay,76);
   pipe(a-X*.186,a-X*.186-Y*.265,.002,ebony);
   oval(a-X*.186-Y*.283,.034,fuzz,18);
  }
 }
 auto t=pose({-.206,0,.435},.56,0);
 oval({0,.031,0},{.03,.031,.06},clay,24);
 for(int j:{-1,1})oval({j*.013,.055,.01},{.013,.015,.005},M(0xe9c3a1,WOOL),16);
 stroke3({0,.03,-.054},{-.099,-.017,-.098},{-.142,.007,-.061},.004,cord,.004);
 F=t;F=f;
}
void hallRun(){
 auto f=pose({.55,0,3.67},0,PI/2);
 M weave(0x37605e,LINEN);
 slab({0,0,-.006},1.128,.658,.012,.076,weave);
 for(int i:{1,-1}){
  for(int j=0;j<3;j++)box({i*(.442+.021*j),0,-.013},{.01,.6,.001},biscuit);
  for(int j=0;j<38;j++)pipe({i*.56,-.255+j*.014,-.009},{i*(.585+.01*sin(j)),-.255+j*.014,-.004},.003,biscuit,6);
 }
 F=f;
}
void towelRail(V p,float yaw){
 auto f=pose(p,yaw,0);
 for(int s:{-1,1})pipe({s*.284,0,0},{s*.284,0,.094},.012,brass);
 pipe({-.296,0,.089},{.296,0,.089},.009,brass,18);
 for(int i:{-1,1}){
  auto cloth=[&](float u,float v){return V(.127*i+.212*(u-.5),.018-v*(i<0?.451:.362),.112+.016*sin(u*24+.6*v)+.009*sin(10*u+v*6));};
  grid(cloth,i<0?clay:seafoam,60,32);
  for(int j=0;j<3;j++)grid([&](float u,float v){return cloth(u,.819+j*.042+.013*v)+Z*.001;},ivory,60,4);
 }
 F=f;
}

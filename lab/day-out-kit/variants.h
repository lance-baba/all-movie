#pragma once
// Each prop belongs to one location in a take. Variants 0/1 share lens and time.
int take=0;
void packing(){
 V p(-3.03,.75,-.476);
 kit::gingham(p+V(.341,0,-.161),-.086);
 home::mandarin(p+V(.263,.038,-.13),.039,1);
 home::mandarin(p+V(.383,.04,-.118),.041,0);
 kit::lunch(p+V(.00,0,.001),-.14,take!=1,p+V(-.019,0,.216));
 if(take!=2)kit::flask(p+V(-.232,0,-.073),.33,take!=1,p+V(-.19,0,.115));
}
void setProps(){
 V desk(3.362,.759,.018);
 if(take==2)kit::flask(desk,.29,true,{});
 if(take==0||take==1){
  kit::wheat({-4.128,0,.356},.25);
  kit::sitting({-4.508,0,.474},-2.82,take==1?-.84:-.22,take==1?.405:-.17);
 }else if(take==2){
  kit::wheat({.505,0,-4.423},.36);
  kit::sitting({.881,0,-4.529},-.44,.36,-.14);
 }
}

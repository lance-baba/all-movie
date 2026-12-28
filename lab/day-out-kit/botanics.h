#pragma once
namespace kit {
// Metres. The foot of the saucer is the placement anchor. No loose blades.
void wheat(V base,float yaw=0,int cultivar=37){
 auto prev=pose(base,yaw,0);unsigned save=seed;seed=cultivar;
 M claypot(0xc37751,home::bind(home::Pottery)),creamBand(0xe8ca9f,LINEN);
 home::lathe({{0,0},{.069,0},{.074,.002},{.079,.014},{.079,.018},{.075,.018},{.068,.006},{0,.006}},claypot);
 home::lathe({{0,.006},{.054,.006},{.057,.011},{.071,.105},{.074,.106},{.076,.119},{.073,.122},{.068,.12},{.067,.106},{.055,.021},{0,.021}},claypot);
 for(float y:{.05f,.054f,.058f})ring(Y*y,X,Z,.0574+(y-.011)*.148,.0012,creamBand,96);
 ring(Y*.12,X,Z,.074,.0015,claypot.scale(.68),112);
 cylinder(Y*.098,.066,.008,0x47342b);
 for(int j=0;j<150;j++){
  V r=turn(R(0,TAU))*(.062*sqrt(R()))+Y*.106;
  oval(r,V(.003,.0027,.0037)*R(.55,1.4),j%17==0?0xb59c72:j%9?0x4a3921:0x74592f,8);
 }
 int leaves[]={0x65963b,0x88ab39,0x729342,0x9eb842,0x587635};
 for(int j=0;j<224;j++){
  float a=R(0,TAU),r=sqrt(R()),h=R(.089,.185)*(1.12-.36*r);
  V root=turn(a)*(.059*r)+Y*.101,u=turn(a+R(-.74,.74)),k=u.cross(Y);
  float w=R(.0015,.0032),lean=R(.026,.078)*(.24+r),curl=R(.04,.54);
  auto blade=[&](float t,float x){return root+u*(lean*t*t)+Y*(h*t*(1-curl*t*t))+
    (k*cos(t)+u*sin(t))*(x*w*(1-pow(t,3)))+u*(abs(x)*w*.26*(1-t));};
  M leaf=M(leaves[j%5],LEAF).scale(R(.58,1.21));
  for(int i=0;i<11;i++)for(int b:{-1,1}){
   float t=i/11.f,v=(i+1)/11.f;
   quad(blade(t,0),blade(t,b),blade(v,b),blade(v,0),b==1?leaf:leaf.scale(.81));
  }
 }
 seed=save;F=prev;
}
}

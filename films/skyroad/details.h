void willow(V p,float h,int hue){
 Frame f=place(p,X*(h/8),Y*(h/8),Z*(h/8));
 curve(V(0),Y*2.1,Y*2.7+X*.84,Y*4.6,.39,old.scale(.5),10,.36);
 for(int i=0;i<11;i++){
 V a=disk(i*2.4)*R(1.48,3.39)+Y*R(4.31,6.8);
 curve(Y*3.15+X*.38,Y*4.7+X*.34,a+Y*.66,a,.119,old.scale(.61),7);
 for(int j=0;j<18;j++){
 V o=a+ball()*R(.22,1.11);float l=R(1.22,4.34);
 V b=a;
 for(int u=0;u<9;u++){
 float w=u*.125;
 V c=o-Y*w*l+V(.19*sin(4*w+j),0,.26*w);
 pipe(b,c,.009,M(0x444629),3,-1,false);
 for(int v=0;v<4;v++){
 V q=mix(b,c,v*.25f),d=disk(v*2.4+j);
 tri(q-d*.027,q+d*.027,q+d*.172-Y*.262,M(hue,LEAF).scale(R(.41,1.26)));}
 b=c;}
 }}
 F=f;}
#include "watershed.h"
void ridge(){
 if(scene==0){watershed();return;}
 for(int k=0;k<3;k++)for(int i=0;i<28;i++){
 V pos(R(-406,406),-18,-R(259,426)-126*k);
 float w=R(22,66),h=R(43,124)+k*47;
 auto pt=[&](int a,float t){
 V u=disk(TAU*a/48);
 float r=fb(u.x*2.1+pos.x,u.z*2.1+t*.91,5);
 return pos+u*w*(.56+.69*r)*powf(sat(1-t),.436f)+Y*h*t*(.615+.46*r)+X*(h*t*.09f);};
 for(int i=0;i<48;i++)for(int j=0;j<16;j++){
 float a=j/16.f,b=a+.0625;
 quad(pt(i,a),pt(i+1,a),pt(i+1,b),pt(i,b),M(0x3c433b,ROCK));}
 }}

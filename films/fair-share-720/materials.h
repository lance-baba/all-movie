#include "../../lib/home/surface.h"
// Layers in metres. Camera looks along negative Z.
V orbit(V){return {};}
const int VARNISH=25, LINEN=26, PLASTER=27;
const M creamWall(0xf1dcca,PLASTER),jade(0x49706b,PLASTER),walnut(0x875034,WOOD),ebony(0x492922,WOOD),gilt(0xe3ac54,METAL),ruby(0xc31e24,LINEN),ivory(0xffedcb,LINEN);
#include "shapes.h"
#include "finish.h"
void surfaces(int &k,V&c,V&n,V p){
 if(k==ENAMEL||(k>=21&&k<=24)){finishes(k,c,n,p);return;}
 if(k>=32&&k<60){home::surface(k,c,n,p);return;}
 if(k==WOOL||k==SATIN){
  float grain=N(p.x*813+p.z*512,p.y*822);
  float thread=.5f+.5f*cosf(3480*(p.x-.57f*p.y+.32f*p.z));
  c=c*(.83f+.24f*grain+.105f*thread);
  if(k==SATIN)c=c*(.84f+.56f*abs(n.y)+.37f*abs(n.x));
  k=PLAIN;
 }else if(k==SKIN){
  c=c*(.963f+.075f*N(p.x*720+p.z*428,p.y*858));k=PLAIN;
 }else if(k==FIBRE){
  c=c*(.65f+.19f*N(p.x*557+p.y*125,p.z*128+p.y*103)+.04f*N(p.z*410,p.y*576));
  k=PLAIN;
 }else if(k==VARNISH){
  float g=fb(p.x*.97f,p.z*47+N(p.x*.28,p.z*3)*3,5);
  c=c*(.46+1.1*g);n=(n+V(0,0,.032*(g-.5))).unit();k=METAL;
 }else if(k==LINEN){
  c=c*(.81+.26*N(p.x*570+p.z*210,p.y*652)+.086*cosf((p.x+p.z)*1980));k=PLAIN;
 }else if(k==PLASTER){
  c=c*(.83+.29*fb(p.x*3+p.z,p.y*3)+.065*N(p.x*219,p.y*350));k=PLAIN;
 }
}
void trim(V p,float w,float h,float r,M m){
 for(int s:{-1,1}){
  box(p+X*(s*w*.5),V(r,h+r,r),m);
  box(p+Y*(s*h*.5),V(w,r,r),m);
 }
}
void leafBranch(V base,float a,float len,float height){
 V u=disk(a),v=u.cross(Y);
 auto pt=[&](float t){return base+u*(len*t)+Y*(height*t*(1.68-.68*t));};
 for(int i=0;i<31;i++){
  float f=i/31.f;
  pipe(pt(f),pt(f+.032),.004*(1-.8*f),0x56571d,6);
  if(i<8)continue;
  float k=sin((f-.25)*PI*1.33)*R(.75,1.13);
  for(float side:{-1.f,1.f}){
   V p=pt(f),q=p+(u*.13+v*(.22*side))*k+Y*R(-.06,.075);
   V r=q+u*.076+v*(.092*side)-Y*R(.06,.14);
   M l=M(0x598033,LEAF).scale(R(.39,1.1));
   quad(p,q-u*.023,r,q+u*.023,l);
  }
 }
}

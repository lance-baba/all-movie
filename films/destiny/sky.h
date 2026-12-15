#include "model.h"
#include "light.h"
#include <cassert>
#include <cstring>
int cut;float t,u,span,tilt;
float go(float a,float b){return smooth(sat((t-a)/(b-a)));}
float sq(float v){return v*v;}
float fract(float v){return v-floorf(v);}
const V warm(1,.57,.24),ice(.32,.7,1);
constexpr int NMAP=2048;
float noiseMap[NMAP][NMAP],clouds[NMAP][NMAP];
float read(float a[NMAP][NMAP],float x,float y){
 int i=floorf(x),j=floorf(y);x-=i;y-=j;
 i&=2047;j&=2047;int k=(i+1)&2047,l=(j+1)&2047;
 return mix(mix(a[j][i],a[j][k],x),mix(a[l][i],a[l][k],x),y);
}
float ftex(float x,float y){return read(noiseMap,x,y);}
void bake(){
 #pragma omp parallel for
 for(int y=0;y<2048;y++)for(int x=0;x<2048;x++){
  float a=fb(x*.0042f+43,y*.0042f,8);
  noiseMap[y][x]=a;
  clouds[y][x]=fb(x*.011+2*a,y*.022-1.6*a,7);
 }
}
V night(float x,float y){
 float w=ftex(x*1194+790,930+603*y);
 float h=expf(-sq(2.9*(x-.55*y-.13)))*sat((w-.23)*2);
 V c=V(.00068,.0014,.0035)+V(.011,.023,.042)*(w*w+h*h*.84);
 float xx=x*129,yy=y*129;int i=floorf(xx),j=floorf(yy);
 float z=hash2(i,j);
 if(z>.901){
  float d=sq(fract(xx)-(.2+.6*hash2(j,3*i)))+sq(fract(yy)-(.2+.6*hash2(j,i)));
  c=c+mix(ice,warm,hash2(i,21*j))*(.008*expf(-d*86)/(.003+1-z));
 }
 return c;
}
V earth(V c,float x,float y,float a,float b,float r,float rot){
 float xi=(x-a)/r,eta=(y-b)/r,q=xi*xi+eta*eta;
 float halo=expf(-abs(q-1)*27);
 if(q>1.0)return c+V(.043,.36,1.45)*halo*(.4+sat(.3-xi+eta));
 float z=sqrtf(1-q),d=-.78*xi+.46*eta+.22*z;
 float X0=956+470*(atan2f(xi,z)+.32*sinf(rot)),Y0=970-692*eta+50*xi;
 float land=ftex(X0,Y0)+.12*ftex(X0*2.3,Y0*2.3)-.56;
 float cloud=read(clouds,X0+255+2*t,Y0+1.72*t);
 float swirl=read(clouds,X0+38*cloud+257+2*t,Y0+18*cloud+1.72*t);
 V ground=land>0?mix(V(.054,.117,.078),V(.47,.29,.17),sat(1-land*4-cloud*.67)):V(.008,.072,.168)+V(.05,.25,.26)*expf(land*70);
 ground=ground+V(.6,.78,.81)*sat((abs(eta)-.81+cloud*.11)*12);
 V col=mix(ground,V(.88,.916,.93),smooth(sat((swirl-.483)*4.1)));
 float glow=powf(sat(1-z),2.6);
 col=(col+V(.018,.094,.24)*(.42+glow*2))*(.009+sat((d+.067)*2)*(.31+.93*sat(d)));
 return col+V(.09,.35,1.17)*((.076+.97*sat(.41+d))*(.61*halo+glow));
}
V ocean(float x,float y,float sx,float sy,float time){
 float h=y;float ax=x-sx;
 float dist=sqrtf(ax*ax+sq(h-sy));
 V horizon=mix(V(.42,.53,.59),V(1.32,.566,.214),expf(-abs(ax)*2.5));
 V sky=mix(horizon,V(.018,.074,.144),sat(h*1.18+.076));
 float sun=expf(-dist*8);
 if(h>0){
  float U=1010+x*462/(h+.58)+time*1.7,V0=250+157/(h+.165);
  float a=read(clouds,U,V0);
  float a2=read(clouds,U+1,V0-7);
  float fog=smooth(sat((a-.398)*4))*sat(h*13);
  V layer=mix(V(.057,.099,.14),V(.31,.263,.223)+warm*sun,sat(.54+3*(a2-a)));
  sky=mix(sky,layer,fog*.83);
  sky=sky+warm*((sun*.97+5*expf(-dist*38)+14*smooth(sat((.038-dist)*390)))*(1-.89*fog));
  return sky;
 }
 float v=.033-h;
 float a=210*x/v+8*time+15*sin(28*x+1.6*time),b=122/v+17*time+5*x+7*sin(x*20+1.48*time)+11*sin(x*7-1.3*time);
 float w=ftex(a*.56,b*1.58);
 float w2=read(clouds,a*.31+43*w,b*.59-16*time);
 float v2=(w-.5)*.48+(w2-.5)*.73+.13*sin(.65*b+17*w+19*w2+7*N(x*34,h*167));
 float spec=sat(v2+.53+.29*(N(x*77/v,34/v+4*time)-.5));
 V base=mix(V(.006,.038,.059),V(.17,.32,.39),sq(spec)*(.89-.58*sat(-h)));
 float gleam=expf(-abs(ax+.11*(w-.5))/(.032+v*.19))*powf(spec,7);
 base=base+V(1,.48,.15)*(gleam*6+sun*spec*.51);
 return mix(horizon,base,sat(-h*86));
}

#define surfaces oldSurface
#include "../parking/surface.h"
#undef surfaces
constexpr int BLANKET=31;
void surfaces(int&k,V&c,V&n,V p){
 if(k!=BLANKET){oldSurface(k,c,n,p);return;}
 float x=p.x+.0018*sin(11*p.z+2*p.x),z=p.z+.002*sin(7*p.x);
 float a=abs(remainderf(x,.194)),b=abs(remainderf(z,.194));
 float stripe=(a<.031)+(b<.031);
 c=mix(rgb(0xffe5ae),rgb(0xba4025),stripe*.5f);
 if(a<.031&&b<.031)c=rgb(0xb23520);
 if((a>.042&&a<.046)||(b>.042&&b<.046))c=rgb(0xb85029);
 // The centre is less strongly dyed, so food stays legible against the gingham.
 float inset=smooth(sat((max(abs(x)/1.1f,abs(z)/.82f)-.655f)*14.f));
 c=mix(c,rgb(0xfad394),.66f*(1-inset));
 float u=abs(remainderf(x+.077,.39)),v=abs(remainderf(z-.041,.39));
 float ripple=.5*sin(2111*z)*sin(2145*x);
 c=c*(.87+.19*N(582*x,585*z)+.082*ripple+.052*fb(x*12,z*11,3));
 if(min(u,v)<.002)c=c*.85;
 n=(n+V(.032*ripple,.0,.021*cos(2160*z))).unit();
 k=PLAIN;
}

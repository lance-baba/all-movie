// Compile separately from the renderer to test the actual material functions.
#include "model.h"
#include <cassert>
V ambient(.38,.54,.78),solar(1,.91,.73),mist(.86,.92,.95),zenith(.09,.23,.38);
bool shadow=false;
bool blocked(V,V,float){return shadow;}
float ease(float a,float b,float t){return smooth(sat((t-a)/(b-a)));}
#include "keratin.h"
int main(){
 using namespace Keratin;
 sun=Y;
 assert(fabs(fresnel(1)-.042)<1e-6 && fresnel(.1)>fresnel(.8));
 assert(ggx(1,1,1,1,.3)>ggx(1,1,1,1,.6));
 assert(ggx(.7,.7,.7,.9,.3)<ggx(.7,.7,.7,.9,.6));
 assert(lobe(X,Y,29)>lobe(Y,Y,29));
 for(int i=0;i<=100;i++){
  V dir=V(i*.01f,.5,.1).unit();
  assert(lobe(X,dir,29)==lobe(-X,dir,29));
  assert(lobe(X,dir,6)>=lobe(X,dir,29));
 }
 reset(100);Keratin::bind(X,.6,50,0,1);
 V ids(103,104,107),base(.02f),c(.05f),q(0);
 auto sample=[&](V d,float u,float v){return plate(base,c,ids,u,v,q,Y,d,1,40);};
 V exposed=sample(-Y,.3,.5);shadow=true;
 assert(exposed.y>sample(-Y,.3,.5).y);shadow=false;
 for(int i=0;i<=100;i++)for(int j=0;j<=100;j++){
  V d=V(.01*i,-.01*j,.001).unit();
  V a=sample(d,.003*i,.005*j);
  assert(isfinite(a.len())&&min({a.x,a.y,a.z})>=0);
 }
 V p=sample(-Y,.2,.4);
 coats[0].rough=.72;
 assert((p-sample(-Y,.2,.4)).len()>.001);
 Face f={q,X,X+Y},g={X+Y,Y,q};
 V d=V(.2,-.91,.25).unit();
 assert((fiber(base,c,Y,d,q,.81,f)-fiber(base,c,Y,d,q,.81,g)).len()<1e-6);
 puts("PASS Fresnel, GGX width, tangent reversal, occlusion, 10201 finite samples, roughness response");
}

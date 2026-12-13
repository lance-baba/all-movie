// Material response in metres, evaluated for both incident and reflected rays.
V climate(V d){
 if(cloudy())return greySky(d);
 float a=sat(sun.dot(d));
 V s=sky(d);
 return s*V(.24,.33,.39)+mix(V(1.073,1.25,1.454),V(.076,.2,.42),remap(-.07,.86,d.y))
  +V(1,.73,.38)*(.106+2.8f*powf(a,6)+19*powf(a,180));
}
struct Finish{V diffuse,normal;float water;};
#include "facets.h"
V roughen(V n,V p,float scale,float power){
 V q=p*scale;
 float a=noise(q);
 V grad=V(noise(q+X*.31f),noise(q+Y*.31f),noise(q+Z*.31f))-a;
 return (n+(grad-n*grad.dot(n))*power).unit();
}
Finish surface(V p,V n,M m){
 V c=m.c;
 if(flags&2)return {c,n,0};
 if(leafMat(m.k)){
  if(m.k==fallen||p.y<1.23f){
   float wax=fbm(p*64,3),freckle=noise(p*328);
   c=c*(.637+.72*wax+.19*(freckle-.5f));
   c=mix(c,V(.071,.034,.008),remap(.626,.744,wax+.117*(freckle-.5f))*.72f);
   n=roughen(n,p,134,.22);
  }
  return {c,n,0};
 }
 if(m.k==lichen)return {m.c*(.46f+noise(p*392)),roughen(n,p,268,.934),0};
 if(m.k==cambium)return woodSkin(p,n,m);
 if(m.k==riser||m.k==pebble||m.k==paving||m.k==loam)return mineral(p,n,m);
 float broad=fbm(p*.87,5),coarse=fbm(p*9,4),dust=noise(p*193);
 float chips=fbm(p*46+V(2),3);
 float absorb=remap(.131,-.014,p.y-.078f*(broad-.5f)-.042f*(chips-.5f));
 float wet=(m.k==paving)?remap(.27,.575,broad+.31*(chips-.5f)):absorb;
 float green=0;
 if(m.k==roots){
  V bark=V(p.x*31,p.y*3.4,p.z*31)+broad*3.51f;
  float ridge=fbm(bark,4);
  c=c*(.398+1.45*remap(.29,.66,ridge));
  green=remap(.49,.684,broad+(coarse-.5)*.5+remap(1.61,.02,p.y)*.15);
  n=roughen(n,bark,1,1.2);
 }else{
  // Downward mineral runs are correlated with breakup at finer scales.
  float trail=fbm(V(p.x*5.6,p.y*.47,p.z*5.6)+coarse*.51,5);
  float stain=remap(.414,.724,.6*broad+.4*trail+(chips-.5)*.33);
  float tide=remap(2.11,.029,p.y+.78*(coarse-.5));
  float moss=.49*broad+.21*trail+.16*coarse+.14*chips+.14*sat(n.y)+.113*tide;
  green=remap(.568,.642,moss+.049*(dust-.5f));
  if(m.k==velvet)green=1;
  float shell=remap(.52,.66,coarse+(chips-.5)*.414);
  c=c*mix(V(1.09,1.064,1.021),V(.255,.263,.224),stain);
  c=mix(c,V(.43,.441,.348),shell*.53);
  c=c*(1-.47*remap(.328,.216,chips+.136*(dust-.5)));
  n=roughen(n,p,9,.39);
 }
 c=mix(c,mix(V(.028,.045,.013),V(.182,.212,.044),sat(1.81f*coarse-.423f)),green);
 c=c*(.725+.26*(coarse-.5)+.816*(chips-.5)+.44*(dust-.5))*(1-.485*wet);
 n=roughen(n,p,74,.53+.57*green);
 return {c,n,wet*(1-green*.85f)};
}
V wave(V p,float t){
 if(flags&2)return Y;
 // Slope from a single height field; filter high frequency bands as
 // the footprint increases at grazing angles.
 float u=p.x,v=p.z;
 float active=remap(.32,.68,N(.84*u,1.21*v));
 float f=remap(17,4,t);
 auto h=[&](float x,float y){
  return N(x*1.73f+y,y*3.38f)*.42f+
         N(x*3.21f-y,y*11.8f)*.186f+
         f*(N(x*7+y*3,y*27)*.08f+N(x*31,y*64)*.027f);
 };
 float g=h(u,v);
 float a=.328f*(.312f+.91f*active);
 float edge=margin(p);
 float lip=remap(.034,.001,edge)*.126f;
 float slope=.87f*remap(.003,.064,edge)+.11f;
 V theta((h(u+.009,v)-g)*a*slope,1,(h(u,v+.009)-g)*a*slope);
 theta.x+=lip*(margin(p+X*.009)-margin(p-X*.009))*52;
 theta.z+=lip*(margin(p+Z*.009)-margin(p-Z*.009))*52;
 for(V center:{V(.58,level,7.542),V(-.611,level,5.093),V(.177,level,-4.88)}){
  V e=p-center;
  float r=e.len();
  if(r<.26f)theta=theta+e.unit()*(.014f*sinf(r*184.f)*remap(.253,.056,r)*remap(.0,.014,r));
 }
 return theta.unit();
}

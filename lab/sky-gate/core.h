#include "model.h"
#include "light.h"
#include <array>
#include <functional>
float ease(float a,float b,float t){return smooth(sat((t-a)/(b-a)));}
float pulse(float a,float w,float t){return expf(-powf((t-a)/w,2));}
const M gold(0xa28356,METAL),bronze(0x785234,METAL),ebony(0x322327,WOOD),jade(0x22616a),vermilion(0x672e21,WOOD),old(0x745039,WOOD),rock(0x615957,ROCK),blacktile(0x263131,SHINGLE),chalk(0xbab3a4,CONCRETE);
M glow(V c){return M(c,LIGHT);}
M ember=glow({7,2.33,.32}),ice=glow({.24,3.71,7});
int durations[]={24,16,20,14,28};
float T,flash;
V rightV,upV,dirV,solar,ambient,mist,zenith;
float density;
#include "look.h"
struct Key{float t;V p;};
using Path=vector<Key>;
V path(const Path& a,float t){
 int j=0;while(j+2<a.size()&&t>a[j+1].t)j++;
 Key p=a[j],q=a[j+1],l=a[max(j-1,0)],r=a[min(j+2,int(a.size())-1)];
 float h=q.t-p.t,u=(t-p.t)/h;
 V m=(q.p-l.p)*(h/(q.t-l.t)),n=(r.p-p.p)*(h/(r.t-p.t));
 return mix(p.p,q.p,smooth(u))+(m*(1-u)-n*u)*(u*(1-u));
}
void camera(V o,V look,float roll,float width){
 eye=o;dirV=(look-o).unit();rightV=dirV.cross(Y).unit();upV=rightV.cross(dirV);
 rightV=rightV*cosf(roll)+upV*sinf(roll);upV=rightV.cross(dirV);fov=width;
}
void curve(V a,V b,V c,V d,float rad,M m,int n=12,float tip=.04){
 V p=a;
 for(int i=1;i<=n;i++){
 float f=float(i)/n,g=1-f;V q=a*g*g*g+b*3*g*g*f+c*3*g*f*f+d*f*f*f;
 pipe(p,q,rad*mix(1.f,tip,(i-1.f)/n),m,5,rad*mix(1.f,tip,f),false);p=q;}
}
V dir(float t){return {cosf(t),sinf(t),0};}
RTCScene actors;RTCDevice dev;
void motion(){
 static Mesh temp;
 if(actors)rtcReleaseScene(actors);
 actors=rtcNewScene(dev);
 rtcSetSceneBuildQuality(actors,RTC_BUILD_QUALITY_LOW);
 auto &s=sets[2];size_t n=s.tri.size();
 if(n){
 auto g=rtcNewGeometry(dev,RTC_GEOMETRY_TYPE_TRIANGLE);
 rtcSetSharedGeometryBuffer(g,RTC_BUFFER_TYPE_VERTEX,0,RTC_FORMAT_FLOAT3,s.tri.data(),0,12,n*3);
 unsigned *idx=(unsigned*)rtcSetNewGeometryBuffer(g,RTC_BUFFER_TYPE_INDEX,0,RTC_FORMAT_UINT3,12,n);
 for(unsigned j=0;j<n*3;j++)idx[j]=j;
 rtcCommitGeometry(g);rtcAttachGeometryByID(actors,g,2);rtcReleaseGeometry(g);}
 rtcCommitScene(actors);
}
V skytable[1025][2049];
void atmosphere(V light,V key,V fill,V fogColor,V blue,float falloff){
 sun=light.unit();solar=key;ambient=fill;mist=fogColor;zenith=blue;density=falloff;
 #pragma omp parallel for
 for(int j=0;j<=1024;j++)for(int i=0;i<=2048;i++){
 float u=i/1024.f-1,v=j/512.f-1;
 V d=V(u,v,-(1-abs(u)-abs(v))).unit();
 float y=d.y,a=sat(d.dot(sun));
 float x=d.x/(abs(y)+.095f)*1.94+33.1,z=d.z/(abs(y)+.095f)*2.54+17;
 float s=fb(x,z,8),w=ease(.41,.67,s)*ease(.0,.125,abs(y)),rim=sat(.55+(s-fb(x+.12,z-.09,6))*5);
 V c=mix(mist,zenith,ease(0,.77,sqrtf(max(0.f,y))));
 if(y<0)c=mist*(.69+.46*s);
 c=mix(c,mist*(.52+.47*rim)+solar*(rim*.29),w);
 if(scene==3)c=c*(.17+1.27*s*s);
 float diskR=scene==1?.99906f:.99957f;
 c=c+solar*(.16*powf(a,9)+.48*powf(a,98)+1.62*powf(a,930)+7*ease(diskR,diskR+.000075,a))*(1-.56*w);
 skytable[j][i]=c;
 }}
V sky2(V d){
 float k=1/(abs(d.x)+abs(d.y)+abs(d.z));
 float x=1024*(1+d.x*k),y=512*(1+d.y*k);
 int i=min(2047,int(x)),j=min(1023,int(y));
 V c=mix(mix(skytable[j][i],skytable[j][i+1],x-i),mix(skytable[j+1][i],skytable[j+1][i+1],x-i),y-j);
 return c*(1+flash*2);
}
#include "air.h"
V fog(V c,V d,float t){return scatter(c,d,t);}
#include "skin.h"
#ifdef BREEZE
#include "silk.h"
#endif
#ifdef JADE
#include "cel.h"
#endif
#ifdef HM08
#include "hm/face.h"
#endif
#ifdef FOREST_FOCUS
thread_local bool distant;
float focusLimit=2.6f;
#endif
bool clayOnly=false;
V raycolor(V o,V d,int secondary=0){
 RTCRayHit r{};r.ray=ray(o,d);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&r);rtcIntersect1(actors,&r);
#ifdef FOREST_FOCUS
 if(!secondary)distant=r.hit.geomID==RTC_INVALID_GEOMETRY_ID||r.ray.tfar>focusLimit;
#endif
 if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID&&clayOnly)return V(.45);if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID)return fog(sky2(d),d,320);
 float t=r.ray.tfar;V p=o+d*t,n=V(r.hit.Ng_x,r.hit.Ng_y,r.hit.Ng_z).unit();
 if(n.dot(d)>0)n=-n;
 M m=sets[r.hit.geomID].mat[r.hit.primID];int k=m.k;V c=m.c;
#ifdef HM08
 if(k==43){c=faceModel().skinTint(r.hit.primID,r.hit.u,r.hit.v,c);n=faceModel().smoothN(r.hit.primID,r.hit.u,r.hit.v);if(n.dot(d)>0)n=-n;k=38;}
#endif
#ifdef BREEZE
#ifdef CHIFFON
 bool textile=k==45&&c.z>c.x;
#endif
 if(k==45){
 n=silkNormal(r.hit.primID,r.hit.u,r.hit.v,n,c);
 if(n.dot(d)>0)n=-n;k=33;}
#endif
 if(clayOnly)return V(.064+.26*sat(n.dot(V(-.4,.72,.56))));
 if(k==LIGHT)return fog(c,d,t*.96f);
 float x=p.x,y=p.y,z=p.z,g=x+n.x*z,h=z+(1-abs(n.y))*y;
 V q=p+n*max(.001f,t*.000024f);
 if(k==WATER){
 float u=x+.14*T,v=z-.24*T;u+=.093*fb(x*3,z*4,4);v+=.16*fb(x*2,z*3,3);
 V w=V((N(u*2,v*3)-.5)*.027,1,(N(u*1.4,v*7)+N(u*4,v*12)-1)*.046).unit();
 V b=d-w*(2*d.dot(w));b.y=abs(b.y);
 V reflection=secondary?sky2(b):raycolor(q,b,1);
 return fog(mix(c,reflection,.34+.53*powf(1-sat(-d.y),3)),d,t);}
 if(k==25){
 return fog(c*(.28+.78*N(3*g,1.8*h+T*12)+.56*N(12*g,h*.17+T)),d,t);}
 if(k==26){
 float s=fb(x*.033+T*.06,z*.033,7);float rim=fb(x*.033+T*.06-.21,z*.033+.15,5);
 return fog(mist*(.18+s*.99)+solar*(.068*s+.48*sat(s-rim+.06f)),d,t*.66);}
 if(k==ROCK||k==WOOD||k==CONCRETE||k==SHINGLE||k==28){
 float r=N(g*51,h*51),a=k==WOOD?13.f:k==ROCK?.34f:1.75f;
 float l=fb(g*a,h*(k==WOOD?.87:1.43),4);
 c=c*(.24+.95*l+.31*r+.19*N(g*9,h*12));
 if(k==ROCK)c=c*(.59+.7*N(g*1.8,h*.21));
 if(k==28){
 float track=pulse(.98,.162,abs(x+.076*sin(z*.45)));c=c*(.53+.69*fb(g*12,h*12,4)+.31*N(g*108,h*108)-.27*track);}
 }
 if(k==35){float stains=fb(x*.57,z*.76,5);c=c*(.228+.93*stains+.37*N(x*33,z*33)+.19*N(x*141,z*141));n=(n+V(.057*(N(x*7,z*9)-.5),0,.069*(N(x*8,z*13)-.5))).unit();}
 if(k==CONCRETE&&scene==0){float r=fb(g*2,y*2,5);c=c*(.58+.5*ease(.1,1.28,y+r-.5))*(.61+.56*r+.18*N(g*108,y*106));if(r>.67)c=c*V(.63,.53,.41);}
 float nl=n.dot(sun);bool leaf=k==LEAF;
 float li=leaf?.26+.54*abs(nl):sat(nl);
 if(li>.001&&t<210&&blocked(leaf?p+sun*.003:q,sun,scene==0?49:240))li=0;
 if(li>0&&t<21){auto rr=ray(q,sun,14);rtcOccluded1(actors,&rr);if(rr.tfar<0)li=0;}
 V amb=ambient*(.58+.42*n.y);
 if(!secondary&&t<115&&r.hit.geomID!=2&&k!=LEAF){
  V u=ortho(n),v=u.cross(n);
  float vis=0;
  for(int i=0;i<6;i++){
   V w=(n*.81+u*cosf(2.4*i)+v*sinf(2.4*i)).unit();
   auto hit=ray(q,w,6);RTCRayHit h{};h.ray=hit;h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
   rtcIntersect1(world,&h);
   if(h.hit.geomID==RTC_INVALID_GEOMETRY_ID)vis+=1;
   else{
    V diffuse=sets[h.hit.geomID].mat[h.hit.primID].c;
    amb=amb+diffuse*solar*(.012*sat(h.hit.Ng_y/(V(h.hit.Ng_x,h.hit.Ng_y,h.hit.Ng_z).len()+.001)));
    vis+=.48*ease(0,6,h.ray.tfar);
   }
  }
  amb=amb*(.17+.83*vis/6);
 }
 if(k==ROCK||k==CONCRETE||k==WOOD||k==METAL||k==SHINGLE){
  float u=x+.46*z,v=y-.73*z;
  float rough=fb(u*3,v*3,4);
  float patina=ease(.41,.76,fb(u*.64,v*.94,5)+.23*(rough-.49));
  if(k==METAL)c=mix(c,V(.062,.086,.069),patina*.77);
  if(k==CONCRETE||k==ROCK)c=c*mix(V(.91,.83,.72),V(.43,.53,.46),patina);
  if(k==WOOD)c=c*(.58+.53*fb(u*26,v*1.8,3));
  float rate=k==ROCK?.34:.09;
  n=(n+V(rough-.51,N(u*16,v*16)-.5,N(u*8,v*8)-.5)*rate).unit();
  li=li>0?sat(n.dot(sun)):0;
 }
 if(!secondary&&t<24&&!leaf&&k!=METAL&&blocked(q,(n+V(-.26,.84,.34)).unit(),.93))amb=amb*.43;
 bool character=r.hit.geomID==2&&t<22;
 if(character||(!secondary&&t<14&&k!=LEAF)){
 float oc=0;
 V axis=ortho(n),bin=n.cross(axis);
 for(int i=0;i<4;i++){
 V b=(n+axis*cosf(i*2.4f)+bin*sinf(i*2.4f)).unit();
 auto test=ray(q,b,character?.23f:.66f);rtcOccluded1(actors,&test);
 if(test.tfar>0&&!character)rtcOccluded1(world,&test);
 if(test.tfar<0)oc+=.194;
 }
 amb=amb*(1-oc);}
 V a=c*(amb+solar*li+V(.6,.88,1.32)*flash);
 #ifdef JADE
 if(!character)
#endif
 if(k==38||k==39||k==41)a=portraitLight(p,n,d,c,amb,li,k,t);
 if(k==37)a=c*(ambient*(.82+.13*n.y)+solar*(.082+.27*li))*(.39+.88*fb(x*.21+z*.18,y*.48,5)+.23*N(x*3+y,z*5));
 if(k==42){
 V m=localHead(p);
 V nCap=cranial.vec(V(m.x*1.36,m.y-.017,m.z).unit());
 float soft=powf(sat(nCap.dot((sun-d).unit())),13);
 float edge=powf(1-sat(-d.dot(nCap)),3);
 float glint=powf(sat(n.dot((sun-d).unit())),17);
 a=c*(amb+solar*(.1+.59*li))+solar*(.029*soft+.067*glint*li)+ambient*edge*.041;}
 if(k==33||k==34){
 float rim=powf(1-sat(-d.dot(n)),3);
 a=a+V(1,.83,.59)*(.082*rim+.14*li*powf(sat(n.dot((sun-d).unit())),12));
 if(k==34){

 float lobe=powf(sat(n.dot((sun-d).unit())),17);
 float band=powf(sat(n.dot((V(-.42,.78,-.47).unit()-d).unit())),9);
 a=c*(amb*.61+solar*li*.55)+solar*li*lobe*.113+ambient*band*.066+
 V(.037,.028,.019)*rim*(.29+.71*li); }}
#ifdef JADE
 // Preserve the indigo dye when crossing hard patches of sunlight.
 if(character&&k==33){
 float wrap=ease(-.41,.82,nl);
 V dye=mix(c,c*V(.68,.84,1.12),ease(.02,.10,c.z-c.x));
#ifdef BREEZE
 float soft=ease(-.48,.86,nl);
 V indigo=mix(dye,dye*V(.55,.78,.99),ease(.018,.09,c.z-c.x));
#ifdef CHIFFON
 if(textile){
#ifdef LOOM
 auto& qv=silkHits[r.hit.primID];
 V fibre=qv[0].warp*(1-r.hit.u-r.hit.v)+qv[1].warp*r.hit.u+qv[2].warp*r.hit.v;
 fibre=(fibre-n*fibre.dot(n)).unit();
 V across=n.cross(fibre);
 auto strip=[&](V L){
 V h=(L-d).unit();float x=h.dot(fibre),y=h.dot(across);
 return sat(n.dot(h))*(expf(-53*x*x-6*y*y)+.22*expf(-9*x*x-48*y*y));};
 V window=V(-.54,.82,-.26).unit();
 float room=sat(.48+.52*n.dot(window)),edge=powf(1-sat(-n.dot(d)),3);
 float sheen=.066*strip(window)+.11*strip(sun)*li+.016*edge;
 a=indigo*V(1.32,1.04,.96)*(ambient*.16+amb*(.28+.79*room)+solar*(.015+.14*li))+
 (V(.39,.61,.73)+indigo*.5)*sheen*(.43+amb.y);

#else
 float facing=sat(-n.dot(d)),edge=powf(1-facing,2);
 V window=V(-.52,.83,-.18).unit();
 float crest=powf(sat(n.dot((window-d).unit())),11);
 float sky=sat(.48+.52*n.dot(window));
 a=indigo*(ambient*.19+amb*(.29+.75*sky)+solar*(.009+.14*li))
 +V(.073,.112,.139)*(.5+amb.y)*(.28*crest+.13*edge+.07*sky);
#endif
 }else
#endif
 a=indigo*(ambient*.49+amb*.51+V(.04)+solar*(.021+.072*soft+.112*li));
#else
 a=dye*(ambient*.52+amb*.48+V(.05)+solar*(.022+.078*wrap+.16*li))
   +V(.033,.043,.057)*powf(1-sat(-n.dot(d)),3);
#endif
 }
 if(character&&(k==38||k==39||k==41||k==42||k==44))a=cel(p,n,d,c,amb,li,k);
#endif
 if(scene==3&&r.hit.geomID==2&&t<12)a=a+c*V(.19,.24,.36);if(k==28){float wet=ease(.39,.66,N(g*1.32,h*.55));a=a+solar*(li*wet*.75*powf(sat(n.dot((sun-d).unit())),84));}
 if(k==METAL){
 V b=d-n*(2*d.dot(n));
 a=a*.71+c*(sky2(b)*(blocked(q,b,15)?.04:.32)+V(.081,.059,.037)+solar*(li*powf(sat(b.dot(sun)),66)*2));}
 if(k==48){
 float edge=powf(1-abs(n.dot(d)),2);
 a=c*(amb*.67+V(.61,.54,.52)*(.49+.51*abs(n.dot(sun)))+solar*(li*.26))+V(.16,.105,.075)*edge;
 }
 if(k==49)a=c*(.55+.39*fb(x*7,z*7,4))+V(.08,.14,.2)*powf(sat(n.dot((sun-d).unit())),45);
 if(scene==3&&k==METAL)a=a+V(.21,.41,.62)*powf(1-sat(-n.dot(d)),3);
 if(k==35)a=a+solar*(li*.34*powf(sat(n.dot((sun-d).unit())),39)*ease(.32,.68,fb(g*.91,h*.64,4)));
 if(k==SHINGLE)a=a+solar*(li*.22*powf(sat(n.dot((sun-d).unit())),15));
 if(scene==1)a=a+V(.002,.052,.096)*expf(-abs(y-1)*.7);
 return fog(a,d,t);
}

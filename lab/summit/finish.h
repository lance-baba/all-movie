#include "../understory/patina.h"
Finish finish(V p,const Hit &h){
 M m=h.mat; V c=m.c;
 int k=m.k;
 V n=(k==GLASS||k==ENAMEL)?h.normal:closeNormal(h);
 if(k<PLATFORM&&k!=ENAMEL)return surface(p,n,m);
 if(flags&2)return {c,n,0};
 float a=fbm(p*1.62,4),b=fbm(p*14.2f,4),g=noise(p*248),t=fbm(p*87,3),w=0;
 float d=t-.5f,f=b-.5f,up=sat(n.y);
 if(k==PLATFORM){
  float soot=fbm(p*V(5,13,1.8),5);
  float aggregate=remap(.615,.76,t+.263f*(g-.5f));
  float pits=remap(.347,.218,t+.237f*(g-.5f));
  float wash=remap(.54,.79,soot+d*.12f+f*.37f);
  float gap=abs(remainderf(p.z+.4f,2.8f)+.0036f*f);
  float joint=remap(.009,.003,gap-.0045f*d);
  float crack=remap(.0039,.0009,abs(fbm(p*1.2,6)-.484f))*remap(.6,.74,soot);
  w=remap(.049,.013,p.y+.015f*f+.012f*d)*remap(-3.592,-1.11,p.x+.63*a);
  c=mix(c,c*.486f,0.67f*wash+.3f*remap(.52,.68,a));
  c=mix(c,rgb(0xb2a991),aggregate*.682f);
  if(abs(p.x+.641f+.005f*d)<.046f && remap(.222,.42,.49f+f*.36f+d+.56f*(g-.52f))>.24f)
    c=mix(c,rgb(0xe4aa31),.861f+.117f*f);
  c=c*(1-.45f*w)*(.87f+f*.47f+d*.51f+.244f*(g-.5f))*(1-.646f*max(max(pits,joint),crack));
  n=roughen(roughen(n,p,29,.23),p,164,.49f+pits*.41f);
 }else if(k==GRIT||k==TURF){
  float tint=fbm(p*4.3f,4);
  c=c*(.54f+.38f*tint+.42f*f+.48f*d+.426f*(g-.5f));
  if(k==TURF)c=mix(c,rgb(0x48541b),remap(.43,.66,a+.45f*f));
  n=roughen(n,p,84,.927f);
  w=.186f;
 }else if(k==WEB||k==OXIDE||k==CROWN||k==PAINTED||k==ROOF){
  float run=fbm(p*V(16,1.7,16)+f*.91,4),pit=.37f*run+.26f*t+.19f*b+.18f*a+.09f*(g-.5f);
  float rust=remap(.46,.62,pit+.08f*remap(.42f,-.013f,p.y));
  if(k==OXIDE)rust*=.69f;
  if(k==CROWN){w=.86;rust*=.137f;}
  else if(k==WEB)rust=.506f+rust*.394f;
  else if(k==PAINTED||k==ROOF)rust=remap(.618f,.72f,pit+.055f*remap(.37,.032,p.y));
  V red=mix(rgb(0x3d271f),rgb(0x824326),remap(.36,.708,b+.47f*d));
  c=mix(c,red,rust)*(.914f+.41f*f+.21f*d+.174f*(g-.5f));
  n=roughen(n,p,133,k==CROWN?.029f:.122f+.626f*rust);
  if(k!=CROWN)w=.202f+up*.255f;
 }else if(k==SLEEPER||k==WOODX||k==WOODZ||k==WOODY||k==CREOSOTE){
  V q=k==WOODX||k==SLEEPER?V(p.x,p.y,p.z):k==WOODZ?V(p.z,p.x,p.y):V(p.y,p.x,p.z);
  V coord=q*V(1.63,23,32)+a*2.3f+.42f*f;
  float grain=fbm(coord,5);
  float knot=remap(.159,.013,abs(fbm(q*V(.47,3,3),3)-.5));
  coord.y+=knot*.35;
  float grain2=fbm(coord*V(1.3,5.2,5.2)+grain*1.52,3);
  float split=remap(.364f,.197f,grain2+.41f*(grain-.5f));
  float bleached=remap(.516,.731,.46f*grain+.54f*a+.217f*d);
  c=mix(c,rgb(0xb39b7e),bleached*.463f);
  c=c*(.398f+.638f*grain+.59f*(grain2-.32f)+.241f*d)*(1-.751f*split);
  w=(k==SLEEPER?.237f:.10f)+.18f*a;
  n=roughen(n,p,79,.14f+.433f*split);
 }else if(k==PLASTER||k==CLAY){
  float runs=fbm(p*V(8,.391,8)+f*.413,4);
  float film=remap(.51,.751,runs*.47f+.53f*a+.28f*d+.19f*f+.084f*remap(.46,.12,p.y));
  c=c*(.907f+.21f*d+.275f*f+.16f*(g-.5f))*(1-.67f*film);
  n=roughen(n,p,62,.383f);
 }else if(k==ENAMEL){c=c*(.924+.2*f+.123*d);w=.27;}
 return {c,n,w};
}

float pow2k(float q){return q*q;}
// Local coordinates are metres. 0 aged, 1 test wipe, 2 washed, 3 sauce.
int state=2;
const int TILE=21,STONE=22,OAK=23,KPAINT=24;
float grime(float x,float y){
 float a=.62+.24*fb(9*x,9*y)+.16*fb(56*x,36*y)+.10*N(560*x,520*y);
 float specks=N(x*244,y*203);
 a+=max(0.f,specks-.82f)*3;
 float v=y-1.245-.038*sin(7*x)-.012*sin(20*x);
 float streak=N(v*775,x*6),grain=N(v*1700,x*11);
 float ends=max(0.f,abs(x+.144f+.012f*sin(v*65))-.161f);
 float edge=abs(v)+.09*ends+.007*N(47*x,91*y);
 float width=.067+.012*sin(13*x)+.006*streak;
 float wipe=sat((width-edge)/.012)*sat((.082-ends+.029*(streak-.5)+.012*grain)/.022);
 wipe*=.81+.14*grain+.05*streak;
 if(x<-.25)wipe*=.83+.17*streak;
 a*=.79+.36*gauss((x+.135)*2.7);
 return state==2?0:sat(a*(.37+.42*gauss((y-.99)/.43))*(1-(state==1?wipe:0)));
}
void finishes(int &k,V &c,V &n,V p){
 float x=p.x,y=p.y,z=p.z;
 if(k==ENAMEL){
  V d=(eye-p).unit(),r=n*(2*d.dot(n))-d;
  float strip=powf(sat(r.dot(V(-.91,.32,.26).unit())),21);
  float rim=powf(1-sat(d.dot(n)),3);
  c=c*(.75+.28*sat(n.y)+.22*N(y*405,x*382+z*211))+V(.68,.56,.42)*(strip+.31*rim);
  k=PLAIN;return;
 }
 if(k==TILE){
  float g=grime(x,y);
  c=c*mix(V(1,1,1),V(.68,.418,.17),g);
  if(state==3&&pow2k((x+.145)/.022)+pow2k((y-1.231)/.031)<1+.3*N(x*120,y*88))c=V(.34,.039,.008);
  n=(n+V(.025*(fb(x*22,y*20)-.5),.028*(fb(y*24,x*27)-.5),0)).unit();
  V reflected=(p-eye).unit(); reflected=reflected-n*(2*reflected.dot(n));
  float shine=powf(sat(reflected.dot(V(-.71,.26,.65).unit())),36);
  c=c+V(.12,.15,.17)*(shine*(1-.82*g));k=PLAIN;
 }else if(k==STONE){
  float f=N(x*332,z*271+y*365);
  c=c*(.88+.18*f-.23*powf(abs(sin(7*x+12*z+fb(x*4,z*6+y)*6)),48)-.28*(f>.925));
  k=PLAIN;
 }else if(k==OAK||k==KPAINT){
  float t=x+z*.8+.011*fb(x*6+z,y*4);
  float f=fb(t*69,2*y+z,5);
  c=c*(1+(f-.5)*(k==OAK?.85:.13)+.03*sin(t*1530));
  k=PLAIN;
 }
}

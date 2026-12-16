float pow2k(float q){return q*q;}
// Local coordinates are metres. 0 aged, 1 test wipe, 2 washed, 3 sauce.
int state=2;
const int TILE=21,STONE=22,OAK=23,KPAINT=24;
float grime(float x,float y){
 float a=.62+.24*fb(9*x,9*y)+.16*fb(56*x,36*y)+.10*N(560*x,520*y);
 float specks=N(x*244,y*203);
 a+=max(0.f,specks-.82f)*3;
 float edge=abs(y-1.245-.038*sin(7*x)-.012*sin(20*x))+.005*N(60*x,110*y);
 float tip=max(0.f,abs(x+.144f)-.177f);
 float stroke=sqrtf(edge*edge+tip*tip);
 float streak=N(y*700-sin(7*x)*26,x*9);
 float wipe=sat((.063-stroke+.006*streak)/.014)*(.91+.09*streak);
 if(x<-.28)wipe*=.72+.28*streak;
 return state==2?0:sat(a*(.37+.42*gauss((y-.99)/.43))*(1-(state==1?wipe:0)));
}
void finishes(int &k,V &c,V &n,V p){
 float x=p.x,y=p.y,z=p.z;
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

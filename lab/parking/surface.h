// Special finishes use free slots 14,16,18,19 and 20. All noise is in world metres.
constexpr int BLOCK=18, TEAK=19, CAST=20, TRUNK=16, GROUND=14;
void surfaces(int&k,V&c,V&n,V p){
 float x=p.x,y=p.y,z=p.z,u=x+.66f*z,v=y+.38f*z;
 if(k==17){ float f=powf(1-sat(n.dot((eye-p).unit())),3); c=c*(.96+.07*N(470*x+110*z,570*y+60*z)) + V(.032,.045,.055)*(.45+f); k=METAL; }else if(k==28||k==29||k==30){float t=N(930*u+80*y,850*v+174*z);c=c*(.69+.46*t+.15*N(175*u+13*z,200*v)); if(k==29)c=c*(.82+.34*N(77*u,120*v+94*z));if(k==30)c=c*(.88+.21*fb(144*u,159*v));k=PLAIN;}else if(k==TEAK){
  bool arm=abs(x)>.912;
  if(arm)swap(x,z);
  float a=!arm&&y>.46?y-.24*z:z+.4*y;
  float h=x+.06*sin(19*a);
  float w=a+.0022*sin(4*x+169*a)+.004*fb(x*3,16*a,3);
  for(int i=0;i<5;i++){
   float dx=x+.61f-i*.319f,dw=w-.18f*sin(i*29.f)-.142f*i;
   float knot=expf(-240*dx*dx-2700*dw*dw);
   w+=.013f*knot;c=c*(1-.22f*knot);
  }
  float grain=N(x*14,w*790),l=fb(h*3,136*w,4),fiber=cosf(887*w+6*l);
  float wear=sat((abs(x)-.84f)*15);
  c=c*(.715+.48*l+.154*grain+.091*fiber);
  float scratch=N(17*x,767*a);
  c=mix(c,V(.455,.311,.184),.18f*wear+.27f*sat((scratch-.84f)*12));
  if(abs(arm?n.z:n.x)>.81)c=c*(.86+.125*cos(1090*sqrtf(a*a+.7*y*y)));
  k=PLAIN;
  n=(n+V(0,.031,.027)*(l+grain-1)).unit();
 }else if(k==BLOCK){
  float grit=N(524*u,523*v+185*z),mineral=fb(x*42+z,y*31+z*38,4);
  float patina=fb(x*1.83,z*2.6,4);
  c=c*(.64+.32*mineral+.22*patina+.18*grit-.27*(grit>.844)+.36*(grit<.099));
  n=(n+V(.064*(grit-.5),0,.052*(mineral-.5))).unit();k=PLAIN;
 }else if(k==CAST){
  V d=(eye-p).unit();
  float sheen=powf(1-sat(n.dot(d)),3);
  c=c*(.88+.16*N(650*u,730*v)+.13*n.y)+V(.046,.059,.06)*(sheen+.18f);
  if(y<.04)c=c*(.68+.32*sat(y*25));k=PLAIN;
 }else if(k==TRUNK){
  u=x+.93*z+.054*sin(17*x-16*z);v=y+.135*z;float a=u+.025*fb(9*u,6*v,3);
  float ridge=fb(a*37,6*v,4),peel=fb(u*6+z*3,7*y+2*x,4);
  float lichen=smooth(sat((peel-.556)*26));
  c=mix(c,V(.392,.304,.199),lichen*.76f);
  c=c*(.43+.75*ridge+.24*N(157*a,29*v)+.22*N(u*530,v*450));
  c=mix(c,c*V(.52,.74,.32),sat(1.5f-y*3.f-2*ridge));k=PLAIN;
  n=(n+V(.21,.024,.11)*(ridge-.5f)).unit();
 }else if(k==GROUND){
  float tuft=fb(2*x,2*z,4);
  c=c*(.48+.85*tuft+.31*N(91*x,91*z));k=PLAIN;
 }else indoorSurface(k,c,n,p);
}

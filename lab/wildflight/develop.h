// Landscape exposure on the V08/09 Embree scene. All radiance stays linear until diffusion.
vector<V> developed,normal,incident;
float suncos(V d){return sat(sun.dot(d));}
#include "clouds.h"
#include "air.h"
V atmosphere(V d){
 float mu=suncos(d),y=max(d.y,0.f);
 float glare=powf(mu,10),halo=powf(mu,240);
 V gold(1,.665,.293),c;
 if(zone==1){
  c=V(.52,.76,.86)*(.52+.48*y)+gold*(.72*glare+2*halo+27*powf(mu,6200));
 }else if(zone==5){
  c=mix(V(1.21,.254,.079),V(.328,.123,.228),remap(-.04,.23,y));
  c=mix(c,V(.012,.023,.101),remap(.136,.483,y));
  c=c+V(1,.31,.073)*(.49f*glare+2.1*halo)+V(1,.85,.423)*34*remap(.99969,.99984,mu);
 }else{
  V zen=zone==2?V(.032,.149,.313):zone==3?V(.052,.184,.387):V(.009,.188,.512);
  c=mix(zone==3?V(.957,.745,.527):V(.828,1.19,1.43),zen,sat(powf(y,.63)*(zone==4?2.51:zone==3?1.85:1.67)));
  c=c+gold*(.56*glare+3.1*halo);
 }
 return c;
}
V fogged(V c,V d,float t){
 if(flags&16)return c;
 float s[]={0,.023f,.000149f,.000962f,.000117f,.000108f};
 V fog[]={V(),{.086,.17,.162},{.186,.316,.462},{.953,.49,.246},{.225,.365,.482},{1.289,.515,.249}};
 float depth=s[zone]*t;
 if(zone==2)depth*=.61f+.92f*remap(3010,1350,eye.y+d.y*t);
 if(zone==3)depth*=.69f+1.1f*remap(88,19,eye.y+d.y*t);
 float m=1-expf(-depth);
 float sunlit=powf(suncos(d),10);
 return mix(c,fog[zone]+V(.95,.599,.27)*(sunlit*(zone==1?.063:zone==5?.64:.27)),m);
}
void terrainBake(){
 int w=gridW,h=gridH;
 developed.resize(points.size());incident.resize(points.size());normal.resize(points.size());
 #pragma omp parallel for schedule(dynamic,16)
 for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
  int k=j*(w+1)+i;
  V p=points[k];
  V a=points[i==w?k:k+1]-points[i?k-1:k],b=points[j==h?k:k+w+1]-points[j?k-w-1:k];
  V n=normal[k]=a.cross(b).unit();
  float slope=n.y,lit=max(0.f,n.dot(sun));
  float pitch=zone==3?.031:zone==4?.09:.21;
  V origin=p+Y*pitch+n*(pitch*.34);
  if(zone!=3&&!(flags&4)&&blocked(origin,sun,25000))lit=0;
  V q=p/stepSize;
  float edge=remap(37,28,abs(q.x))*remap(48,37,q.y)*remap(51,36,-q.z)*remap(31,23,q.z);
  V h1=(!(flags&8)?indirect(p+Y*stepSize)*edge:V());
  float x=p.x,z=p.z,y=p.y;
  float f=fb(x*.106,z*.075,4),m=fb(x*.009,z*.009,4),g=N(x*.3,z*.31);
  V c,fill=V(.183,.303,.474),solar(3.29,2.56,1.81);
  if(zone==2){
   float drift=basin[k]*.245f+.16*(m-.5)-.073*n.x;
   float snow=remap(.45,.606,slope+drift+.15*(f-.5)+.00033*(y-2780));
   V slate=mix(V(.046,.044,.046),V(.228,.203,.181),m*.77)*(.62+.8*f);
   c=mix(slate,V(.926,.95,1)*(.81+.225*m),snow);
   fill=V(.231,.419,.727)*(.44+.59*sat(slope));
   solar=V(3.43,2.84,2.136);
  }else if(zone==3){
   float oxide=fb(x*.016+z*.009,z*.03,4);
   c=mix(V(.441,.135,.048),V(.765,.416,.158),.18+.53*m+.15*oxide);
   fill=V(.065,.161,.41)*(.8+slope*.53)+V(.111,.054,.021)*sat(-n.x*2);
   solar=V(4.76,2.868,1.52);
  }else if(zone==4){
   float forest=remap(.36,.8,slope+f*.66-.24)*remap(1,8,y);
   c=mix(V(.274,.263,.227),mix(V(.013,.039,.018),V(.103,.146,.032),m),forest);
   c=c*(.52+g*.88);solar=V(2.65,2.28,1.968);fill=V(.166,.238,.25);
  }else{
   c=V(.88,.94,1)*(.92+.11*f);
   fill=V(.124,.093,.154)*(.7+slope*.26);
   solar=V(3.95,1.32,.436);
   lit=sqrtf(lit);
  }
  if(flags&2)c=zone==4?V(.06,.17,.034):zone==3?V(.81,.31,.123):V(.53,.536,.57);
  float occ=1;
  if(!(flags&4)){
   int r=5;
   if(i>r&&i<w-r&&j>r&&j<h-r){
    float deps=0;
    for(int l:{-r,r,-(w+1)*r,(w+1)*r})deps+=max(0.f,n.dot((points[k+l]-p).unit()));
    occ=expf(-deps*.743);
   }
  }
  lit*=skyShadow(p);
  incident[k]=c*solar*(lit*(flags&32?.1:1.0));
  developed[k]=c*(fill*occ+h1*(zone==3?.063:.187))+(zone==3?V():incident[k]);
 }
}
struct Shadow{
 static constexpr int W=1120;
 vector<float> data;V a,b;
 void make(){
  a=sun.cross(Y).unit();b=a.cross(sun);data.resize(W*W);
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<W;y++)for(int x=0;x<W;x++){
   V o=sun*57+a*((x-W*.5f)*.022f)+b*((y-W*.5f)*.026f+6);
   Hit h;
   data[y*W+x]=h.find(o,-sun,127)?57-h.t:-1000.f;
  }
 }
 float see(V p)const{
  int x=int(p.dot(a)/.022f+W*.5f),y=int((p.dot(b)-6)/.026f+W*.5f);
  if(x<0||x>=W||y<0||y>=W)return .28;
  return sat((sun.dot(p)-data[y*W+x]+.016f)*29);
 }
} shadow;
V pineFog(V d,float l,int idx){
 if(flags&16)return V();
 float ds=min(l,24.f)/160,amount=0;
 V p=eye+d*(ds*hash2(idx,392)),inc=d*ds;
 float absorb=expf(-ds*.087),tr=1;
 for(int i=0;i<160;i++,p=p+inc,tr*=absorb)amount+=shadow.see(p)*tr;
 return V(1,.625,.242)*(amount*ds*(.012+.251*powf(suncos(d),11)+.63*powf(suncos(d),330)));
}
V moss(Hit&h,V p,V d){
 V n=h.normal,c=h.mat.c;int k=h.mat.k;
 float l=sat(n.dot(sun)),lit=0;
 if(k==LEAF)l=.26+.68*abs(n.dot(sun));
 if(l>0&&!blocked(p+sun*.0025f,sun,76))lit=l;
 if(flags&32)lit=0;
 float ao=flags&4?1.f:(blocked(p+n*.004,(n+ball()).unit(),R(.21,1.85))?.28f:1.f);
 V indirectLight=flags&8?V():indirect(p+n*.24f);
 if(!(flags&2)){
  float x=p.x+p.z*.63;
  if(k==BARK){
   float pat=fb(8*x,p.y*1.36,4),r=fb(x*66,p.y*6,3),g=N(x*235,p.y*55);
   c=c*(.17+pat*r*2.49+g*.24);
   c=mix(c,rgb(0x6c823a),sat((1.8-p.y)*2*(pat-.315f)));
  }else if(k==ROCK){
   float r=fb(p.x*6,p.z*8,4);
   c=mix(c,rgb(0x7c8b2c),sat((r-.39f)*3.3f))*(.44+N(p.x*164,p.z*129)*.91);
  }else c=c*(.73+.48*N(x*83,p.y*7+p.z*61));
 }
 V amb=V(.095,.165,.205)*(.64+.47*sat(n.y));
 V val=c*(amb*ao+indirectLight*.887+V(7.54,4.87,1.92)*lit);
 if(!(flags&1))val=val+V(.486,.346,.126)*(lit*powf(sat(n.dot((sun-d).unit())),29));
 return val;
}
V aero(Hit& h,V p,V d){
 float u=h.u,v=h.v;
 int key=h.face-gridStart;
 int k=key/2+key/(2*gridW),stride=gridW+1;
 int i=k,j=k+1,l=k+stride+1;if(key%2)i=k+stride+1,j=k+stride,l=k;
 auto sample=[&](const vector<V>& data){return data[i]*(1-u-v)+data[j]*u+data[l]*v;};
 V n=sample(normal),c=sample(developed);
 if(zone==3){
  float lit=1;
  if(!(flags&4)){
   V light=(sun+ball()*.00465f).unit();
   if(blocked(p+Y*.016f,light,4000))lit=.0;
  }
  c=c+sample(incident)*lit;
  c=c*(.938+.108*fb(p.x*.018,p.z*.021)+.041*fb(p.x*.025,p.z*.075));
 }
 if(!(flags&2)){
  float x=p.x,z=p.z;
  float grain=N(x*3.4,z*3.22);
  if(zone==3){
   float lee=remap(.035,-.43,n.x);
   float striae=fb(x*.46+z*.12,z*.15,4);
   float amp=remap(188,51,h.t);
   float w=(x*.96-z*.29)*18.6+17*fb(x*.16,z*.35,4)+1.74*sin(z*1.5+x*.69)+7*striae;
   float sand=remap(.31,.81,striae);
   float ripple=sin(w)+.29*sin(2*w+.52);
   c=c*(.88+.173*grain+.105*(sand-.31)+amp*(.023+.093*sand)*ripple*(1-.71*lee));
  }else if(zone==2){
   float seams=fb(x*.027+z*.034,p.y*.091+x*.013,5);
   float gullies=ridge(.123*x+.071*z,.052*p.y-.016*x,5);
   float fracture=remap(.28,.55,seams*.64+gullies*.36);
   float peakSnow=remap(.115,.36,lum(c));
   float stratum=sin(p.y*.432+x*.079+9*seams);
   float ledge=fb(x*.118+z*.09,.269*p.y+.029*x,4);
   float cracks=remap(.62,.23,.72*ledge+.28*gullies);
   float mantle=remap(.59,.92,n.y+.44*(ledge-.5)+.00019*(p.y-2340));
   float frost=remap(1700,3100,p.y);
   V diffuse=mix(V(.041,.038,.042),V(.267,.332,.452),mantle);
   float amount=(.12+.33*cracks)*(1-peakSnow)*(.53+.47*frost);
   c=mix(c,diffuse*(.47+lum(c)*2.9)*(.51+1.23*ledge),amount);
   c=c*(1+(grain-.5)*.31+(gullies-.45)*.74+(.107*stratum+.84*(fracture-.5)+.56*(ledge-.5))*(1-peakSnow*.84));
  }else if(zone==4){
   float m=fb(x*.089+p.y*.04,z*.094-p.y*.035,6);
   float crown=fb(x*.43+p.y*.175,z*.521+p.y*.111,4);
   float fleck=fb(x*2+p.y*.85,z*2.1-p.y,4);
   float plant=remap(.17,.51,n.y+.39f*(m-.5f));
   V foliage=mix(V(.029,.086,.038),V(.223,.358,.056),remap(.22,.86,m));
   V cliff=mix(V(.052,.043,.059),V(.263,.212,.179),fb(x*.32,p.y*.114+z*.21,5));
   c=mix(c,mix(cliff,foliage,plant)*sat(lum(c)*6),.61);
   c=c*(.24+.429*grain+.836*remap(.22,.81,crown)+.36*(fleck-.36f));
  }
  else c=c*(.79+.39*fb(x*.047,z*.043,4));
 }
 if(!(flags&1)){
  V spec=zone==3?V(.48,.305,.169):zone==4?V(.042,.085,.048):V(.341,.29,.297);
  c=c+spec*(powf(sat(n.dot((sun-d).unit())),22)*sat(n.dot(sun))*sat(lum(c)*2.43f));
 }
 return c;
}
#include "lagoon.h"
V incoming(V d,float &dist){
 Hit h;
 if(!h.find(eye,d,38000)){
  dist=15000;
  if(zone==1){
   float back=fb(d.x*13,d.y*14,4);
   return mix(V(.111,.167,.152)*(.65f+back*.62f),atmosphere(d),remap(-.018,.205,d.y+.16f*(back-.6f)));
  }
  return atmosphere(d);
 }
 // Test porous clusters in world space. Follow the same ray into the crown,
 // retaining the correct depth when a gap exposes a different branch or the sea.
 if(zone==4&&h.mat.k==CANOPY&&!(flags&2)){
  float distance=h.t;
  for(int j=0;j<5 && h.mat.k==CANOPY;j++){
   V contact=eye+d*distance;
   float density=fbm(contact*2.18,4);
   if(density>.48f+.19f*(noise(contact*.59f)-.5f))break;
   Hit next;
   if(!next.find(contact+d*.011,d,38000))break;
   h=next;distance+=h.t+.011;
  }
  h.t=distance;
 }
 dist=h.t;
 V p=eye+d*dist;
 if(h.face<(unsigned)personEnd){
  V c=shade(eye,d);
  if(!(flags&1))c=c+V(.07,.062,.046)*powf(1-sat(-h.normal.dot(d)),2);
  float r=1-abs(h.normal.dot(d));
  c=c+V(1,.52,.23)*(.56*powf(r,3)*sat(h.normal.dot(sun)+.5f)*suncos(d));
  c=c+h.mat.c*(zone==1?.112:zone==5?.052:.092);
  return fogged(c,d,h.t);
 }
 V c;
 if(zone==1)c=moss(h,p,d);
 else if(h.mat.k==WATER)c=lagoon(p,d);
 else if(h.face>=(unsigned)woodStart)c=leaves(h,p,d);else c=aero(h,p,d);
 return fogged(c,d,dist);
}
void expose(int W,int S,const char *file){
 int H=W/2;if(zone==1)shadow.make();else terrainBake();if(zone==5)cloud.bake();
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float scale=tanf(fov*PI/360);
 vector<V> linear(W*H);
 vector<unsigned char> pixels(W*H*3);
 float ev[]={0,.989,.578,.666,.687,.61};
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int ix=j*W+i;
  V c;float z=0;
  for(int k=0;k<S;k++)for(int h=0;h<S;h++){
   seed=((1+ix)*3173197103u)^((k*S+h+1)*2647529111u); R();R();
   float u=.5-(j+(h+R())/S)/H,v=1-2*(i+(k+R())/S)/W,depth;
   V d=(f+(a*u+b*v)*scale).unit();
   c=c+clampV(incoming(d,depth),0,16);
   z+=min(zone==1?30.f:15000.f,depth);
  }
  float u=.5-(j+.5f)/H,v=1-2*(i+.5f)/W;
  V d=(f+(a*u+b*v)*scale).unit();
  V air=zone==1?pineFog(d,z/(S*S),ix):V();
  V src=c/(S*S)+air;if(zone==5)src=cloud.through(d,src,z/(S*S),ix);else if(zone!=1)src=skyLayer(src,d,z/(S*S),ix);
  linear[ix]=src*(ev[zone]*(1-.301f*(u*u+v*v)));
 }
 scatter(linear,W,H);
 #pragma omp parallel for
 for(int i=0;i<W*H;i++){
  V c=linear[i];c=mix(V(lum(c)),c,.888f);c=V(film(c.x),film(c.y),film(c.z));c=mix(V(lum(c)),c,1.04f);
  seed=(1+i)*2816233471u;float grain=(R()+R()-1)*2;
  int k=i*3;for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(255*powf(sat(v),.4545f)+grain+.5f),0,255);
 }
 auto out=fopen(file,"wb");fprintf(out,"P6\n%d %d\n255\n",W,H);fwrite(pixels.data(),1,pixels.size(),out);fclose(out);
}

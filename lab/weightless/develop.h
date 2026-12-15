// Landscape exposure on the V08/09 Embree scene. All radiance stays linear until diffusion.
vector<V> developed,normal;
float suncos(V d){return sat(sun.dot(d));}
#include "clouds.h"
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
  V zen=zone==2?V(.032,.149,.313):zone==3?V(.044,.124,.182):V(.009,.188,.512);
  c=mix(zone==3?V(.736,.517,.37):V(.828,1.19,1.43),zen,sat(powf(y,.63)*(zone==4?2.51:zone==3?1.85:1.67)));
  c=c+gold*(.56*glare+3.1*halo);
 }
 if(zone!=1&&y>.005){
  float a=d.x/(y+.042),b=d.z/(y+.042);
  float f=fb(a*2.71+27,b*1.35+4,7);
  float t=remap(zone==4?.43:zone==2?.649:zone==3?.738:.519,.78,f)*remap(0,.044,y)*remap(.81,.3,y);
  c=mix(c,zone==5?V(1.65,.515,.19):V(2.43,2.51,2.73),t*(zone==3?.11:.71));
 }
 return c;
}
V fogged(V c,V d,float t){
 if(flags&16)return c;
 float s[]={0,.023f,.000161f,.001045f,.000379f,.000108f};
 V fog[]={V(),{.086,.17,.162},{.142,.257,.402},{.971,.402,.155},{.201,.505,.762},{1.289,.515,.249}};
 float m=1-expf(-s[zone]*t);
 float sunlit=powf(suncos(d),10);
 return mix(c,fog[zone]+V(.95,.599,.27)*(sunlit*(zone==1?.063:zone==5?.64:.27)),m);
}
void terrainBake(){
 int w=gridW,h=gridH;
 developed.resize(points.size());normal.resize(points.size());
 #pragma omp parallel for schedule(dynamic,16)
 for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
  int k=j*(w+1)+i;
  V p=points[k];
  V a=points[i==w?k:k+1]-points[i?k-1:k],b=points[j==h?k:k+w+1]-points[j?k-w-1:k];
  V n=normal[k]=a.cross(b).unit();
  float slope=n.y,lit=max(0.f,n.dot(sun));
  float pitch=zone==3?.096:zone==4?.09:.35;
  V origin=p+Y*pitch+n*(pitch*.34);
  if(!(flags&4)&&blocked(origin,sun,25000))lit=0;
  V q=p/stepSize;
  float edge=remap(37,28,abs(q.x))*remap(48,37,q.y)*remap(51,36,-q.z)*remap(31,23,q.z);
  V h1=(!(flags&8)?indirect(p+Y*stepSize)*edge:V());
  float x=p.x,z=p.z,y=p.y;
  float f=fb(x*.106,z*.075,4),m=fb(x*.009,z*.009,4),g=N(x*.3,z*.31);
  V c,fill=V(.183,.303,.474),solar(3.29,2.56,1.81);
  if(zone==2){
   float snow=remap(.702,.822,slope+(f-.5)*.24+.113*(g-.5)+.000158f*(y-2320));
   V slate=V(.056,.053,.059)*(.39+f*1.31);
   c=mix(slate,V(.87,.931,.988)*(.81+.225*m),snow);
   fill=V(.067,.159,.33)*(.37+.62f*sat(slope));
   solar=V(2.61,1.85,1.26);
  }else if(zone==3){
   c=mix(V(.594,.117,.028),V(.994,.39,.094),m);
   fill=V(.085,.11,.253)*(.37+slope*.67);
   solar=V(4.69,2.571,1.19);
  }else if(zone==4){
   float forest=remap(.19,.61,slope+f*.76-.39);
   c=mix(V(.195,.144,.098),mix(V(.007,.038,.023),V(.115,.236,.015),sat(f*1.33-.124)),forest);
   c=c*(.42+g*1.22);solar=V(2.641,2.39,1.902);fill=V(.134,.266,.422);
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
  developed[k]=c*(fill*occ+solar*(lit*(flags&32?.1:1.0))+h1*(zone==3?.098:.237));
 }
 if(zone==3){
  // Sand scatters light between grains. Integrate over adjacent patches in world space.
  for(int t=0;t<2;t++){
   vector<V> c=developed;
   for(int j=1;j<h;j++)for(int i=1;i<w;i++){
    int k=j*(w+1)+i;
    developed[k]=c[k]*.48+(c[k-1]+c[k+1]+c[k-w-1]+c[k+w+1])*.13;
   }
  }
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
 if(!(flags&2)){
  float x=p.x,z=p.z;
  float grain=N(x*3.4,z*3.22);
  if(zone==3){
   float ridge=sin(4*x+18*z+4*fb(x*.453,z*.67,3));
   float dust=fb(x*.64,z*2.6,5);
   c=c*(.79+.23*grain+.19*dust+.166*ridge*expf(-h.t*.004));
  }else if(zone==2){
   float g=fb(x*.673+z*.13+p.y*.118,p.y*.26-z*.33,4);
   float block=remap(.28,.59,g);
   float stratum=fb((x+.39*z)*.039f,p.y*.077f-z*.021,6);
   float snow=remap(.53,.69,n.y+.54*(stratum-.5f)+.24*(g-.5f)+.00016*(p.y-2450));
   V basalt=V(.116,.107,.116)*(.32+stratum*1.28f);
   float light=sat(lum(c)*2.85f);
   c=mix(c,basalt*(.35f+1.16f*light),(.48f+.33f*block)*(1-snow));
   c=c*(1+(g-.5)*1.18+(grain-.5)*.34+(.55-block)*.254*remap(.88,.55,n.y));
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
V lagoon(V p,V d){
 float x=p.x,z=p.z;
 float reefs=fb(x*.026,z*.023),fine=fb(x*.23,z*.27,4);
 float sand=remap(.43,.77,.5*reefs+.31*fine+.19*N(x*.01,z*.01));
 float band=fb(x*.0036,z*.0035);
 V c=mix(V(.001,.048,.103),V(.003,.546,.53),remap(.31,.61,band));
 c=mix(c,V(.15,1.184,.861),sand*.89+.14*sat(band));
 c=c*(.45f+.74f*remap(.24,.68,reefs+fine*.11));
 float edge=0,grainSea=N(x*1.17,z*1.17);
 if(abs(x)<1700&&z>-5500){
  Hit floor;
  float dep=floor.find(p-Y*.001,-Y,16.f)?floor.t:16;
  float shore=1000;
  for(auto island:{V(-300,185,-470),V(-148,122,-686),V(375,310,-1198),V(-405,335,-1648),V(42,150,-1853),V(-10,68,-846),V(221,102,-459),V(350,800,-3980)}){
   float r=sqrtf(sq(x-island.x)+sq((z-island.z)*.75));
   shore=min<float>(shore,r-1.194f*island.y+49-(island.y*.63f+46)*(fb(x*.00684,z*.00684)-.5));
  }
  dep=mix(.24f*max(.0f,shore),dep,.31f);
  dep+=2.7f*(fine-.54f)+1.54f*(N(x*.39,z*.38)-.5);
  edge=remap(10,.0,dep);
  c=mix(c,V(.062,.827,.765),edge);
  c=mix(c,V(.976,1.05,.795),remap(1.04,.032,dep+fine*.59)*remap(.29,.79,reefs+.15f*fine));
  c=mix(c,V(.83,1.69,1.71),remap(.91,.03,abs(dep-1.05f+.24f*sin(x*.27+z*.193)))*fine*(.27f+.86f*grainSea));
 }
 if(!(flags&4)&&blocked(p+Y*.018,sun,7000))c=c*.312;
 if(!(flags&1)){
  float a=ripple(x,z);
  V n=V((ripple(x+.02,z)-a)*.62,1,(ripple(x,z+.02)-a)*.66).unit();
  V r=d-n*(2*n.dot(d));
  float f=.04+.78*powf(1-sat(-n.dot(d)),5);
  V ref=V(.78,1.1,1.51);Hit hh;
  if(hh.find(p+Y*.034,r,4400)&&hh.mat.k!=WATER&&hh.face>=personEnd)ref=V(.052,.132,.085);
  c=mix(c,ref,f)+V(6.2,5.1,3.8)*powf(sat(r.dot(sun)),1200);
 }
 return c;
}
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
 else c=aero(h,p,d);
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
   z+=min(zone==5?14000.f:30.f,depth);
  }
  float u=.5-(j+.5f)/H,v=1-2*(i+.5f)/W;
  V d=(f+(a*u+b*v)*scale).unit();
  V air=zone==1?pineFog(d,z/(S*S),ix):V();
  V src=c/(S*S)+air;if(zone==5)src=cloud.through(d,src,z/(S*S),ix);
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

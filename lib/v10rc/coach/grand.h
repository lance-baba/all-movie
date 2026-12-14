#include "measure.h"
// All dimensions in metres. Coachwork faces share analytic tangents across tessellation.
constexpr int LAC=48,NICKEL=49,RUB=50,WIN=51,FLUTE=52,GLAZE=53,TAR=54,STUCCO=55,BOARD=56,BRASS=57,PLASTIC=58,LEATHER=59;
M enamel,seal(0x141414,RUB),tread(0x282625,RUB),nick(0xcac6be,NICKEL),alu(0x777873,NICKEL),smoke(0x89a5a0,WIN),voids(0x100f0d),cabin(0x673926,LEATHER);
vector<array<V,3>> smoothFaces;
template<class T>void skin(int nx,int ny,M m,T fn){
 vector<V> last(nx+1),nl(nx+1);
 for(int j=0;j<=ny;j++){
  V left,nleft,prev,np;
  for(int i=0;i<=nx;i++){
   float u=i/float(nx),v=j/float(ny);
   V p=fn(u,v),n=F.vec((fn(u+.0007f,v)-fn(u-.0007f,v)).cross(fn(u,v+.0007f)-fn(u,v-.0007f))).unit();
   if(i&&j){
    int num=sets[0].tri.size();quad(prev,last[i],p,left,m);
    smoothFaces.resize(num+2);
    smoothFaces[num]={np,nl[i],n};smoothFaces[num+1]={n,nleft,np};
   }
   prev=last[i];np=nl[i];last[i]=left=p;nl[i]=nleft=n;
  }
 }
}
template<class T>void cord(int count,float r,M m,T fn){
 V p=fn(0.f);
 for(int i=1;i<=count;i++){V q=fn(i/float(count));pipe(p,q,r,m,8,r,false);p=q;}
}
float nose(float x){return .079f-.152f*x*x-.119f*powf(abs(x),10);}
float ch(float z){return .829f+.094f*sinf(-z*1.27f)+.062f*remap(-2.7,-3.66,z)-.059f*powf(sat(-z/4.36),8);}
float span(float z){return .842f+.039f*cosf((z+.84f)*2.59f)-.069f*powf(sat(1+z/2.18f),9)-.056f*powf(sat(-z/4.36f),10);}
float shoulder(float x,float z){
 return ch(z)+.038f*(1-x*x)+.071f*expf(-sq((abs(x)-.77f)*6))*(.83f+.27f*cosf(2.45f*(z+.79f)))-.117f*powf(abs(x),12)-.045f*powf(sat(1+z/.25f),3);
}
V bonnet(float u,float v){
 float x=2*u-1,z=mix(nose(x),-4.36f+.153f*x*x,v);
 return V(x*span(z),shoulder(x,z),z);
}
float sill(float z){
 float dz=min(abs(z+.875f),abs(z+3.417f));
 return .168f+.167f*remap(.382,.347,dz)+sqrtf(max(0.f,.352f*.352f-dz*dz));
}
V wing(int s,float u,float v){
 V p=bonnet(s>0?1:0,u);
 float base=sill(p.z),y=mix(p.y,base,v);
 float dx=p.y-y;
 return V(p.x+s*(.024f*(1-expf(-dx*25))-.051f*sq(dx)-.048f*remap(.35,.16,y)+.006f*expf(-sq((y-.605f)/.019f))),y,p.z);
}
void polish(V center,V scale,M mat){
 skin(64,26,mat,[&](float u,float v){
  float a=PI*(v-.5);
  return center+(disk(TAU*u)*cosf(a)+Y*sinf(a))*scale;
 });
}
void rolling(int s,float z){
 V a(s*.75,.318,z);
 auto turn=[&](float x,float r,float t){return a+X*(s*x)+(Y*cosf(t)+Z*sinf(t))*r;};
 skin(80,22,tread,[&](float u,float v){
  float a=v*PI-.5*PI;
  return turn(.108f*sinf(a),.206f+.112f*powf(abs(cosf(a)),.39f),u*TAU);
 });
 pipe(a-X*.098,a+X*.098,.207,seal,56);
 for(float r:{.227f,.239f,.264f})ring(a+X*(s*.106),Y,Z,r,.0025,tread,64);
 for(int i=0;i<80;i++){
  float t=i*TAU/80;
  V v=Y*cosf(t)+Z*sinf(t);
  pipe(a+X*(s*.101)+v*.237,a+X*(s*.104)+v*.265,.0024,seal,5);
 }
 for(int i=0;i<64;i++){
  float t=TAU*i/64;
  pipe(turn(.058,.309,t),turn(.088,.282,t+.024),.004,seal,6);
 }
 V o=a+X*(s*.104);
 pipe(o,o+X*(s*.004),.209,M(0x746e63,NICKEL),64);ring(o,Y,Z,.207,.009,nick,64);
 for(int i=0;i<12;i++){
  float t=i*TAU/12;V v=Y*cosf(t)+Z*sinf(t);
  pipe(o+v*.165,o+v*.165+X*(s*.009),.022,voids,16);
  ring(o+v*.165+X*(s*.009),v,v.cross(X),.023,.002,alu,14);
 }
 polish(o,{.038,.102,.102},nick);
 for(int j=0;j<5;j++){
  V d=Y*cosf(TAU*j/5)+Z*sinf(TAU*j/5);
  pipe(o+d*.116,o+d*.116+X*(s*.013),.016,seal,20);
  pipe(o+d*.116+X*(s*.013),o+d*.116+X*(s*.025),.011,nick,6);
 }
 pipe(o+X*(s*.038),o+X*(s*.041),.032,seal,32);
 ring(o+X*(s*.042),Y,Z,.032,.002,nick);
}
void lampUnit(V a,int s,float r,bool primary){
 Frame prior=place(a,V(1,0,-s*.145).unit(),Y,V(s*.145,0,1).unit());
 pipe(-Z*.064,-Z*.051,r+.017,seal,60);
 ring(Z*.002,X,Y,r+.007,.014,seal,64);
 skin(112,16,nick,[&](float u,float v){
  float x=TAU*u,a=v*TAU;
  return (X*cosf(x)+Y*sinf(x))*(r+.009f+.009f*cosf(a))+Z*(.014+.009*sinf(a));
 });ring(Z*.023,X,Y,r,.003,alu,88);
 // Concave silver reflector, visible filament cap, curved ribbed lens.
 skin(64,20,nick,[&](float u,float v){return (X*cosf(u*TAU)+Y*sinf(u*TAU))*(r*v)+Z*(.021f+.035f*(sq(v)-1));});
 oval(Z*.004,{.012,.012,.013},setID==2&&primary?M(V(19.2,10.3,3.7),LIGHT):alu,18);
 pipe({0,-.062,-.015},{0,0,-.01},.003,alu);
 skin(72,16,M(0xbfb7a5,FLUTE),[&](float u,float v){return (X*cosf(u*TAU)+Y*sinf(u*TAU))*(r*v)+Z*(.023f+.021f*(1-v*v));});
 for(int j=-11;j<=11;j++){
  float dx=j*.082f,h=sqrtf(1-dx*dx);
  cord(9,.00036,alu,[&](float u){
   float y=(2*u-1)*h;
   return V(r*dx,r*y,.023f+.021f*(1-dx*dx-y*y));
  });
 }
 for(int j=0;j<3;j++){
  float t=j*TAU/3;
  oval((X*cosf(t)+Y*sinf(t))*(r+.008)+Z*.023,{.004,.004,.003},iron,8);
 }
 F=prior;
}
void cabinGlass(){
 auto front=[](float u,float v){
  float x=u*2-1;
  return V(x*(.727-.111*v),.961+.409*v-.041*x*x+.022*sin(PI*v),-1.368-.536*v-.182*x*x+.052*sin(PI*v));
 };
 auto roof=[](float u,float v){
  float x=2*u-1;
  return V(x*(.622+.025*sin(PI*v)),1.381-.043*x*x+.027*sin(PI*v)-.043*v*v,-1.902-1.094*v-.178*x*x*(1-2*v));
 };
 skin(54,26,smoke,front);skin(42,24,enamel,roof);
 skin(40,12,smoke,[&](float u,float v){return mix(roof(u,1),V((2*u-1)*.744,.911,-3.662+.116*sq(u*2-1)),v);});
 for(int i=0;i<2;i++){
  cord(48,.021,seal,[&](float u){return front(u,i);});
  cord(48,.007,nick,[&](float u){return front(u,i)+Z*.019;});
  cord(52,.011,nick,[&](float v){return roof(i,v);});
  cord(32,.036,enamel,[&](float v){return front(i,v);});
  cord(24,.006,nick,[&](float v){return front(i,v)+Z*.036;});
  // Stainless wiper arm, spindle and rubber blade parked against windshield.
  float x=.073f+i*.465f;
  V p=front(x+.077,.002)+Z*.043,q=front(x+.2,.104)+Z*.027;
  pipe(p,p+Y*.026,.012,seal,12);beam(p+Y*.024,q,.011,.009,alu);
  cord(20,.006,seal,[&](float u){return front(x+.369*u,.07+.045*u)+Z*.016;});
  cord(16,.004,alu,[&](float u){return front(x+.021+.327*u,.073+.037*u)+Z*.022;});
  int s=i*2-1;
  V a=front(i,0),b=front(i,1),c=roof(i,1),d(s*.755,.925,-3.29);
  quad(a,b,c,d,smoke);
  quad(a,d,{s*.799f,.75,-3.37},{s*.82f,.762,-1.49},enamel);
  beam(a,d,.024,.026,nick);
  auto shoulderLine=[&](float u){
   float z=mix(a.z,d.z,u);
   float v=(nose(1)-z)/(nose(1)+4.207f);
   return wing(s,v,.023);
  };
  skin(42,10,enamel,[&](float u,float v){
   V mid=mix(a,d,u);
   return mix(mid,shoulderLine(u),v)+Y*(.012*sinf(v*PI));
  });
  beam(a,b,.046,.053,seal);beam(a+X*(s*.026),b+X*(s*.029),.011,.019,nick);
  V pillar(s*.744,.923,-3.555);
  tri(roof(i,1),pillar,d,enamel);
  tri(pillar,d,shoulderLine(1),enamel);
  V tail=V(s*.765,.926,-3.641);
  V node=c-X*(s*.101);
  quad(node,c,d,tail,enamel);quad(node,c,tail,pillar,enamel);
  beam(c,d,.022,.032,nick);
  beam(c,tail,.035,.027,enamel);
  pipe(c,b,.011,nick);
  for(int k=0;k<6;k++){
   float t=k/6.f;
   V x=mix(d,tail,t);
   beam(x,x+Y*.013-Z*.012,.012,.009,nick);
  }
  quad(d,tail,{s*.767f,.802,-3.737},shoulderLine(1),enamel);
  if(i==0)cord(32,.013,seal,[&](float u){return front(u,0)-Y*.009;});
  beam(mix(a,d,.634f),mix(b,c,.701f),.049,.077,seal);
  beam(mix(a,d,.155f),mix(b,c,.042f),.011,.025,nick);
  V seat(s*.378,.868,-2.44);
  oval(seat,{.293,.388,.113},cabin,22);
  oval(seat+Y*.309,{.151,.087,.096},cabin,20);
  for(int k=-5;k<=5;k++)pipe(seat+V(k*.043,-.09,.099),seat+V(k*.043,.206,.074),.009,cabin);
  V o(s*.979,1.001,-1.837);
  beam({s*.828f,.88,-1.87},o,.031,.035,nick);
  polish(o,{.103,.064,.051},nick);
  polish(o-Z*.041,{.088,.05,.016},smoke);
 }
 box({0,.777,-1.76},{1.51,.257,.649},seal);
 ring({-.389,.987,-1.978},X,V(0,.91,.41),.19,.014,seal);
 pipe({0,1.329,-2.016},{0,1.225,-1.917},.008,alu);
 oval({0,1.225,-1.917},{.123,.036,.027},seal,16);
}
void coupe(){
 Tag category(1);
 enamel=setID==2?M(0x14363a,LAC):M(0x632118,LAC);
 skin(144,108,enamel,bonnet);
 box({0,.324,-2.16},{1.298,.293,3.824},voids);
 skin(88,16,enamel,[&](float u,float v){
  V a=bonnet(u,1),e=mix(wing(-1,1,v),wing(1,1,v),u);
  return V(e.x,a.y*(1-v)+.168f*v,a.z);
 });
 for(int s:{-1,1}){
  skin(364,21,enamel,[&](float u,float v){return wing(s,u,v);});
  for(int i=0;i<400;i++){
   V p=wing(s,i/400.f,1),q=wing(s,(i+1)/400.f,1);
   quad(p,q,q-X*(s*.229),p-X*(s*.229),seal);
   if(p.y>.18||q.y>.18)pipe(p,q,.008,enamel,6,.008,false);
  }
  for(float z:{-.875f,-3.417f})rolling(s,z);
  for(float u:{.334f,.678f})cord(32,.0031,seal,[&](float v){return wing(s,u,v);});
  cord(36,.012,nick,[&](float v){return wing(s,.32f+.398f*v,.877f);});
  cord(95,.004,nick,[&](float t){
   float u=.049+t*.903;
   V p=wing(s,u,0);
   return wing(s,u,sat((p.y-.699f-.026f*t)/(p.y-sill(p.z))))+X*(s*.003);
  });
  V blinker=wing(s,.082,.281);
  oval(blinker,{.012,.021,.053},nick,20);
  oval(blinker+X*(s*.009),{.011,.016,.045},M(0xd66718,GLAZE),20);
  V h=wing(s,.627,.136);
  oval(h,{.018,.028,.102},seal,18);
  oval(h+X*(s*.024),{.016,.015,.094},nick,16);
  pipe(h+V(0,0,.116),h+V(s*.025,0,.116),.018,nick,14);
  for(int j=0;j<4;j++){
   V a=wing(s,.275+j*.008,.272),b=wing(s,.279+j*.008,.533);
   beam(a+X*(s*.002),b+X*(s*.002),.009,.014,seal);
   beam(a+X*(s*.005)-Z*.01,b+X*(s*.005)-Z*.01,.004,.005,alu);
  }
  cord(95,.0029,seal,[&](float v){return bonnet(.5f+s*(.266f+.061f*v),.012f+.313f*v);});
  cord(80,.002,seal,[&](float u){return bonnet(.5f+s*u*.266,.012);});
  cord(28,.003,nick,[&](float u){return bonnet(.5f+s*.377f,.019f+u*.25f);});
 }
 cabinGlass();
 // Recessed horizontal grille under the rolled leading edge.
 auto apron=[](float u,float v){
  V p=bonnet(u,0);
  V left=wing(-1,0,v),right=wing(1,0,v);
  V edge=mix(left,right,u),base=mix(wing(-1,0,0),wing(1,0,0),u);
  float roll=.024f*sqrtf(sat(v/.126f))-.055f*remap(.51f,.986f,v);
  return V(p.x+edge.x-base.x,p.y*(1-v)+.168f*v,p.z+roll*(1-sq(2*u-1)));
 };
 skin(92,32,enamel,apron);
 for(int s:{-1,1}){
  lampUnit({s*.652f,.586,.062},s,.112,true);
  lampUnit({s*.419f,.59,.116},s,.089,false);
  V pos(s*.653,.371,.043);
  box(pos,{.189,.066,.079},nick);
  box(pos+Z*.04,{.166,.052,.014},M(0xbe4c09,GLAZE));
  for(int j=0;j<27;j++)box(pos+V(.006*j-.078,0,.05),{.002,.047,.004},M(0xdd640b,GLAZE));
 }
 // Rounded grille perimeter. Each return consists of two quarter circles
 // and a straight section, sharing their analytic endpoint tangents.
 auto plane=[](float x,float y){return V(x,y,.127-.213*x*x-.241*powf(abs(x),12));};
 auto fascia=[&](float u,float v){
  float y=.415+.338*v,d=max(0.f,abs(y-.584f)-.097f);
  return plane((2*u-1)*(.739f+sqrtf(max(0.f,.072f*.072f-d*d))),y);
 };
 skin(128,136,voids,fascia);
 for(int j=0;j<16;j++)cord(92,.0026,alu,[&](float u){return fascia(u,.05f+j*.059f)+Z*.006;});
 for(int j=0;j<=22;j++)pipe(fascia(j/22.f,.04),fascia(j/22.f,.96),.003,iron);
 for(int s:{-1,1}){
  skin(144,22,nick,[&](float u,float v){
   return plane((2*u-1)*.739,.584+s*(.169+.009*cosf(v*TAU)))+Z*(.003+.009*sinf(v*TAU));
  });
  skin(128,4,seal,[&](float u,float v){
   return plane((2*u-1)*.739,.584+s*(.169+.007*v))-Z*(.081*v);
  });
  auto turn=[&](float u,float offset){
   float t=u*(.194f+.072f*PI)-.072f*PI*.5f;
   float y=clamp(t,0.f,.194f);
   float a=(t-y)/.072f;
   return plane(s*(.739+(.072+offset)*cosf(a)),.487+y+(.072+offset)*sinf(a));
  };
  skin(124,24,nick,[&](float u,float v){
   return turn(u,.009*cosf(v*TAU))+Z*(.003+.009*sinf(v*TAU));
  });
  skin(124,5,seal,[&](float u,float v){return turn(u,.004*v)-Z*(.081*v);});
 }
 for(int j=0;j<3;j++)skin(148,22,j==1?seal:nick,[&](float u,float v){
  float x=(u*2-1)*.844;
  float slope=-.332f*x-15.96f*powf(x,11);
  V out=V(-slope,0,1).unit();
  return V(x,.273+j*.031,.164-.166*x*x-1.33*powf(abs(x),12))
      +(out*cosf(v*TAU)+Y*sinf(v*TAU))*(j==1?.023:.021);
 });
 for(int s:{-1,1}){
  V edge(s*.844,.305,.164-.166*sq(.844)-1.33*powf(.844,12));
  for(int i=-1;i<=1;i++)skin(24,22,i?nick:seal,[&](float u,float v){
   return mix(edge,V(.883*s,.305,-.456),u)+Y*(i*.031)+X*(s*.029*sin(PI*u))
       +(X*cosf(v*TAU)+Y*sinf(v*TAU))*.0215;
  });
  oval({.883*s,.305,-.454},{.022,.058,.027},seal,14);
  box({s*.499,.324,.122},{.052,.125,.054},seal);
  box({s*.499,.327,.149},{.043,.115,.016},nick);
 }
 V b(0,.602,.149);
 pipe(b-Z*.03,b,.065,nick,44);pipe(b,b+Z*.003,.055,seal,44);
 ring(b+Z*.006,X,Y,.047,.0025,nick,36);
 label(48,b+Z*.008,.064,.026,M(0xe0cbb4));
 for(int j=0;j<16;j++){
  V v=Y*cosf(j*TAU/16)+X*sinf(j*TAU/16);
  pipe(b+Z*.005+v*.042,b+Z*.005+v*.045,.0014,brass,5);
 }
 for(int i=0;i<9;i++)box({0,.18+i*.008,.089},{.621,.004,.011},seal);
 V plate(0,.299,.185);
 box(plate,{.437,.128,.02},nick);box(plate+Z*.012,{.42,.109,.008},M(0xbab9a7,BOARD));
 label(setID==2?47:54,plate+Z*.019,.325,.071,seal);
 for(float x:{-.192f,.192f})oval(plate+V(x,0,.019),V(.005),iron,10);
}

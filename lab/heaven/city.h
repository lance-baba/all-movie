// Terraces, hip roofs, lattice screens and stone balustrades. Each bay has a real interior setback.
void tier(V p,float w,float h,int bays,bool close){
 Frame f=place(p);
 const M lacquer(0x72281c,WOOD),tile(0x23343a,SHINGLE);
 box({0,.42,0},{2*w,.84,1.37*w},chalk);
 box({0,.91,0},{2*w+.65,.23,1.37*w+.65},rock);
 box({0,h*.51,0},{1.69*w,h,.97*w},ebony);
 for(int j:{-1,1}){
  for(int i=0;i<=bays;i++){
   float pitch=1.77*w/bays;
   V a(-.885*w+i*pitch,1,j*w*.61);
   pipe(a,a+Y*(h-1),.041*h,lacquer,10);
   for(float b:{.018f,.67f,.748f})pipe(a+Y*(h*b),a+Y*(h*b+.18),.052*h,gold,8);
   for(int b=0;b<4;b++)box(a+Y*(h*(.71+.059*b)),{h*(.12+.079*b),h*.056,h*(.245+.095*b)},b==2?jade:old);
   if(i==bays)continue;
   V m=a+X*(.5*pitch)+Y*(.37*h)-Z*(j*w*.119);
   box(m,{pitch*.88,.61*h,.14},glow(V(.59,.21,.046)*R(.018,.25)));
   for(int k=-4;k<=4;k++)box(m+X*(pitch*k*.104)+Z*(.105*j),{.066,.63*h,.09},ebony);
   for(int k:{-1,1})box(m+Y*(.185*h*k)+Z*(.118*j),{pitch*.9,.13,.12},ebony);
   if(close&&j==1&&i%3==0)lantern(a+Y*h*.51+Z*h*.12,h*.049);
  }
  if(close){
   for(int i=0;i<bays*5;i++){
    float step=1.77*w/(bays*5);
    V a(-.885*w+i*step,1,j*w*.676);
    pipe(a,a+Y*1.72,.147,stone,7);
    if(i%5==0){
     oval(a+Y*1.79,V(.28),gold,9);
     V b=a+Y*h*.895;
     for(int k=-3;k<=3;k++){
      V q=b+X*k*step*.52;
      beam(q,q-Y*(.49+.17*abs(k))+Z*j*.42,.113,.14,gold);
     }
    }
    for(float y:{.51f,1.42f})beam(a+Y*y,a+Y*y+X*step,.157,.18,bronze);
   }
  }
  for(float v:{.81f,.888f,.964f})box({0,h*v,j*w*.632},{1.91*w,.064*h,.8},v>.94?bronze:lacquer);
  for(int i=0;i<7;i++){
   V a(w*.88*j,.4,(i-3)*w*.18);
   pipe(a,a+Y*h,h*.039,lacquer,8);
  }
 }
 // The ridge is short and true hip ends close the roof.
 auto roofPoint=[&](float x,float v,int side){
  float curl=powf(abs(x),5)*v*v;
  return V(x*w*(.43+.72*v),h*(1+.89*(1-v)*(1-v)+.38*curl),side*v*w*.798);
 };
 int n=close?96:32;
 for(int side:{-1,1}){
  for(int i=0;i<n;i++){
   float x=2.f*i/n-1,y=x+2.f/n;
   M slate=tile.scale(R(.71,1.54));
   for(int k=0;k<9;k++){
    float u=k/9.f,v=(k+1)/9.f;
    V a=roofPoint(x,u,side),b=roofPoint(y,u,side),c=roofPoint(y,v,side),d=roofPoint(x,v,side);
    quad(a,b,c,d,slate);
    if(close)pipe(a,d,.074,stone.scale(.31),5,.087,false);
    if(i==0||i==n-1)beam(i==0?a:b,i==0?d:c,.46,.49,gold);
   }
   V a=roofPoint(x,1,side),b=roofPoint(y,1,side);
   beam(a,b,.44,.34,gold);beam(a-Y*.45,b-Y*.45,.51,.51,lacquer);
   if(close)beam(a-Y*.44,roofPoint(x,.77,side)-Y*.86,.141,.165,old);
  }
  for(int k=0;k<9;k++){
   float u=k/9.f,v=(k+1)/9.f;
   quad(roofPoint(side,u,-1),roofPoint(side,u,1),roofPoint(side,v,1),roofPoint(side,v,-1),tile);
  }
  for(int j:{-1,1}){
   V a=roofPoint(j,1,side),u=disk(.77*side)*j;u.z=abs(u.z)*side;
   curve(a,a+u*1.36,a+u*2+Y*.75,a+u*2.2+Y*3,.39,gold,14);
   pipe(a-Y*.7,a-Y*2,.05,bronze);oval(a-Y*2,V(.27,.49,.27),gold,8);
  }
 }
 beam(roofPoint(-1,0,1),roofPoint(1,0,1),.71,.79,gold);
 F=f;
}
void palace(V p,float s,int count,bool detail){
 Frame f=place(p,X*s,Y*s,Z*s);
 for(int k=0;k<count;k++){
  tier(Y*13*k,38-4*k,10,13-k*2,detail);
  if(detail&&k==0&&count>=2){
   V a(0,13*k,(38-4*k)*.664);
   // Deep entrance, red drum columns, layered cornice, carved circular screen.
   box(a+Y*5.3,{13,9,.46},ebony);
   for(int j:{-1,1}){
    for(int i=0;i<3;i++){
     V b=a+X*(j*(3.8+1.76*i))+Z*(1.6-i*.39);
     pipe(b,b+Y*10,.49,vermilion,14);
     for(float h:{1.03f,1.6f,8.34f,9.52f})pipe(b+Y*h,b+Y*(h+.22),.63,gold,14);
    }
    lantern(a+V(j*5.66,6.31,3.18),.56);
   }
   V medal=a+Y*5.66+Z*.43;
   for(float r:{2.48f,2.67f,3.18f})ring(medal,X,Y,r,.061,gold,72);
   for(int i=0;i<12;i++){
    V v=dir(i*TAU/12);
    for(int side:{-1,1})curve(medal,medal+v+v.cross(Z)*.82*side,medal+v*1.69,medal+v*2.51,.073,gold,9);
   }
   if(k==0)roof(a+Y*9+Z*1.68,10,3.26,4,true);
  }
 }
 F=f;
}
void bridge(float z,float y,float l,float r,bool detail){
 for(int j=0;j<2;j++){
  float side=j?1:-1;
  for(float x=l;x<r;x+=4){
   V a(x,y,z+side*4);
   box(a,{.46,2.58,.46},stone);
   box(a+Y*1.35,{.7,.33,.7},bronze);
   beam(a+Y*.97,a+Y*.97+X*4,.27,.29,chalk);
   box(a+X*2,{3.74,1.13,.27},chalk);
  }
 }
 box({(l+r)*.5,y-1.72,z},{r-l,1.73,9.24},rock);
 for(float x=l;x<r;x+=40){
  V a(x,y-1,z);box(a-Y*79,{6,158,8},rock);
  for(int i:{-1,1})for(int j=0;j<11;j++){
   float t=j*PI/22,u=t+PI/22;
   auto pt=[&](float v){return a+X*(i*20*(1-cos(v)))+Y*(19*sin(v)-21);};
   box(pt(t),{2.41,2.62,7.91},rock);beam(pt(t),pt(u),2.23,8.21,chalk);
  }
  if(detail&&int(x+180)%120==0){V b=a+Y*2;roof(b+Y*7,8.1,3.7,4);for(int i:{1,-1})for(int j:{1,-1})pipe(b+V(i*4.5,0,j*3),b+V(i*4.5,7,j*3),.36,vermilion);}
 }
}
#include "districts.h"
#include "altitude.h"
void realm(){
 atmosphere({-.86,.51,-.23},{4.65,3.78,2.55},{.259,.395,.54},{.68,.763,.851},{.064,.198,.33},.002);
 exposure=.773;
 for(int i=0;i<72;i++){
  float a=R(0,TAU),r=R(510,1010);V o=disk(a)*r-Z*330;
  if(o.z>70||abs(o.x)<380)continue;
  o.y=R(94,406);
  spur(o,R(44,134),o.y+140,40);
 }
 // The canyon is a continuous flight corridor, not a collection of inverted cones.
 for(int side:{-1,1}){
  seed=4817+side;
  for(int i=0;i<11;i++){
   float z=-i*16+11;
   V p(side*(R(27,40)+.08*i),R(18,79),z);
   spur(p,19,157,80);
   for(int j=0;j<9;j++)mountainPine(p+disk(j*2.4)*R(1,7)-Y*R(1,5),R(3,13));
   if(i%3==1)cypress(p-Y*1.6,11,0xba5223);
  }
  for(int i=0;i<6;i++){
   V p(side*(i==1?21.f:23.f),10+R(-2,11),-22*i-5);
   spur(p,10.4,76,64);cypress(p-Y,12,i%2?0xa53418:0x506328);
   if(i%2==1)fall(p+X*(-side*6),64,4.3);
  }
  for(int i=0;i<18;i++){
   V p(side*R(112,298),R(32,148),-209-29*i);
   float r=R(38,64);spur(p,r,325,56);
   if(i==6&&side==-1)hamlet(p,.43*side,10,1);
   else if(i==2&&side==1)moonGarden(p,-.6,1.11);
   for(int k=0;k<24;k++)mountainPine(p+disk(k*2.4)*r*.43-Y*3,R(5,22));
  }
 }
 // Cliffs and red cedars frame the first great threshold, 160 m from the start.
 arch({0,1,-160},4.36,true);
 for(int j:{-1,1}){
  V a(j*55,10,-160);
  spur(a,37,135,92);if(j==1)lookout(a,0,.9);else moonGarden(a,.36,1.1);
  for(int i=0;i<7;i++)cypress(a+V(j*R(-24,21),0,R(2,18)),R(11,24),i%2?0xaf3421:0x414e26);
 }
 seed=41277;
 V drum(80,12,-325);
 spur(drum,45,258,126);belfry(drum);
 V ledge(-83,35,-308);
 for(int i=0;i<7;i++){
  V a=ledge+V(-24,R(1,27),7-i*27);
  spur(a,54,267,102);
  for(int k=0;k<18;k++)mountainPine(a+disk(k*2.4)*29-Y*4,R(8,19));
 }
 for(int k=0;k<8;k++){
  V a(-59,25+7*sin(k*2.4),-288-k*16);
  spur(a,22,191,79);
  for(int i=0;i<13;i++)mountainPine(a+disk(i*2.37)*R(3,12)-Y*2,R(5,14));
 }
 gallery(ledge+V(36,17,-26),-1.49,17,8,9,true);
 pilgrimSteps(ledge+V(54,-6,-76),ledge+V(42,17,10),5.8);
 bridge(-320,34,-180,180,true);
 V garden(125,78,-487);
 spur(garden,76,300,111);
 lookout(garden,0,1.62);
 for(int i=0;i<6;i++)pipe(garden+disk(i*TAU/6)*19,garden+disk(i*TAU/6)*19+Y*23,.92,vermilion,12);
 roof(garden+Y*22,31,23,6,true);
 for(int i=0;i<11;i++)cypress(garden+V(R(-36,36),-1,R(22,34)),R(17,34),0xb04821);
 V city(-112,97,-521);
 spur(city,73,362,141);moonGarden(city,1.03,1.72);
 // Bedrock meets both terraces, with greenery rooted on the projecting rim.
 for(int i=0;i<24;i++){
  float t=i*2.4;
  V a=garden+disk(t)*(39+14*hash2(i,28))-Y*(6+27*hash2(i,33));
  buttress(a,7+10*hash2(i,9),84+44*hash2(i,21),i+130);
  V b=city+disk(t)*(37+4*hash2(i,8))-Y*(2+hash2(i,36)*16);
  buttress(b,10+5*hash2(i,521),97,i+6);
 }
 for(int i=0;i<10;i++){
  float t=i*.159;
  V a=city+disk(t)*(42+6*hash2(i,62));
  buttress(a-Y*(.3+6*hash2(i,88)),9+5*hash2(i,56),79,104+i);
  creepers(a,13+4*hash2(i,20),53+i);
 }
 for(int i=0;i<14;i++){
  float t=.04+i*.214;
  creepers(garden+disk(t)*44-Y*.64,4.6+10*hash2(i,24),i+5);
 }
 highCity();
 for(int j:{1,-1}){
  seed=1719+j;
  for(int i=0;i<12;i++){
   float z=-18-i*12;
   V p(j*(15.5+R(0,6)),11+R(0,14),z);
   spur(p,5.8,68,32);
   cypress(p-Y,9+i*.61,i%3?0x45613e:0xde6c2c);
   wildGarden(p-Y*.39,1.72);
  }
  for(int i=0;i<120;i++){
   float z=R(-574,-158),h=R(2,25);
   V o(j*R(43,84),h,z);
   if(abs(z+320)<14||abs(z+437)<14)continue;
   spur(o,11,117,24);
   for(int k=0;k<6;k++)mountainPine(o+disk(k*2.4)*R(1,5)-Y,h*.56+2);
  }
 }
 // A sacred ginkgo towers behind the inner sanctuary. Five intertwined trunks
 // flow into unequal crowns. The upper fork remains visible inside the wheel.
 V root(119,366,-1395);
 spur(root,99,612,89);
 for(int k=0;k<5;k++){
  V a=root+disk(k*2.4)*18;
  V b=a+V(31*sin(k*2.4),130,12*cos(k*2.4));
  V c=b+V(-155+83*k,46+39*sin(k*.86),-9*k);
  V last=a;
  for(int j=1;j<=36;j++){
   float t=j/36.f;
   V o=mix(a,b,t)+disk(k*2.4+t*3)*sin(t*PI)*18;
   pipe(last,o,20-.21*(j-1),old.scale(.46),18,20-.21*j,true);
   last=o;
  }
  curve(b,b+Y*44,c-X*(k-2)*41,c,14,old.scale(.62),29,.42);
  for(int j=0;j<8;j++){
   bough(c,disk(j*2.4+k)*R(39,84)+Y*R(26,72),6,3,k%2?0xffb43a:0xe07514,false);
  }
 }
 for(int k=0;k<17;k++){
  V a(60+(k%2?134:-132),302+R(-2,2),-1098+R(-27,13));
  cypress(a,R(42,88),k%3?0x992a16:0xffb54d);
 }
}

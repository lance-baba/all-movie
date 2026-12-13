const M cedar(0x855338,WOODZ), darkpost(0x4c372b,WOODY), tar(0x253131,PAINTED), chine(0x29434a,PAINTED);
#include "desk.h"
void face(int id,V p,V a,V b,int h=0xe8dfca){panel(p,a,b,M(h,TYPE+id));}
void dial(V c){
 M rim(0x283636,OXIDE);
 pipe(c-Z*.144,c+Z*.144,.38,rim,64);
 for(int side:{1,-1}){
  V u=X*side,k=Z*side,o=c+k*.15f;
  pipe(o-k*.023,o,.345,M(0xf1e3c7,ENAMEL),72);
  ring(o,u,Y,.344,.016,M(0xb48b4d,METAL),72);
  for(int j=0;j<60;j++){
   V d=u*sinf(TAU*j/60)+Y*cosf(TAU*j/60);
   beam(o+d*(j%5?.294:.267)+k*.002,o+d*.314+k*.002,j%5?.005:.013,.004,black);
  }
  for(int j=0;j<4;j++){
   V d=u*sinf(PI*.5f*j)+Y*cosf(PI*.5f*j);
   face(11+j,o+d*.214+k*.003,u*(j?.049:.085),Y*.065,0xf1e3c7);
  }
  for(float j:{8.f,51.5f}){
   V d=u*sinf(TAU*j/60)+Y*cosf(TAU*j/60);
   beam(o-d*.056+k*.015,o+d*(j==8?.279:.166)+k*.015,.017,.014,black);
  }
  pipe(o,o+k*.034,.022,black,16);
 }
 pipe(c+Y*.364,c+Y*.791,.049,rim,12);
 pipe(c+Y*.442,c+Y*.476,.091,rim,12);
}
void seat(float z,bool indoor=false){
 V c(indoor?-6.68:-3.589,.037,z);
 M frame(0x263f3d,PAINTED);
 for(float i:{-.994f,0.f,.994f}){
  V p=c+Z*i;
  for(float s:{-1.f,1.f}){
   V q=p+X*(.205f*s);
   float baseHeight=indoor?.068f:floorY(q.x,q.z);
   box({q.x,baseHeight+.014f,q.z},{.108,.047,.126},black);
   pipe({q.x,baseHeight-.012f,q.z},q+Y*.098,.027,frame,10);
   beam(q,p+Y*.372f+X*(.139f*s),.06,.071,frame);
   pipe(q-Y*.012,q+Y*.047,.019,black,9);
  }
  box(p+Y*.366,{.63,.078,.061},frame);
  beam(p+V(-.186,.314,0),p+V(-.341,.909,0),.052,.06,frame);
  if(i!=0){
   pipe(p+V(.198,.39,0),p+V(.122,.608,0),.021,frame);
   pipe(p+V(.122,.608,0),p+V(-.245,.62,0),.024,frame);
  }
 }
 for(int j=0;j<9;j++){
  V q=j<6?V(.264-.093*j,.432,0):V(-.212-.036*(j-6),.588+.128*(j-6),0);
  block(c+q,{j<6?.083:.044,j<6?.046:.107,2.298},M(mix(rgb(0x632f19),rgb(0x9f653c),R()),WOODZ),.006);
  for(float i:{-.994f,0.f,.994f}){
   V u=j<6?Y:X;
   pipe(c+q+Z*i,c+q+Z*i+u*.026,.008,black,8);
  }
 }
}
void sash(float z,int type){
 // Depth of window reveals on both sides, opening through the wall.
 const float x=-4.37f;
 float footY=type==2?.098:.873;
 M paint(0x3d5650,PAINTED);
 auto wall=[&](float y,float h,float w,float zz){
  box({x,y,zz},{.17,h,w},chalk);
 };
 wall(3.16,1.18,3.36,z);
 for(float s:{-1.f,1.f}){
  wall(1.30,2.6,.592,z+s*1.384);
  box({x+.021,1.92,z+s*1.596},{.236,3.84,.163},darkpost);
 }
 if(type!=2)wall(.446,.89,2.186,z);
 for(int j=0;j<25;j++){
  float q=(j-12)*.134;
  if(type==2&&abs(q)<1.11)continue;
  box({x+.098,.409,z+q},{.031,.818,.13},wainscot.scale(R(.734,1.128)));
 }
 for(float s:{-1.f,1.f}){
  if(type!=2)box({x,.868,z},{.341,.074,3.36},paint);
  box({x,1.314+footY*.5,z+s*1.044},{.247,2.62-footY,.092},paint);
 }
 box({x,2.598,z},{.241,.117,2.19},paint);
 for(float y:{footY,2.113f,2.522f})box({x,y,z},{.141,.063,2.14},paint);
 for(int k=0;k<6;k++){
  float u=z-1.008+.336*k;
  box({x,1.255f+footY*.5f,u},{.087,2.51f-footY,(k%3?.032:.062)},paint);
  panel({x,2.316,u+.168},Z*.334,Y*.412,M(0x96b3b1,GLASS));
  if(type==2){
   box({x,.496,u+.17},{.107,.886,.34},paint);
   box({x+.064,.491,u+.17},{.028,.707,.267},wainscot);
   panel({x,1.514,u+.168},Z*.336,Y*1.196,M(0x96b3b1,GLASS));
  }else if(type==1&&(k==2||k==3)){
   panel({x,1.808,u+.168},Z*.336,Y*.62,M(0x96b3b1,GLASS));
   box({x,1.51,u+.168},{.097,.057,.334},paint);
   for(int t=1;t<=3;t++)pipe({x,.927,u+t*.082},{x,1.49,u+t*.082},.007,black);
  }else{
   box({x,1.543,u+.168},{.066,.038,.338},paint);
   panel({x,1.49,u+.168},Z*.336,Y*1.24,M(0x96b3b1,GLASS));
  }
 }
 if(type==1){
  box({x,.942,z},{.94,.079,2.278},cedar);
  for(float s:{-1.f,1.f})beam({x,.46,z+s*.762},{x+.38,.904,z+s*.762},.073,.068,darkpost);
  box({x+.147,2.848,z},{.056,.343,1.231},chine);
  face(4,{x+.176,2.85,z},-Z*.971,Y*.199,0x2c4950);
 }
 if(type==2)for(float d:{-.082f,.082f})pipe({x+.134,.821,z+d},{x+.134,1.15,z+d},.024,brass);
}
void awning(){
 // Sloping sheet roof, soft seams, structural brackets and drain path.
 const float x=-1.392;
 auto eave=[](float x){return 3.46f-(x+1.39f)*.145f;};
 for(int i=-2;i<=2;i++){
  float z=3.36*i+1.68;
  V p(x,0,z);
  block(p+Y*.156,{.418,.33,.416},M(0x81796c,riser),.027);
  box(p+Y*1.86,{.214,3.222,.213},darkpost);
  for(float y:{.338f,.464f,2.715f,3.245f})box(p+Y*y,{.255,.081,.247},tar);
  for(float side:{1.f,-1.f}){
   if((side<0&&i>-2)||(side>0&&i<2))
    beam(p+Y*2.63,p+Y*3.226+Z*(.872*side),.116,.126,timber);
   for(float y:{.334f,2.72f,3.236f})pipe(p+Y*y+Z*side*.095,p+Y*y+Z*side*.143,.024,black,8);
  }
  beam(p+Y*2.607,p+V(-.964,3.414,0),.117,.106,timber);
  beam({-4.45,eave(-4.45)-.1,z},{-.544,eave(-.544)-.1,z},.171,.161,M(0x55372a,WOODX));
 }
 box({x,3.279,1.68},{.234,.178,17.27},cedar);
 for(int j=0;j<=36;j++){
  float z=-6.84+.472*j;
  beam({-4.42,eave(-4.42),z},{-.513,eave(-.513),z},.071,.126,M(0x8a6544,WOODX));
 }
 for(int j=0;j<25;j++){
  float x=-4.47+j*.158;
  box({x,eave(x)+.076,1.648},{.16,.054,17.14},cedar.scale(R(.617,1.061)));
 }
 for(float x:{-.583f,-4.22f})box({x,eave(x),1.65},{.097,.21,17.35},tar);
 for(int j=0;j<393;j++){
  float z=-6.915f+.0437f*j;
  auto point=[&](float u,float v){return V(u,eave(u)+.158f+.019f*cosf(PI*v),-6.915f+.0437f*v);};
  quad(point(-4.41,j),point(-.48,j),point(-.48,j+1),point(-4.41,j+1),M(0x40565a,ROOF));
 }
 for(float z:{-6.911f,10.225f})beam({-4.43,eave(-4.43)+.064,z},{-.49,eave(-.49)+.064,z},.198,.192,tar);
 pipe({-.474,3.346,-6.931},{-.474,3.346,10.288},.085,chine,14);
 for(float z:{-5.04f,8.40f}){
  V a(-.474,3.346,z),b(-.474,3.12,z),c(-1.21,2.604,z);
  pipe(a,b,.053,chine,12);pipe(b,c,.053,chine,12);pipe(c,{-1.21,.154,z},.053,chine,12);
  for(V v:{b,c})oval(v,.056,chine,12);
  for(float y:{.57f,2.16f})box({-1.267,y,z},{.25,.037,.122},black);
 }
 dial({-1.971,2.773,1.68});
 box({-1.971,3.31,1.68},{.188,.138,.208},tar);
 // Hand-painted station name suspended beneath the purlin.
 V q(-2.804,2.669,-1.68);
 for(float s:{-1.f,1.f})pipe(q+X*(s*.903)+Y*.281,q+X*(s*.903)+Y*.981,.018,black);
 box(q,{2.37,.761,.082},tar);
 box(q+Z*.041,{2.303,.708,.017},M(0xebe5d3,ENAMEL));
 face(0,q+Z*.051+Y*.135,X*.992,Y*.314);
 face(1,q+Z*.051-Y*.119,X*.938,Y*.079);
 face(2,q+Z*.052-Y*.259,X*2.214,Y*.115,0x204749);
 for(float z:{-5.04f,-1.68f,1.68f,5.04f,8.4f}){
  V a(-3.923,3.15,z);
  pipe(a,a+Y*.832,.013,black);
  pipe(a,a+Y*.15,.214,tar,32,.093);
  oval(a-Y*.044,{.097,.097,.097},M(V(2.34f,1.21f,.432f),BULB),20);
 }
}
void building(){
 box({-6.692,-.264,1.68},{4.7,.664,16.815},M(0x71503e,WOODX));
 box({-8.994,1.875,1.68},{.231,3.75,16.818},chalk);
 for(float z:{-6.721f,10.08f})box({-6.74,1.875,z},{4.634,3.75,.183},chalk);
 for(int k=-1;k<=3;k++)sash(3.36*k,k==-1?2:k==0?1:0);
 for(int j=0;j<22;j++)box({-6.63,3.714,-6.34+j*.764},{4.714,.178,.754},cedar);
 for(float s:{-1.f,1.f}){
  V a(-6.68,5.228,1.68),b=a+V(2.89*s,-1.284,0);
  box3((a+b)*.5,a-b,Y*.149,Z*18.073,M(0x3b4546,ROOF));
  box(b,{.139,.228,18.177},cedar);
  for(int j=0;j<133;j++){
   float z=-7.3+j*.136;
   pipe({a.x,a.y+.064,z},{b.x,b.y+.068,z},.072,M(0x546062,ROOF).scale(R(.62,1.12)),8);
  }
  for(float z:{-6.72f,10.1f})tri({a.x,a.y,z},{a.x,3.69,z},{b.x,3.69,z},chalk);
 }
 pipe({-6.688,5.29,-7.46},{-6.688,5.29,10.85},.131,tar,16);
 seat(3.36);seat(6.72);seat(3.36,true);seat(-3.36,true);
 box({-8.514,1.433,.0},{.742,2.861,4.48},darkpost);
 for(int j=0;j<7;j++)for(int k=0;k<8;k++){
  V p(-8.128,.29+j*.371,-1.866+.536*k);
  box(p,{.068,.349,.516},cedar.scale(R(.676,1.23)));
  box(p+X*.054,{.025,.047,.148},brass);
 }
 ticketDesk();
 awning();
}

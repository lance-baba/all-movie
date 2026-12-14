const M paint(0xb8281d,ASH),white(0xece6d7,ASH),reflector(0xf7c442,ASH),shutter(0x777c79,ASH);
// Walls use recessed frames, exposed reveals and spalled masonry at open ends.
M brick(0x995c44,CORE),bone(0xc9c3ae,PLASTER),painted(0x506164,STEEL),orange(0xca4920,CAR);
#include "details.h"
void slab(float width,float depth,float thickness,int n){
 const float a=width/2,d=depth/2,t=thickness;
 V prev,bottom,back;
 for(int i=0;i<=n;i++){
  float x=mix(-a,a,i/float(n)),z=d+R(-.11,.12)+.29*(N(x*1.91,d)-.5);
  V p(x,t*.50+R(-.041,.017),z),q(x+R(-.04,.04),-t*.5+R(-.01,.055),z+R(-.13,.11)),b(x,t*.5,-d);
  if(i){
   quad(prev,p,b,back,cement);quad(bottom,prev,p,q,core);
   quad(bottom,q,b-Y*t,back-Y*t,core);
  }else quad(p,q,b-Y*t,b,core);
  if(i==n)quad(p,q,b-Y*t,b,core);
  if(R()<.78)grit(p-Y*.044,R(.038,.149));
  if(R()<.49){
   V root=p-Y*.14-Z*.12;
   V end=root+V(R(-.26,.26),R(-.38,.22),R(.36,1.12));
   float r=R(.008,.019),bend=R(-.09,.08);
   if(setID!=3||abs(root.x)>1.2)rope(root,end,Y*bend,r,bar,4);
  }
  if(R()<.105){
   V end=p+V(R(-.67,.76),R(-2.46,-.65),.17);
   if(setID!=3)rope(p-Y*.14,end,V(.19,.08,.35),.014,coal,9);
  }
  prev=p;bottom=q;back=b;
 }
 box({0,0,-d},{width,.205,.22},core);
}
void windowBay(float w,M wall,bool damage){
 float a=w/2,h=2.86,r=w*.299,y=1.62,l=.84;
 box({0,.39,0},{w,.78,.22},wall);box({0,2.66,0},{w,.4,.22},wall);
 for(int s:{-1,1})box({s*(a+r)*.5f,y,0},{a-r,2*l,.22},wall);
 box({0,.764,.064},{2*r+.21,.086,.27},cement);
 if(R()<.3&&damage)return;
 M m=R()<.5?painted:bone.scale(.7);
 for(int j=-1;j<=1;j++)box({j*r,y,.061},{.057,1.72,.076},m);
 for(float dy:{-.84f,.41f,.84f})box({0,y+dy,.06},{2*r,.053,.075},m);
 for(int j:{-1,1}){
  if(!damage||R()<.25)box({r*j*.5f,y,.032},{r,1.68,.01},M(0x505c60,GLASS));
  else for(int i=0;i<5;i++){
   float x=(j-1)*.5*r+r*i/5;
   tri({x,.79,.045},{x+r*.2f,.79,.045},{x+r*.062f,.79f+R(.045,.31),.045},M(0x60665f,STEEL));
  }
 }
 if(R()<.42){
  box({a-.42f,.56,.35},{.77,.51,.39},bone.scale(.65));
  pipe({a-.5f,.56,.54},{a-.5f,.56,.55},.215,coal,18);
  for(int i=-3;i<=3;i++)box({a-.5f,.56f+i*.046f,.565},{.4,.016,.012},metal);
  rope({a-.08f,.52,.47},{a-.07f,1,.04},{.31,-.19,.08},.026,bone);
 }
}
void exposed(float w,float h,M wall){
 for(int j=0;j<16;j++){
  float cut=w*(.24+.76*sat(1-j*.059f+.61f*(N(j*.31f,w)-.5)))+R(-.19,.11);
  float y=(j+.5)*h/16;
  box({cut/2,y,0},{cut,h/16,.21},wall);
  box({cut-.04f,y,.014},{.14f,h/16-.011f,.213},R()<.5?brick:core);
  for(int i=0;i<2;i++)stoneChip({cut,y,.027},{.066,.084,.11},core,5);
 }
}
void ruined(){
 // Split-level collapse. The two stacks still meet a surviving party wall.
 for(int j=0;j<6;j++){
  float y=2.96*j;
  Frame a=place({8.8f,y,-8.1f});
  box({0,1.48,-3.5},{17,2.96,.23},j%2?tile:bone);
  for(int i=0;i<5;i++){
   float x=-6.6f+i*3.3f;
   if(i>1||j>3){
    Frame b=place({x,.04f,0});
    if(i>1||R()<.5)windowBay(3.3,bone.scale(R(.71,1.05)),true);
    else exposed(2.36,2.82,brick);
    F=b;
   }
   box({x+1.59f,1.48,-1.67},{.17,2.96,3.36},j%3?cement:tile);
   if(R()<.5)box({x,.43,-2.3},{1.6,.82,.64},M(0x604335,WOOD));
  }
  box({0,0,-1.67},{17,.23,3.69},cement);
  F=a;
 }
 for(int j=0;j<5;j++){
  float a=.087+j*.092f+R(-.028,.046);
  V x(cos(a),sin(a),0),y(-sin(a),cos(a),0);
  Frame save=place({6.2f+j*.31f,1.57f+j*1.43f,-3.36f-j*.35f},x,y,Z);
  slab(12.5,8.0-j*.59,.34,94);
  for(int i=0;i<4;i++){
   Frame b=place({-5.6f+3.24f*i,.14,2.71f-j*.28f},-X,Y,-Z);
   if(i>1&&j<4)exposed(2.6,1.38,bone);
   if(i==3)box({0,.69,-.27},{.32,1.44,.33},cement);
   F=b;
  }
  if(j==4){
   for(int i=0;i<3;i++){
    Frame b=place({-4.2f+i*3.43f,.155,2.72f});
    if(i==0)exposed(2.46,2.21,bone);
    else windowBay(3.42,tile,true);
    F=b;
   }
  }
  F=save;
 }
 for(int i=0;i<14;i++){
  V dir=V(R(-.39,.42),1,R(-.56,.39)).unit();
  V p(R(.32,8),.46,R(-1.46,3.32));
  float h=R(1.26,3.72);
  beam(p,p+dir*h,.35,.39,core);
  for(int k=0;k<12;k++)stoneChip(p+dir*(h-.053f)+ball()*.18,V(.117,.163,.129),core,6);
  for(int j=0;j<4;j++){
   V q=p+dir*(h-.3f)+X*R(-.16,.16)+Z*R(-.16,.16);
   rope(q,q+dir*R(.36,1.19)+X*R(-.81,.82),Z*R(-.42,.53),.017,bar,7);
  }
 }
 for(int j=0;j<8;j++){
  float x=R(1.3,10);
  rope({x,15,-8.1},{x-1.48f,4.7,1.2},{R(-.35,.56),-R(.66,3.3),1.9},R(.012,.026),coal);
 }
}
void skyline(float x,float z,int floors,int bays,float angle){
 V r=disk(angle),f=r.cross(Y);
 Frame old=place({x,0,z},r,Y,f);
 M paint=R()<.5?bone:cement;
 float w=bays*3.2;
 if(x==-16&&z==-4)facadeDetail();
 box({0,1.49f*floors,-4},{w,2.98f*floors,8},paint);
 for(int j=0;j<floors;j++){
  float y=j*2.98f;
  box({0,y,.083},{w+.17,.19,.32},cement);
  for(int i=0;i<bays;i++){
   V p({(i+.5f)*3.2f-w/2,y+1.59f,.061f});
   box(p,{1.99,1.53,.13},coal.scale(R(.16,1.1)));
   for(int s:{-1,1})
    if(R()>.32)panel(p+Z*.08+X*(.46*s),X*.86,Y*1.45,M(0x36434b,FARGLASS));
   if(i%3==0){
    box(p-Y*.91+Z*.42,{3,.155,.91},cement);
    box(p-Y*.43+Z*.85,{3,.87,.114},paint);
   }
  }
  for(int s:{-1,1})for(int k=0;k<2;k++)box({s*(w*.5f+.024f),y+1.7f,-2.f-3*k},{.05,1.38,1.25},coal);
 }
 box({0,floors*2.98f,-3.9},{w+.18,.42,8.4},paint);
 for(int i=0;i<4;i++)box({R(-w*.41,w*.41),floors*2.98f+.38f,-1.9f},{R(.55,2.44),R(.76,2.65),2.43},paint);
 F=old;
}
void pole(V p,float height,float lean){
 V q=p+V(lean,height,0);
 pipe(p,q,.146,cement,18,.092);
 for(int s=0;s<2;s++){
  auto b=q-Y*(s*.63+.19);
  beam(b-X*1.27,b+X*1.27,.074,.08,iron);
  for(int i:{-3,-2,0,2,3}){
   for(int j=0;j<4;j++)pipe(b+X*(.38*i)+Y*(j*.05),b+X*(.38*i)+Y*(j*.05+.046),.062,painted,7,.036);
   rope(b+X*(.38*i)+Y*.18,b+V(4.45+i*.26,1.7-s*.13,-28),-Y*R(2.3,5),.013,coal,22);
  }
 }
}
void truck();
void gapSet();
void streetCamera(int side){
 if(setID==2){
  eye={-1.3f+side*2.36f,1.36f+side*1.04f,12.5};target={.28,3.52,-2.65};fov=76;exposure=.803;aperture=.011;
 }else{
  eye={-.15f+side*.26f,.337f+side*.092f,4.62};target={0,1.62,-3.68};fov=67;exposure=1.32;aperture=.014;
 }
}
void city(){
 stepSize=.37f;
 sun=setID==2?V(-.214,.215,-1).unit():V(-.3,-1,-.2).unit();
 box({0,-.13,0},{170,.26,160},M(0x49433d,ROAD));
 if(setID==3){gapSet();return;}
 ruined();
 skyline(-16,-4,5,6,-1.14);
 skyline(-16,-22,5,5,-.87);
 skyline(4,-33,7,5,.24);
 skyline(-10,-59,3,7,0);
 pole({-7.7,0,-1.7},8.84,1.07);
 pole({-8.4,0,-24},9.1,.42);
 for(int j=0;j<4;j++)rope({-6.65f,7.7f+j*.15f,-1.7},{11.f,12.73f+j*.15f,-5},{.2,-R(3.3,5.1),R(-.3,.7)},R(.012,.02),coal,25);
 for(int j=0;j<5000;j++){
  float x=R(-4,12),z=R(-5,9);
  float factor=sat(.55f+x*.19f-z*.118f+.26f*sin(x*.74+z*1.3f));
  float y=3.1f*factor*remap(9,-1,z)*(.76+.36*N(x,z));
  float r=R(.034,.55)*(.31+factor);
  if(factor<.07)continue;
  grit({x,y,z},r,R()<.23);
 }
 for(int i=0;i<3400;i++){
  float x=R(-9,10),z=R(-4,13);
  float r=.012+powf(R(),5)*(.38f-.34f*remap(3,0,abs(x+3.3f)));
  grit({x,-r*.075f,z},r,R()<.21);
 }
 for(int i=0;i<16;i++){
  float t=R(-.65,.62);V u=disk(R(-1,1));
  V x=u*cos(t)+Y*sin(t),y=Y*cos(t)-u*sin(t);
  Frame a=place({R(.42,7.2),R(.43,1.27),R(2.8,6.92)},x,y,u.cross(Y));
  slab(R(1.67,3.68),R(.69,2.61),.24,18);F=a;
 }
 truck();hoses();
 skyline(20,-7.4,8,6,.52);
 for(int j=0;j<120;j++){
   V a(R(1.3,6.5),R(.3,1.35),R(4.73,7.43));
   grit(a,R(.041,.26),j%7==0);
 }
}
struct Lamp{V p,color,axis;float angle,size;};
vector<Lamp> lamps;
void lamp(V p,V color,V axis,float cutoff,float size){
 lamps.push_back({F.pt(p),color,F.vec(axis).unit(),cutoff,size});
}
void wheel(V hub,int s){
 Frame old=place(hub);
 pipe(-X*.17,X*.17,.50,coal,36);
 for(int j=0;j<43;j++){
  float a=TAU*j/43;
  V u(0,sin(a),cos(a));
  box3(u*.499,X*.326,u*.018,u.cross(X)*.049,coal);
 }
 pipe(X*(s*.166),X*(s*.195),.315,metal,32);
 ring(X*(s*.198),Z,Y,.278,.015,metal,32);
 for(int j=0;j<10;j++){
  float t=TAU*j/10;V h=V(s*.195,.212*cos(t),.212*sin(t));
  pipe(h,h+X*(.01*s),.034,coal,9);
  pipe(h*.65+X*(s*.07),h*.65+X*(s*.09),.018,iron,6);
 }
 pipe(X*(s*.184),X*(s*.264),.122,iron,14);
 F=old;
}
void truck(){
 Frame old=setID==2?place({-5.55,0,.37},disk(-.08),Y,disk(-.08).cross(Y)):place({2.65,0,-4.87},disk(.92),Y,disk(.92).cross(Y));
 box({0,.59,-2.46},{1.84,.38,5.34},coal);
 for(int s:{-1,1}){
  for(float z:{-.89f,-4.66f})wheel({s*1.031f,.511f,z},s);
  box({s*1.18f,1.06f,-.89f},{.129,.119,1.52},coal);
 }
 box({0,2.006,-1.81},{2.444,2.09,3.62},paint);
 box({0,3.076,-1.81},{2.47,.079,3.68},metal);
 box({0,1.411,-4.73},{2.39,1.13,2.02},paint);
 box({0,2.44,-4.73},{2.31,.94,1.97},M(0x172227,METAL));
 box({0,2.944,-4.73},{2.36,.111,2.04},paint);
 for(int s:{-1,1}){
  float x=s*1.22f;
  for(int i=0;i<3;i++){
   float z=-.634-i*1.174;
   box({x,1.91,z},{.04,1.51,1.07},shutter);
   for(int j=0;j<21;j++)box({x+s*.028f,1.22f+.07f*j,z},{.011,.014,1.065},iron);
   box({x+s*.038f,1.37,z},{.033,.036,.31},chrome);
   box({x+s*.038f,1.17,z},{.029,.045,1.07},chrome);
   box({x+s*.038f,2.43,z},{.016,.101,1.07},reflector);
  }
  for(int j=0;j<4;j++)box({x+s*.013f,1.94f,-.052f-1.174f*j},{.083,1.786,.064},metal);
  for(float z:{-3.79f,-4.61f,-5.68f})box({s*1.166f,2.439,z},{.084,.96,.087},paint);
  box({s*1.205f,1.797,-4.7},{.03,.112,1.97},white);
  box({s*1.35f,2.29,-5.57},{.164,.42,.105},iron);
  beam({s*1.13f,2.62,-5.47},{s*1.38f,2.45,-5.58},.035,.024,metal);
  box({s*1.056f,1.91,.012},{.274,1.87,.083},paint);
  for(float y:{1.07f,2.74f})box({s*1.02f,y,.065},{.308,.065,.02},reflector);
  for(int j=0;j<3;j++){
   float y=1.18+.103*j;
   box({s*1.063f,y,.071},{.194,.091,.056},iron);
   box({s*1.063f,y,.103},{.174,.065,.02},M(j==1?V(1.63,.21,.016):V(9,.078,.016),LIGHT));
  }
  lamp({s*1.063f,1.24,.14},{1.94,.046,.008},Z,-.42,.11);
  box({s*1.02f,3.142,-.158},{.38,.17,.343},iron);
  box({s*1.02f,3.251,-.158},{.354,.143,.33},M(V(36,.13,.024),LIGHT));
  for(int j=0;j<5;j++)box({s*1.02f-.133f+j*.063f,3.255,.011},{.033,.101,.019},M(V(64,.8,.37),LIGHT));
  lamp({s*1.02f,3.281,.065},{5.31,.12,.044},Z,-.65,.17);
  box({s*1.13f,3.216,-1.98},{.068,.109,3.4},metal);
  for(int j=0;j<4;j++)box({s*1.13f,3.15,-.46f-.98f*j},{.05,.22,.043},metal);
 }
 box({0,1.802,.019},{1.832,1.617,.069},shutter);
 for(int i=0;i<24;i++)box({0,1.071f+i*.065f,.06},{1.83,.012,.019},iron);
 box({0,2.372,.078},{1.76,.366,.04},paint);
 label(19,{.14,2.37,.108},1.155,.219,white);
 label(23,{.14,2.05,.092},1.11,.124,white);
 box({0,1.137,.102},{1.82,.097,.093},metal);
 box({0,1.223,.14},{.55,.058,.054},coal);
 for(int s:{-1,1}){
  box({s*.918f,1.83,.07},{.06,1.716,.092},metal);
  box({s*.949f,.801,.032},{.49,.344,.255},paint);
  for(int i=0;i<3;i++)box3({s*(.773f+i*.155f),.813,.164},X*.08,Y*.272-X*(s*.113),Z*.017,reflector);
 }
 box({0,.607,.057},{2.47,.132,.354},iron);
 box({0,.685,.106},{2.36,.044,.31},shutter);
 box({0,.84,.029},{.606,.21,.049},coal);
 label(21,{0,.856,.06},.23,.113,white);
 for(float x:{-.865f,-.576f}){
  pipe({x,.63,.245},{x,3.31,.245},.023,metal);
  for(float y:{.81f,2.91f})beam({x,y,.24},{x,y,-.016},.041,.041,iron);
 }
 for(int i=0;i<10;i++)pipe({-.867f,.74f+i*.27f,.246},{-.572f,.74f+i*.27f,.246},.023,metal);
 F=old;
}
void towerLamp(V p,float h){
 Frame old=place(p);
 for(int i=0;i<3;i++){
  V foot=disk(i*TAU/3)*.93;
  pipe(foot,Y*.93,.033,iron);pipe(foot*.71+Y*.27,Y*.36,.014,metal);
  pipe(foot,foot+Y*.09,.073,coal);
 }
 pipe(Y*.36,Y*(h*.64),.047,metal);pipe(Y*(h*.64),Y*h,.032,iron);
 for(float a:{.4f,.93f,h*.64f,h-.09f})pipe(Y*a,Y*(a+.088),.069,orange);
 beam(Y*h-X*.575,Y*h+X*.575,.046,.062,metal);
 for(int j:{-1,1}){
  V q(j*.325,h+.25,0);
  box(q,{.547,.376,.158},coal);
  box(q+Z*.08,{.475,.323,.012},metal);
  for(int k=-3;k<=3;k++)for(int l=-2;l<=2;l++)
   box(q+V(k*.065f,l*.057f,.096f),{.052,.046,.018},M(V(60,81,95),LIGHT));
  for(int s:{-1,1})beam(q+X*(s*.286),q+X*(s*.286)-Y*.26,.029,.03,iron);
  rope(q-Z*.12,Y*(h-.63),-Y*.19-Z*.19,.01,coal);
 }
 lamp({0,h+.25f,.20},{19,32,46},{.29,-.46,1},.28,.29);
 F=old;
}
void gapSet(){
 skyline(-1,-22,6,6,.11);
 skyline(-14,-10,4,4,-.49);
 truck();towerLamp({-1.94,0,-3.84},2.41);
 lamp({5.9,5,3.28},{36,16,5},{-.6,-.56,-.57},.22,.54);
 generator({-.867,0,-3.37},.916);
 lineOnRoad({-1.927,.015,-3.8},{-1.14,.015,-2.83},.015,coal);
 rope({-1.94,.04,-3.78},{-1.94,2.42,-3.78},V(-.12,.17,.03),.011,coal);
 lineOnRoad({-1.12,.014,-2.83},{1.57,.014,-1.38},.018,M(0x876029,ASH));
 lineOnRoad({1.57,.014,-1.38},{3.23,.014,-4.36},.018,M(0x876029,ASH));
 for(int i=0;i<1100;i++){
  float x=R(-6,6),z=R(-2.54,5);
  float r=.013+pow(R(),4)*.24f*remap(1.12,2.95,abs(x));
  grit({x,0,z},r,R()<.2);
 }
 for(int j=0;j<3;j++){
  V p(-3.43f+j*.35f,.03,.19f-j*.66f);
  pipe(p,p+Y*.68,.195,orange,24,.052);
  box(p,{.421,.067,.426},coal);
  pipe(p+Y*.27,p+Y*.39,.144,white,24,.121);
 }
 {
  Frame old=place({.34f,1.78f,2.04f},V(.986,-.164,.0),V(.164,.986,0),Z);
  slab(6.35,1.74,.44,77);
  F=old;
 }
 for(int i=0;i<410;i++){
  float x=R(-3.6,3.26),z=R(.17,3.93);
  float f=remap(1.35,2.42,abs(x))*.94f;
  float r=R(.018,.199)+f*.38;
  grit({x,f*R(0,1.5)+R(-.19,.11),z},r,R()<.15);
 }
 for(int j=0;j<7;j++){
  float x=R(-2.55,-.8);
  rope({x,.03,2.12},{x+.36f,1.51,1.91},V(R(-.43,.16),.1,.17),R(.013,.041),bar);
 }
 // Connect the entire broken underside to its parent slab in local space.
 {
  Frame prev=place({.34f,1.78f,2.04f},V(.986,-.164,.0),V(.164,.986,0),Z);
  V last,behind;
  for(int j=0;j<=164;j++){
   float x=-3.14f+j*.038f;
   float drop=.036f+.119f*noise(V(3*x,1,3))+.052f*noise(V(14*x,6,1));
   V a(x,-.213f-drop,-.78f+R(-.06,.067)),b(x,-.231f-drop*.61f,-.37f);
   if(j){
    quad(last,a,b,behind,core);
    quad(last,a,V(x,-.13,-.89),V(last.x,-.13,-.89),core);
    quad(behind,b,V(x,-.12,-.18),V(last.x,-.12,-.18),core);
   }
   if(R()<.72)stoneChip(a+Y*.038f,V(.074,.082,.082),core,7);
   last=a;behind=b;
  }
  F=prev;
 }
 rebar({.49,.026,3.31},{1.85,1.26,2.32},.027,true);
 rope({-.39,1.63,2.6},{1.28,1.31,2.31},V(.1,-.18,0),.014,coal);
 for(int j=0;j<16;j++){
  float x=R(-7,7);
  V p(x,R(.016,.058),R(-14,-9));
  grit(p,R(.31,1.23),j%2);
 }
 for(int j=0;j<4;j++){
  float x=-4.45f+j*2.05f;
  V p(x,0,-7.36f);
  pipe(p,p+Y*.98,.024,painted);
  pipe(p,p+Y*.05,.164,coal);
  if(j!=3){
   for(int k=0;k<13;k++){
    float a=k/13.f,b=(k+1)/13.f;
    auto knot=[&](float u){return p+X*(2.05*u)+Y*(.91-.43*u*(1-u))+Z*(.062*sin(PI*u));};
    quad(knot(a),knot(b),knot(b)-Y*.074,knot(a)-Y*.074,k%2?white:M(0xc23421,ASH));
   }
  }
 }
 for(int j=0;j<2;j++){
  V a(-4.52f+j*1.01f,1.89,-11.22);
  pipe(a-Y*1.89f,a,.024,iron);box(a-Z*.047,{.245,.243,.16},coal);
  pipe(a,a+Z*.13,.098,M(V(23,4,.35),LIGHT));
  lamp(a+Z*.17,{3.1,.4,.07},Z,.1,.076);
 }
}

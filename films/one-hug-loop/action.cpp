float pickup(){return cue(19.31,19.85);}
void pet(){
 float h=.177+.001*sin(6*t)+.545*pickup();
 V position(-.145,h,.30);
 auto prev=pose(position,-.15,0);
 auto parent=place({0,-1.245,0});
 floorCat=true;seed=305;auto &mesh=sets[0];
 // Split the existing kitten rig at the neck. Keep hair roots attached to the tail.
 static size_t headSize=0;
 if(!headSize){
  size_t first=mesh.tri.size();catFace();headSize=mesh.tri.size()-first;
  mesh.tri.resize(first);mesh.mat.resize(first);seed=305;
 }
 size_t start=mesh.tri.size();cat();
 mesh.tri.resize(mesh.tri.size()-headSize);mesh.mat.resize(mesh.tri.size());
 // Feet meet the floor. The tail lifts and curves toward the doorway.
 for(size_t k=start;k<mesh.tri.size();k++){
  auto &q=mesh.tri[k];
  for(auto p:{&q.a,&q.b,&q.c}){
   V delta=*p-F.pt({0,1.245,.244});float y=delta.dot(F.y),x=delta.dot(F.x);
   if(x>.044&&y<-.068){
    float f=sat((-y-.068)*4.6);
    *p=*p+F.x*(f*(.049*sin(5*t)+.215))+F.y*(f*.161);
   }
  }
 }
 for(int s:{-1,1}){
  V foot(.132,1.089,.248+s*.053);
  form({{.115,1.252,.245+s*.038},{.152,1.17,.25+s*.054},foot},{.041,.027,.019},pelt,X,1,16,12);
  oval(foot,{.032,.021,.025},snow,24);
 }
 pose({-.119,1.394,.264},.16+.12*sin(t*3.7)+.52*ramp(13.94,14.9),
     -.17-.45*ramp(12.91,14.16)+.123*sin(4*t),
     .09+.31*beat(14.79,.37)-.17*beat(13.29,.25)+.12*sin(t*5));
 seed=304;catFace();floorCat=false;
 F=prev;
}
float first(){return ramp(7.37,8.78);}
float second(){return ramp(10.35,12.13);}
float peel(){return t>=19?ramp(20.16,21.56):ramp(9.14,10.05);}
float rampBridge(float a,float b){return smooth(sat((clockTime-a)/(b-a)));}
const M tapeColor(0xe7b051);
float peelFront(){return -.012-.115*ramp(4.19,4.97);}
V strip(float x,float y){
 // Lay flat, then lift from the right. Integrate the tangent along the bent backing.
 float arrival=1-ramp(3,3.49),exit=ramp(4.98,5.49);
 float start=peelFront();
 float freePart=max(0.f,x-start);
 float arc=min(.017f,freePart);
 float angle=1.21f*arc/.017f;
 float xx=x-freePart+.01405*sin(angle)+(freePart-arc)*cos(angle);
 float z=.01405*(1-cos(angle))+(freePart-arc)*sin(angle);
 return facePoint(xx+.01*arrival+.12*exit,y+.03*arrival-.081*exit,
   .0081+.086*arrival+.037*exit+z+.007*(1-ramp(3.45,4.10))*sin(PI*sat((x+.127)/.115)));
}
V drum(){
 if(t>=19)return V(.016,1.354+.109*ramp(19.58,20.19),.338);
 if(t>=9&&t<10.1666)return V(-.05,1.19,.347);
 bool right=t>=10;
 float u=right?second():first();
 float lift=right?1-span(10.16,10.35,12.13,12.5):1-span(7,7.37,8.78,9);
 return V(right?.062:-.062,1.012+.217*u,.183+.108*lift);
}
bool tearing(){return (t>=9&&t<10.1666)||t>=19;}
V paper(float x,float d,float extra=0){
 float len=peel()*.245;
 float a=(len-d)/radius;
 float drop=ramp(t>=19?21.53:10,t>=19?21.99:10.16);
 V p=a<0?V(x,radius*sin(a),radius*cos(a)):V(x-(t>=19?.61:.21)*(len-d), (t>=19?.55:1)*(len-d),.039+.45*(len-d));
 return drum()+p+Z*(.001+extra)+V(-.29,.06,.1)*drop;
}
void transfer(){
 seed=73;
 for(int j=0;j<435;j++){
  int side=j%2;
  float x=(side?1:-1)*R(.014,.114),y=R(1.029,1.214),a=R(-1.45,1.45),l=R(.007,.022),bow=R(-.006,.006);
  if(clockTime<.5 && clockTime<-.96+.22*(1.214-y)/.185) continue;
  bool patch=x>-.113&&x<-.025&&y>1.11&&y<1.155;
  if(patch&&t>=5.5)continue;
  float u=side?second():first();
  bool taken=y<1.012+.217*u;
  if(taken&&((!side&&t>=10.1666)||(t>=12.5&&t<19)))continue;
  auto point=[&](float f){
   float xx=x+cos(a)*l*(f-.5),yy=y+sin(a)*l*(f-.5)+bow*sin(PI*f);
   if(patch&&t>=4.19&&x>peelFront())return strip(xx,yy)+Z*.0012;
   if(taken){
    float dx=xx-(side?.062:-.062);
    if(tearing())return paper(dx,yy-1.01,.001);
    float theta=(1.012+.217*u-yy)/radius;
    return drum()+V(dx,.03965*sin(theta),-.03965*cos(theta));
   }
   float flick=beat(1.62,.14)+beat(2.22,.15);
   return facePoint(xx+.009*flick*sin(j),yy+.013*flick*cos(j),.004+.003*sin(PI*f)+.005*flick);
  };
  for(int i=0;i<5;i++)pipe(point(i*.2),point((i+1)*.2),taken? .00048:.00036,taken?M(0xb29b80):M(0xfff7e6,LIGHT),6,.00039,false);
 }
}
void pinch(V tip,int s,M cloth){
 V root=tip+V(.094*s,.016,.063);
 pipe(root,root+V(.29*s,-.05,.06),.036,cloth,32,.062);
 oval(root-V(.019*s,0,0),{.05,.036,.026},skin,26);
 for(int j=0;j<4;j++){
  float y=.012-j*.016;
  form({root+V(-.04*s,y,0),tip+V(.026*s+.005*s*j,y+.008,.016),tip+V(.003*s+.011*s*j,y,.004+.006*j)},
    {.011,.009,.007},skin,Y,1,20,20);
 }
 form({root,tip+V(.043*s,-.037,.029),tip+V(.009*s,-.009,.016),tip+V(.004*s,-.002,.005)},{.02,.014,.01,.006},skin,Y,1,22,24);
 oval(tip+V(.012*s,-.011,.024),{.008,.006,.0016},0xd99876,22);
}
void unroll(){
 float length=.026+.089*ramp(2.25,2.91);
 V center(-.06,1.125,.316);
 auto old=place(center);
 for(float r:{.028f,.044f})grid([&](float u,float v){
  return V(r*cos(TAU*u),(v-.5)*.05,r*sin(TAU*u));
 },r<.03?M(0x996341):tapeColor,76,4);
 for(float side:{-1.f,1.f})grid([&](float u,float v){
  float r=.028+.016*v;
  return V(r*cos(TAU*u),side*.025,r*sin(TAU*u));
 },ivory,72,6);
 for(float r:{.033f,.038f,.043f})ring(Y*.0252,X,Z,r,.00038,tapeColor,60);
 box({length/2,0,.044},{length,.05,.0008},tapeColor);
 pinch({-.037,0,0},-1,suit);
 pinch({length,0,.044},1,suit);F=old;
}
void applyTape(){
 grid([](float u,float v){return strip(-.127+.115*u,1.107+.051*v);},tapeColor,54,12);
 float release=ramp(3.96,4.21);
 pinch(strip(-.127,1.133)+V(-.18*release,0,.042*release),-1,suit);
 float press=span(3.41,3.64,3.67,4.14);
 pinch(strip(-.012-.086*press,1.133),1,suit);
}
// Anatomical grip: the four fingers reach under the handle, the thumb crosses above.
void takeHandle(float open){
 V hub(.194,-.020,.054);
 V palm=hub+V(.021,-.003,-.03);
 form({palm+V(.064,.025,-.006),palm+V(.029,.0,-.001),palm,palm+V(-.038,0,0),palm+V(-.052,0,.002)},
      {.029,.041,.041,.031,.011},skin,Y,.49,32,34);
 for(int i=0;i<4;i++){
  float width=(1-.09*abs(i-1));
  V a=hub+X*((i-1.5)*.0208);
  V u=a+V(.004,-.012,-.029),v=a+V(.003,-.031,-.009);
  V p=a+V(0,-.028,.013),q=a+V(-.004,-.012,.0285);
  V end=a+V(-.009,.011-.004*abs(i-1),.029);
  v=v-Y*(.008*open);p=p-Y*(.014*open);q=q+V(0,-.028,.003)*open;end=end+V(.004,-.054,.015)*open;
  form({u,v,p,q,end,mix(q,end,1.27f)},{.013,.011,.011,.0098,.0089*width,.001},skin,X,.99,26,34);
  V n=mix(q,end,.85)+Z*.0081;
  Frame old=place(n,X,Y+X*(-.21),Z);
  oval({},{.0059*width,.007,.0016},0xdca48b,28);
  stroke3({-.004,.004,.001},{0,.006,.0014},{.004,.004,.001},.00046,0xf4dacc,.00048,8);
  F=old;
  for(float t:{.004f,.006f})stroke3(q-X*.005+Z*.008-Y*t,q+Z*.011-Y*t,q+X*.005+Z*.008-Y*t,.00024,0x986452,.00023,7);
  if(i==2){
   V d=(p-u).unit(),x=d.cross(X).unit();
   for(float j:{-.002f,0.f,.002f})ring(v+d*j,x,d.cross(x),.0116,.00126,gilt,44);
  }
 }
 V a=hub+V(.04,.028,-.027),b=hub+V(.004,.034,-.001),c=hub+V(-.029,.032,.023),d=hub+V(-.052,.019,.026);
 c=c+Y*(.014*open);d=d+Y*(.023*open);
 form({a,b,c,d,mix(c,d,1.27f)},{.021,.017,.013,.0105,.001},skin,Z,.96,28,28);
 Frame old=place(mix(c,d,.81f)+Z*.0098,(d-c).unit(),V(.51,-.86,0),Z);
 oval({},{.008,.0064,.0022},0xe1ae97,24);F=old;
}
void handover(){
 float approach=rampBridge(7.24,8.1),take=rampBridge(8,8.44),withdraw=rampBridge(8.46,8.96);
 V o=mix(V(-.33,1.21,.3),V(-.075,1.09,.308),approach);
 o=mix(o,V(-.062,1.012,.291),withdraw);
 auto old=place(o);roller();
 V offset=mix(V(.275,.903,.174)-o-V(.27,0,.02),V(0,0,0),take);auto grasp=place(offset);
 takeHandle(1-rampBridge(8.27,8.49));
 F=grasp;F=old;
 sleeve({.197,1.385,0},{.271,1.108,.068},o+offset+V(.27,0,.02));
 pinch(o+V(-.064-.29*withdraw,-.004-.035*withdraw,.003),-1,M(0xbf5843,WOOL));
}
void rolling(){
 auto back=place(drum());
 size_t start=sets[0].tri.size();
 roller();
 float theta=tearing()?peel()*TAU:(t<9?first():second())*.217/radius;
 for(size_t k=start;k<sets[0].tri.size();k++){
  auto &face=sets[0].tri[k];
  if(max({face.a.x,face.b.x,face.c.x})-F.o.x>.072)continue;
  for(V *v:{&face.a,&face.b,&face.c}){
   V u=*v-F.o;
   *v=F.o+V(u.x,u.y*cos(theta)+u.z*sin(theta),u.z*cos(theta)-u.y*sin(theta));
  }
 }
 gripHand();
 F=back;
 V w=drum()+V(.268,.01,.02);
 pipe(w,w+V(.35,-.11,.045),.035,t>=19?M(0xbf5843,WOOL):suit,32,.062);
 if(tearing()){
  grid([](float u,float v){return paper((u-.5)*.131,v*.244);},ivory,12,74);
  pinch(paper(-.051,0),-1,t>=19?M(0xbf5843,WOOL):suit);
 }
}
void action(){
 auto back=place({-.06,0,.14});
 if(clockTime<1.5){
  seed=477; garment();
  if(clockTime<.5){trousers();player(0);cuddle();}
  else{
   player(0);
   for(int s:{-1,1})sleeve({.197*s,1.385,0},{.253*s,1.114,.08},{.212*s,.844,.102});
  }
  transfer();F=back;return;
 }
 if(embrace()){
  trousers();seed=477;garment();player(0);cuddle();
  F=back;return;
 }
 if(t>=19){
  player(2);
  pipe(Y*1.43,Y*1.63,.058,flesh,30);
  form({Y*.89,Y*1.19,Y*1.402,Y*1.48},{.182,.17,.225,.082},0xb65239,X,.7,44,44);
  pipe(Y*1.448,Y*1.49,.084,ivory,34,.069);
  for(int sign:{1,-1})form({V(.18*sign,1.393,0),V(.249*sign,1.242,.077),V(.29*sign,1.21,.227)}, {.072,.067,.059},M(0xb65239,WOOL),Z,1,26,24);
  rolling();transfer();F=back;return;
 }
 if(t>=13.5&&t<16){pet();F=back;return;}
 if(t>=17.833){pet();}
 float dip=ramp(17.84,18.98)-.35*pickup();
 size_t begin=sets[0].tri.size();
 trousers();
 for(size_t n=begin;n<sets[0].tri.size();n++){
  auto &q=sets[0].tri[n];
  for(V *p:{&q.a,&q.b,&q.c}){
   float h=p->y;
   p->z+=dip*(.303*gauss((h-.51)/.25)-.041*smooth(sat(h)));
   p->y-=.50*dip*sat((h-.09)/.82);
  }
 }
 auto body=pose({-.035*dip,.948-.50*dip,-.028*dip},-.22*dip,.96*dip);
 place(-Y*.948);
 seed=477;garment();player(0);
 if(clockTime>=18.5){
  auto torso=F;F=body;
  for(int s:{-1,1}){
   V sh=torso.pt({.19*s,1.403,.024})-body.o;
   float reach=ramp(17.84,18.97);
   V w=mix(V(.211*s,.85,.096),V(-.15+.188*s,.153+.55*pickup(),.588+.021*s),reach);
   w=w+V(.063*s,.071,.068)*sin(reach*PI);
   w=sh+(w-sh).unit()*min(.567f,(w-sh).len());
   V v=(w-sh).unit(),away=V(.71*s,-.23,-1);
   V e=mix(sh,w,.53)+(away-v*v.dot(away)).unit()*sqrtf(max(.0001f,.305f*.305f-powf((w-sh).len()*.53,2)));
   sleeve(sh,e,w);
   V axis=V(-s*.92*reach,-1+.83*reach,.19*reach).unit(),up=V(axis.y*s,-axis.x*s,0).unit();
   supportedHand(w,w+axis*.049,axis,up);
  }
  F=back;return;
 }
 if(t>=12.5){
  for(int s:{1,-1}){
   V w(.205*s-.068*dip,.837,.109+.34*dip);
   sleeve({.195*s,1.396,0},{.262*s,1.09,.071},w);
   supportedHand(w,w+V(0,-.062,.017),-Y,X);
  }
 }
 if(t>=5.5&&t<7){
  if(clockTime>=7)supportedHand({-.212,.844,.102},{-.212,.782,.119},-Y,X);
  for(int s:{1,-1})if(s<0||clockTime<7)sleeve({.197*s,1.385,0},{.253*s,1.114,.08},{.212*s,.844,.102});
 }
 if(t>=2.25&&t<3){unroll();transfer();F=back;return;}
 if(t<3){
  float lift=span(.27,.9,1.15,1.35);
  V p=facePoint(-.052,1.139,.01)+V(.048,.052,.091)*lift;
  if(t>1.31)p=facePoint(.097-.21*span(1.32,1.74,1.8,2.07)-.204*ramp(2.1,2.47),1.128,.01+.06*beat(1.98,.11)+.15*ramp(2.45,2.93));
  pinch(p,1,suit);
  if(t<1.28)stroke3(p,p+V(-.012,-.009,.002),p+V(-.029,.003,.001),.0012,snow);
 }else if(t<5.5)applyTape();
 if(clockTime>=7&&clockTime<9)handover();
 if(t>=7&&t<12.5)rolling();
 if(t<12.5)transfer();
 F=back;
}

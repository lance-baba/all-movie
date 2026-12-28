void pet(){
 float j=sat((t-25.92)/.62),d=sat((t-20.96)/.56);
 float inAir=j*(1-j)+d*(1-d),crouch=beat(17.84,.145)+beat(21.555,.13);
 float h=.179+1.066*(j-d)+4.905*(.62*.62*j*(1-j)+.56*.56*d*(1-d))-.051*crouch+.0025*sin(t*6);
 float held=ramp(25.27,25.55)-ramp(20.99,21.29);
 float lean=span(19.08,19.61,20.15,20.64);
 V position((-.101-.07*ramp(13.45,14.55))*(1-j)+.094*d,h,.474*(1-j+d)-.023*lean-.122*(1-ramp(13.43,14.54)));
 float yaw=-.39*(1-j+d);
 auto prev=pose(position,yaw,.085*sin(7*t)*inAir,.05*lean-1.18*inAir);
 auto parent=place({0,-1.245,0});
 seed=305;auto &mesh=sets[0];
 // Split the existing kitten rig at the neck. Keep hair roots attached to the tail.
 static size_t headSize=0;
 if(!headSize){
  size_t first=mesh.tri.size();catFace();headSize=mesh.tri.size()-first;
  mesh.tri.resize(first);mesh.mat.resize(first);seed=305;
 }
 size_t start=mesh.tri.size();cat();
 mesh.tri.resize(mesh.tri.size()-headSize);mesh.mat.resize(mesh.tri.size());
 auto flex=[&](V p){
  V delta=p-F.pt({0,1.245,.244});float y=delta.dot(F.y),x=delta.dot(F.x);
  if(x>.044&&y<-.068){
   float f=sat((-y-.068)*4.6);
   p=p+F.x*(f*(.058*sin(5*t)+.25*(1-held)))+F.y*(f*.155*(1-held));
  }
  if(x<-.035&&y<-.045){
   p=p+F.y*(sat((-y-.045)*14)*(1-held)*(-.083+.05*crouch+.008*(x<-.133?1:-1)*sin(t*9)));
  }
  return p;
 };
 for(size_t k=start;k<mesh.tri.size();k++){
  auto &q=mesh.tri[k];q.a=flex(q.a);q.b=flex(q.b);q.c=flex(q.c);
 }
 if(held<1)for(int s:{-1,1}){
  float low=1.245-.154+.05*crouch+.051*held;
  V foot(.132,low,.248+s*.053);
  form({{.115,1.252,.245+s*.038},{.152,1.17,.25+s*.054},foot},{.041,.027,.019},pelt,X,1,16,12);
  oval(foot,{.032,.021,.025},snow,24);
 }
 pose({-.119+.032*lean,1.394-.014*lean,.264-.025*lean},
     mix(.28+.27*sin(t*3.7)+.64*ramp(13.94,14.9),1.035+.799*lean,held),
     -.17-.45*ramp(12.91,14.16)-.142*held+.123*sin(4*t),
     .09+.31*beat(14.79,.37)-.17*beat(13.29,.25)+.12*sin(t*5));
 seed=304;catFace();
 F=prev;
}
float first(){return ramp(7.37,8.78);}
float second(){return ramp(10.35,12.13);}
float peel(){return t>19?ramp(20.16,21.56):ramp(9.14,10.05);}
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
   .0043+.086*arrival+.037*exit+z+.007*(1-ramp(3.45,4.10))*sin(PI*sat((x+.127)/.115)));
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
 float drop=ramp(t>19?21.53:10,t>19?21.99:10.16);
 V p=a<0?V(x,radius*sin(a),radius*cos(a)):V(x-(t>=19?.61:.21)*(len-d), (t>=19?.55:1)*(len-d),.039+.45*(len-d));
 return drum()+p+Z*(.001+extra)+V(-.29,.06,.1)*drop;
}
void transfer(){
 seed=73;
 for(int j=0;j<435;j++){
  int side=j%2;
  float x=(side?1:-1)*R(.014,.114),y=R(1.029,1.214),a=R(-1.45,1.45),l=R(.007,.022),bow=R(-.006,.006);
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
    return drum()+V(dx,.040*sin(theta),-.040*cos(theta));
   }
   float flick=beat(1.62,.14)+beat(2.22,.15);
   return facePoint(xx+.009*flick*sin(j),yy+.013*flick*cos(j),.004+.003*sin(PI*f)+.005*flick);
  };
  for(int i=0;i<5;i++)pipe(point(i*.2),point((i+1)*.2),taken? .00076:.00061,taken?M(0x806b58):M(0xfff7e6,LIGHT),6,.00065,false);
 }
}
void pinch(V tip,int s,M cloth){
 V root=tip+V(.094*s,.016,.063);
 pipe(root,root+V(.29*s,-.05,.06),.036,cloth,32,.062);
 oval(root-V(.019*s,0,0),{.05,.036,.026},skin,26);
 for(int j=0;j<4;j++){
  float y=.012-j*.016;
  form({root+V(-.04*s,y,0),tip+V(.026*s+.005*s*j,y+.008,.016),tip+V(.004*s+.011*s*j,y,.008+.006*j)},
    {.011,.009,.007},skin,Y,1,20,20);
 }
 form({root,tip+V(.043*s,-.037,.029),tip+V(.009*s,-.009,.016),tip+V(.005*s,.001,.009)},{.02,.014,.01,.006},skin,Y,1,22,24);
}
void unroll(){
 float length=.026+.101*ramp(2.25,2.91);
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
 float release=ramp(4.01,4.34);
 pinch(strip(-.127,1.133)+V(-.18*release,0,.042*release),-1,suit);
 float press=span(3.41,3.67,3.71,4.13);
 pinch(strip(-.012-.086*press,1.133),1,suit);
}
void handover(){
 float approach=rampBridge(7.24,8.1),take=rampBridge(8,8.44),withdraw=rampBridge(8.46,8.96);
 V o=mix(V(-.33,1.21,.3),V(-.075,1.09,.308),approach);
 o=mix(o,V(-.062,1.012,.291),withdraw);
 auto old=place(o);roller();
 V offset=mix(V(.275,.903,.174)-o-V(.27,0,.02),V(0,0,0),take);auto grasp=place(offset);
 gripHand();
 F=grasp;F=old;
 sleeve({.197,1.385,0},{.302,1.112,.08},o+offset+V(.27,0,.02));
 pinch(o+V(-.069-.29*withdraw,0,.014),-1,M(0xbf5843,WOOL));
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
 float dip=ramp(17.84,19);
 size_t begin=sets[0].tri.size();
 trousers();
 for(size_t n=begin;n<sets[0].tri.size();n++){
  auto &q=sets[0].tri[n];
  for(V *p:{&q.a,&q.b,&q.c}){
   float h=p->y;
   p->z+=dip*(.238*gauss((h-.5)/.23)+.05*smooth(sat(h)));
   p->y-=.31*dip*smooth(sat((h-.1)/.75));
  }
 }
 pose({0,.948-.31*dip,.05*dip},-.33*dip,.63*dip);
 place(-Y*.948);
 seed=477;garment();player(0);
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
 if(t>=2.25&&t<3){unroll();F=back;return;}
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

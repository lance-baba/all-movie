float brush(){return span(.15,.56,.72,1.39);}
float carry(){return span(17.63,18.55,20.96,21.40);}
float lift(){return ramp(6.35,8.82);}
float slide(){return 1.021+.184*lift();}
V origin(){
 float reach=span(5.48,6.35,8.82,9.66);
 if(t>21){
  float u=ramp(23.21,23.85);
  return V(.23-.33*u,.76+.605*u+.022*beat(23.87,.12),.322);
 }
 return V(-.031+.27*(1-reach),slide()-(1-reach)*.244,.144-.07*(slide()-1.18)*(slide()-1.18)+radius-.0002+.18*(1-reach));
}
void lint(bool tool){
 seed=79;
 V o=origin();float travel=slide()-1.021;
 for(int i=0;i<(t>19.6?212:111);i++){
  float x=R(-.058,.058),y=R(1.04,1.19),l=R(.012,.032),a=R(-.67,.67),cur=R(-.005,.005);
  bool after=t>19.6;
  if(after){
   // A loose tuft in the shape of a paw print, the visual callback.
   int toe=i%9;
   float a=R(0,TAU),r=sqrtf(R());
   if(toe<4){x=.038+(toe-1.5)*.047+.015*cosf(a)*r;
     y=1.189-.025*abs(toe-1.5)+.018*sinf(a)*r;}
   else {x=.034+.065*cosf(a)*r;y=1.09+.037*sinf(a)*r+.014*cosf(a*3);}
   l*=.61;
  }
  bool collected=!after&&t>6.35&&y<slide();
  if(collected&&!tool)continue;
  float flying=span(.705,.974,1.02,1.85+.34*sin(i));
  auto point=[&](float f){
   float xx=x+cosf(a)*l*(f-.5)+cur*sin(f*PI);
   float yy=y+sinf(a)*l*(f-.5)+cur*(4*f*(1-f));
   if(collected){
    float theta=(slide()-yy)/radius;
    return o+V(xx,sinf(theta)*(radius+.00045),-cosf(theta)*(radius+.00045));
   }
   xx-=.031;
   float dist=flying*(.73+.27*cos(i*4.1));
   xx-=dist*(.05+.14*sinf(i*7));
   yy+=dist*(.038+.12*cosf(i*3));
   if(after&&yy>1.218)yy-=.036;
   return facePoint(xx,yy,.0016+.0008*sin(PI*f)+.13*dist);
  };
  for(int k=0;k<7;k++)pipe(point(k/7.f),point((k+1)/7.f),.00062,collected?M(0x987c68):snow,5,.00053,false);
 }
}
void arms(){
 if(t>=17.31&&t<21.68){
  float u=carry(),open=1-u;
  V a(-.137-.117*open,1.218-.309*open,.302+.082*open);
  V b(.116+.124*open,1.163-.24*open,.334+.036*open);
  sleeve({-.203,1.398,0},{-.23-.054*open,1.104-.077*open,.065+.031*open},a);
  sleeve({.205,1.394,0},{.239+.055*open,1.072-.063*open,.066+.061*open},b);
  supportedHand(a,a+V(.053,-.005,.033),V(.982,.19,0),V(-.19,.982,0));
  supportedHand(b,b+V(-.052,.019,.022),V(-.939,.342,0),V(.342,.939,0));return;
 }
 bool tool=(t>=5.41&&t<9.67)||t>23.1;
 V left(-.214,.824,.08);
 sleeve({-.205,1.392,0},{-.223,1.077,.027},left);
 supportedHand(left,left-Y*.059,-Y,X);
 if(tool){
  V o=origin();float angle=-(slide()-1.021)/radius;
  Frame m=place(o);
  unsigned before=sets[0].tri.size();roller();
  // Separate the rotating adhesive and core from the wire axle.
  auto spin=[&](V v){return V(v.x,v.y*cos(angle)-v.z*sin(angle),v.z*cos(angle)+v.y*sin(angle));};
  for(size_t k=before;k<sets[0].tri.size();k++){
   auto &face=sets[0].tri[k];
   if(max({face.a.x,face.b.x,face.c.x})-F.o.x>.072)continue;
   for(V *v:{&face.a,&face.b,&face.c})*v=F.o+spin(*v-F.o);
  }
  gripHand();F=m;
  V wrist=o+V(.275,.011,.02);
  sleeve({.205,1.388,0},{.306,1.005+.26*(o.y-1.18),.058},wrist);
 }else{
  float u=brush();
  V wrist=mix(V(.214,.825,.097),V(.138,1.148,.166),u)+V(-.245,.024,.006)*ramp(.68,1.093)*(1-ramp(1.12,1.72));
  sleeve({.205,1.39,0},{.268-.11*ramp(.69,1.19)*(1-ramp(1.24,1.72)),1.063,.116},wrist);
  V axis=V(-u,-1+u*.93,0).unit();
  supportedHand(wrist,wrist+axis*.062,axis,V(axis.y,-axis.x,0));
 }
 lint(tool);
}
void pet(){
 float j=sat((t-17.92)/.62),d=sat((t-20.96)/.56);
 float inAir=j*(1-j)+d*(1-d),crouch=beat(17.84,.145)+beat(21.555,.13);
 float h=.179+1.066*(j-d)+4.905*(.62*.62*j*(1-j)+.56*.56*d*(1-d))-.051*crouch+.0025*sin(t*6);
 float held=ramp(18.27,18.55)-ramp(20.99,21.29);
 float lean=span(19.08,19.61,20.15,20.64);
 V position(-.171*(1-j)+.094*d,h,.474*(1-j+d)-.023*lean);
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
     mix(.28+.27*sin(t*3.7)+.64*ramp(13.54,14.4),1.035+.799*lean,held),
     -.17-.45*ramp(12.91,14.16)-.142*held+.123*sin(4*t),
     .09+.31*beat(14.79,.37)-.17*beat(13.29,.25)+.12*sin(t*5));
 seed=304;catFace();
 F=prev;
}
void action(){
 if(t<0)return;
 auto old=place({-.06,0,.14});
 trousers();
 float hug=span(18.38,18.76,20.79,21.23),nod=beat(18.65,.124);
 auto top=pose({0,.948+.005*cos(t*4)-.060*nod+.008*beat(10.7,.25),0},.06*sin(t*2.44),.025+.092*hug+.12*beat(17.91,.29)+.09*beat(21.21,.22));
 place(-Y*.948);seed=477;garment();youth();arms();
 if(t>=12.15&&t<21.83){
  float weight=ramp(17.93,18.50)-ramp(21.01,21.49);
  F.o=mix(top.o,F.o,weight);
  F.x=mix(X,F.x,weight).unit();F.y=mix(Y,F.y,weight).unit();F.z=F.x.cross(F.y);
  pet();
 }
 F=old;
}

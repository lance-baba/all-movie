// Original portrait in metres. Eyes are curved inlays, not screen-space sprites.
float faceZ(float x,float y){
 float z=.094f-1.73f*(y+.009f)*(y+.009f)-3.7f*x*x;
 return z+.011*gauss(x/.007)*gauss((y+.026)/.016);
}
V front(float x,float y,float r=.001){return {x,y,faceZ(x,y)+r};}
M hair(0x292434),line(0x241723),flesh(0xffc5a1,SKIN);
void lockOfHair(V start,V mid,V tip,float w,int col){
 auto strand=[&](float u,float v){
  V center=mix(mix(start,mid,v),mix(mid,tip,v),v);
  V tangent=mix(mid-start,tip-mid,v).unit(),n=(center-Y*.04).unit();
  V axis=tangent.cross(n).unit();
  float r=w*powf(sat(1-v),.63)*(.85+.45*sin(PI*v));
  return center+axis*(u*r)+n*(r*.47*(1-u*u));
 };
 for(int j=0;j<10;j++){
  float x=j*.2-1;
  M tone=M(col).scale(j==0||j==9?.44:j==3?1.42:1);
  for(int k=0;k<14;k++){
   float f=k/14.f,g=(k+1)/14.f;
   quad(strand(x,f),strand(x+.2,f),strand(x+.2,g),strand(x,g),tone);
  }
 }
}
void player(){
 bool mom=false,dad=false;
 float look=.79-.5*S(41,42)+.14*sin(2*t);
 float smile=.02+.35*B(1,.8)-.46*B(3.6,1.5)-.36*B(14.5,2)+.39*B(22,2)+.72*S(36,39)-.52*B(40.6,.46);
 float puzzled=1-smile;
 float nod=.5*B(3.2,.28)+.31*B(41.7,.4);
 float blink=.98*(B(1.4,.094)+B(3.5,.075)+B(6.2,.1)+B(13,.08)+B(38.7,.1)+B(42.8,.086));
 float open=(1-sat(blink))*(1-.23*smile+.27*B(3,.3)+.19*B(40.5,.4)),hug=0;
 auto save=pose({},0,0);
 vector<float> widths={.005,.043,.061,.074,.081,.085,.086,.081,.065,.042,.001};
 grid([&](float a,float b){
  float u=a*TAU,y=-.108+.247*b,x=spline(widths,b)*sinf(u);
  float z=faceZ(x,y);
  float side=sqrtf(max(0.f,cosf(u)));
  if(cosf(u)>=0)z=mix(-.003f+.059f*gauss(b/.2),z,1-powf(1-side,3));
  else z=-.003+.059f*gauss(b/.2)+.106*cosf(u)*sinf(PI*pow(b,.75f));
  return V(x,y,z);
 },flesh,112,64);
 for(int s:{-1,1}){
  oval({s*.081,-.019,.002},{.016,.028,.013},flesh,28);
  oval({s*.085,-.019,.012},{.008,.017,.004},0xd78877,24);
  auto lid=[&](float u,float v,float r=0){
   float p=2*u-1,y=.002+.003*p, h=sqrtf(max(.0f,1-p*p));
   y+=h*mix(-.004f,.001f+open*(.021f*v-.010f),sat(open*5));
   return front(s*(.036+p*.019),y,.0016+r);
  };
  grid([&](float u,float v){return lid(u,v);},0xfff7eb,40,8);
  float gaze=.005+.003*B(3.1,.4)-.005*S(40.9,41.75);
  float cx=.035*s+gaze,cy=.002-.0042*(look+hug)-.002*nod;
  for(int i=0;i<144;i++)for(int j=0;j<80;j++){
   float u=(i+.5f)/144,v=(j+.5f)/80;
   V q=lid(u,v);
   float dx=q.x-cx,dy=q.y-cy,d=sqrtf(dx*dx+.78f*dy*dy);
   if(d>.0108f)continue;
   int col=d>.0091||d<.0049?0x1a131e:dy>.001?0x412432:dy>-.004?0x895038:0xe99e46;
   if(hypotf(dx+.003,dy-.004)<.0024||hypotf(dx-.004,dy+.004)<.001)col=0xffffff;
   auto cell=[&](int a,int b){return lid(a/144.f,b/80.f,.00045);};
   quad(cell(i,j),cell(i+1,j),cell(i+1,j+1),cell(i,j+1),M(col,col==0xffffff?LIGHT:PLAIN));
  }
  for(int i=0;i<28;i++){
   float u=i/28.f,v=(i+1)/28.f;
   auto edge=[&](float k){return lid(k,1,.001);};
   pipe(edge(u),edge(v),.0006+.00125*sin(u*2.54),line,7,.0006+.00125*sin(v*2.54),false);
   if(i>10&&open>.14)pipe(lid(u,0,.001),lid(v,0,.001),.00042,0x6a3840,6);
   auto brow=[&](float k){return front(s*(.012+.045*k),.020+.006*sinf(2.73*k)+.009*puzzled*(s>0?1:-.19)-.005*k+.004*smile+.008*B(3,.45),.002);};
   pipe(brow(u),brow(v),.0025*(1-.86*u),line,8);
  }
  V edge=lid(1,1,.001);
  stroke3(edge,edge+V(.004*s,.002,0),edge+V(.006*s,.005,-.001),.00134,line);
  for(int i=0;i<3;i++){
   float x=s*(.042+.004*i);
   pipe(front(x,-.019),front(x+.002,-.014),.00044,0xe99288);
  }
 }
 stroke3(front(.002,-.026),front(-.005,-.034,.002),front(.001,-.034,.002),.00084,0x984f49);
 float mouth=.019*speech;
 auto lip=[&](float u,float v){
  float x=u*2-1;
  return front(x*(.015+.007*smile),-.055+x*x*(.008*smile-.002*puzzled)+(.1-v)*mouth*(1-x*x),.0014);
 };
 grid(lip,0x6d2833,30,9);
 if(mom)for(int j=0;j<30;j++)pipe(lip(j/30.f,.92),lip((j+1)/30.f,.92),.00145,0xbd6460,8);
 if(mouth>.004)grid([&](float u,float v){return lip(u,.15*v)+Z*.0005;},ivory,24,4);
 for(int i=0;i<30;i++)pipe(lip(i/30.f,0),lip((i+1)/30.f,0),.00096,0x592330,8);
 // Tapered indigo locks, a swept fringe and a moving part.
 oval({0,.042,-.042},{.101,.12,.091},hair,54);
 oval({0,.088,0},{.096,.083,.094},hair,56);
 seed=192;
 for(int s:{-1,1})for(int j=0;j<11;j++){
  float a=j*.21;float l=R(-.055,-.012);
  lockOfHair({s*.054,.124,0},{s*(.115-.016*a),.087,R(-.068,.069)},
   {s*(.086+R(-.007,.02)),l,.057-.064*a},R(.016,.029),0x322838);
 }
 for(int i=-9;i<=9;i++){
  float k=i/9.f,d=i<2?-1:1;
  float z=.111-.069*k*k;
  lockOfHair({.019,.149,-.022},{k*.094,.16,z+.008},
   {k*.092+d*.006+.003*sin(t*3+i),.021+.033*abs(k)+R(-.023,.026),z+.005},R(.017,.032),i%3==0?0x433242:0x312738);
 }
 F=save;
}
void cuff(V shoulder,V elbow,V wrist){
 V dir=(wrist-elbow).unit();
 form({shoulder,mix(shoulder,elbow,.55),elbow,mix(elbow,wrist,.49),wrist},
 {.072,.067,.064,.054,.037},knit,Z,.97,33,37,.003);
 pipe(wrist-dir*.044,wrist,.042,rib,32,.037);
 for(int j=0;j<6;j++)pipe(wrist-dir*(.042-j*.006),wrist-dir*(.041-j*.006),.042-j*.00072,knit,26);
}
void grasp(V centre,float width,V approach,float tilt){
 // Thumb and index oppose each other. Wrist lies towards negative X.
 auto back=pose(centre,tilt,0);
 V root(-.135,.036,.006);
 form({root-X*.018,root,{-.081,.037,.003},{-.057,.032,0}},
  {.024,.033,.048,.027},flesh,Z,.57,28,28);
 for(int i=0;i<4;i++){
  float x=-.009-i*.019,z=-width-i*.003;
  float y=.002+.009*i;
  form({{-.083-.01*i,.034,.006-.013*i},{x-.025,.039,-.028},{x,.027+y,z-.008},{x+.008,y+.006,z},{x+.01,y,z+.002}},
    {.012,.0105,.009,.0086,.006},flesh,X,.98,22,22);
  oval({x+.011,y+.009,z-.007},{.005,.005,.0015},0xf4b698,16);
 }
 form({{-.101,.036,.022},{-.058,.027,.047},{-.022,.016,width+.012},{-.005,.01,width},{.004,.006,width-.001}},
  {.018,.015,.013,.01,.006},flesh,Y,1,24,22);
 oval({-.006,.012,width+.008},{.008,.005,.002},0xf0b594,18);F=back;
}
void actor(){
 float lower=S(3.1,7.28)-S(36.31,40.72);
 V head(-.321+.05*lower-.011*sin(2.6*t),.327-.115*lower+.022*B(3,.38)+.033*S(41.1,42.3)+.005*sin(t*3),.196+.031*lower);
 float yaw=.81+.2*lower-.53*B(3.35,.53)-.39*B(41.8,.49);
 float pitch=.47+.085*sin(3*t)+.11*lower-.15*S(41,42.5);
 auto f=pose(head,yaw,pitch,-.11+.113*B(3,.22)-.1*B(43,.51));
 player();F=f;
 V neck=head+V(-.081,-.096,-.012);
 pipe(neck,head+V(0,-.034,-.022),.055,flesh,28);
 pipe(neck-X*.058,neck+X*.028,.081,rib,34);
 V shoulder(-.505,.158,.316);
 form({{-.985,.158,.19},{-.72,.163,.213},{-.549,.179,.21},neck},{.134,.154,.143,.086},knit,Z,.92,35,34,.004);
 V home(-.252,.048,.283);
 float pick=1-S(1.49,2.3)+S(39.55,40.57);
 float use=S(6.78,8.18)-S(16.46,17.11),scope=S(16.65,17.57)-S(38.94,39.56);
 V contact=mix(home,nutPos()+Y*(.002+.026*(1-pick)),pick);
 contact=mix(contact,rulerTip()+rulerDir()*.326+Y*.008,use);
 contact=mix(contact,handle()+V(-.012,.019,.058),scope);
 contact.y+=.035*B(2.15,.39)+.031*B(39.7,.41);
 float angle=-.3*scope+.15*use-.16*S(40.31,41.6);
 V wrist=contact+V(-.135,.036,.006+.135*angle);
 V elbow=mix(wrist,shoulder,.56f)+V(-.049,0,.116);
 elbow.y=max(.069f,wrist.y*.79f);
 cuff(shoulder,elbow,wrist);
 grasp(contact,.025+.008*(1-pick)+.013*B(40.2,.36),X,angle);
}

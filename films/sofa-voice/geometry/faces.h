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
void player(int id){
 bool dad=false,mom=id==2,son=id==0;int who=role;
 auto actor=actors[who];float say=syllable[who],other=sat(abs(actor.look)*1.48);
 float look=actor.down*2.21;
 float smile=actor.smirk;
 float puzzled=1-smile;
 float nod=say*(.28+.25*sin(10*t))+.15*pulse(3.57,who*2)-.71*reaction();
 float tilt=(mom?-.044:.034)+.04*pulse(4.26,2*who)+.049*say*sin(t*4+who)+.119*reaction();
 float yaw=actor.look+.028*pulse(3.89,who)+.091*reaction();
 float pitch=actor.down+.068*nod-.53*actor.lean;
 float blink=0;
 for(float x=1.64+1.56*who;x<302;x+=3.57+.71*sin(x*5.637))if(abs(x-t)<.4)blink+=beat(x,.081);
 if(!who&&night&&(cue("Sleeper")||cue("SleepTalk")||cue("Whisper")))blink=1-.097*accent(168.25,.31);
 if(cue("Stare")||cue("Thought"))blink+=accent(175.24,.08)+accent(41.1,.088);
 float open=(1-sat(blink))*(1-.24*smile+.07*puzzled+.22*reaction()),hug=0;
 Frame save=pose({-.066*sin(tilt),1.615+.002*sin(t*3)-.008*nod-.007*look,.036+pitch*.069},yaw,pitch,tilt);
 vector<float> widths={.005,.043,.061,.074,.081,.085,.086,.081,.065,.042,.001};
 grid([&](float a,float b){
  float u=a*TAU,y=-.108+.247*b,x=spline(widths,b)*sinf(u);
  float z=faceZ(x,y);
  float side=sqrtf(max(0.f,cosf(u)));
  if(cosf(u)>=0)z=mix(-.003f+.059f*gauss(b/.2),z,1-powf(1-side,3));
  else z=-.003+.059f*gauss(b/.2)+.106*cosf(u)*sinf(PI*pow(b,.75f));
  return V(x,y,z);
 },flesh,72,42);
 for(int s:{-1,1}){
  oval({s*.081,-.019,.002},{.016,.028,.013},flesh,28);
  oval({s*.085,-.019,.012},{.008,.017,.004},0xd78876,16);
  auto lid=[&](float u,float v,float r=0){
   float p=2*u-1,y=.002+.003*p, h=sqrtf(max(.0f,1-p*p));
   y+=h*mix(-.004f,.001f+open*(.021f*v-.010f),sat(open*5));
   return front(s*(.036+p*.019),y,.0016+r);
  };
  grid([&](float u,float v){return lid(u,v);},0xfff7eb,40,8);
  float gaze=(.0077*actor.look+.001*sin(2.54*t));
  float cx=.035*s+gaze,cy=.002-.0042*(look+hug)-.002*nod;
  for(int i=0;i<80;i++)for(int j=0;j<40;j++){
   float u=(i+.5f)/80,v=(j+.5f)/40;
   V q=lid(u,v);
   float dx=q.x-cx,dy=q.y-cy,d=sqrtf(dx*dx+.78f*dy*dy);
   if(d>.0108f)continue;
   int col=d>.0091||d<.0049?0x1a131e:dy>.001?0x412432:dy>-.004?0x895038:0xe99e46;
   if(hypotf(dx+.003,dy-.004)<.0024||hypotf(dx-.004,dy+.004)<.001)col=0xffffff;
   auto cell=[&](int a,int b){return lid(a/80.f,b/40.f,.00045);};
   quad(cell(i,j),cell(i+1,j),cell(i+1,j+1),cell(i,j+1),M(col,col==0xffffff?LIGHT:PLAIN));
  }
  for(int i=0;i<28;i++){
   float u=i/28.f,v=(i+1)/28.f;
   auto edge=[&](float k){return lid(k,1,.001);};
   pipe(edge(u),edge(v),.0006+.00125*sin(u*2.54),line,7,.0006+.00125*sin(v*2.54),false);
   if(i>10&&open>.14)pipe(lid(u,0,.001),lid(v,0,.001),.00042,0x6a3840,6);
   auto brow=[&](float k){return front(s*(.012+.045*k),.020+.006*sinf(2.73*k)+.009*puzzled*(s>0?1:-.19)-.005*k+.004*smile+.006*reaction(),.002);};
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
 // The approved head tilt and gesture still use the body track.
 // Only jaw aperture follows the recorded dialogue.
 float mouth=voice[who]*.0184f;
 if(!who&&night&&cue("Sleeper"))mouth=.005+.0035*sin(2.7*now);
 if(!who&&cue("Stare"))mouth+=.004*accent(175.14,.31);
 auto lip=[&](float u,float v){
  float x=u*2-1;
  return front(x*(.015+.007*smile),-.055+x*x*(.008*smile-.002*puzzled)+(.1-v)*mouth*(1-x*x),.0014);
 };
 grid(lip,0x6d2833,30,9);
 if(mom)for(int j=0;j<30;j++)pipe(lip(j/30.f,.92),lip((j+1)/30.f,.92),.00145,0xbd6460,8);
 if(mouth>.004)grid([&](float u,float v){return lip(u,.15*v)+Z*.0005;},ivory,24,4);
 for(int i=0;i<30;i++)pipe(lip(i/30.f,0),lip((i+1)/30.f,0),.00096,0x592330,8);
 if(dad){
  for(int s:{-1,1}){
   V c(.036*s,.002,.112);
   ring(c,X,Y,.029,.0023,0x34272b,48);
   pipe(c+X*(.029*s),{s*.085,-.001,.005},.0023,iron);
   for(int i=0;i<12;i++)pipe(front(s*.002*i,-.039-.00025*i,.002),front(s*(.002*i+.009),-.045-.00036*i,.002),.0017,0x4f4140);
   stroke3(front(.043*s,-.033),front(.048*s,-.047),front(.045*s,-.06),.00075,0xc37e65);
  }
  pipe({-.008,.005,.112},{.008,.005,.112},.0022,iron);
  oval({0,.093,-.02},{.102,.076,.104},0x514643,42);
  for(int k=-12;k<13;k++){
   float r=k/12.f;
   lockOfHair({-.04,.131,-.05},{r*.103,.161,.081},{.093*r,.088-.093*powf(abs(r),4),.086-.058*r*r},.024,k%3?0x4c4242:0x746969);
  }
  for(int s:{1,-1})oval({s*.082,.046,-.013},{.017,.062,.061},0x978781,32);
  F=save;return;
 }
 if(who==2) {
  // A dark tied bun with a saffron scarf, short side curls and thin circular glasses.
  M brown(0x261d26),rim(0x442334), ochre(0xb97321);
  oval({0,.058,-.042},{.107,.116,.103},brown,48);
  oval({0,.042,-.078},{.099,.124,.063},brown,44);
  oval({.021,.151,-.086},{.07,.064,.067},brown,42);
  ring({.02,.121,-.073},X,Z,.062,.009,ochre,36);
  for(int side:{-1,1}){
   for(int j=0;j<17;j++){
    float q=j/16.f;
    V root(-.025,.147,.001);
    V mid(side*(.064+.032*q),.124,.112-.121*q);
    V tip(side*(.082+.012*q),.029-.046*q,.056-.114*q);
    lockOfHair(root,mid,tip,.021,j%3?0x2d2125:0x433039);
   }
   for(int j=0;j<9;j++){
    float q=j/8.f;
    lockOfHair({-.027,.149,.025},{.026f*side,.119,.115},{(.082f-.04f*q)*side,.022f+.049f*q,.064f+.035f*q},.021,j%3?0x352129:0x493239);
   }
   V c(.037*side,.0004,.103);
   ring(c,X,Y,.030,.00185,rim,42);
   pipe(c+X*(.03*side),V(.089*side,.009,.012),.0016,rim,8);
   oval({.084*side,-.037,.021},{.006,.008,.005},ochre,16);
   oval({.084*side,-.049,.021},{.005,.007,.005},ivory,14);
   lockOfHair({side*.072,.089,.026},{side*.108,.028,.028},{side*.08,-.047,.042},.012,0x3d2522);
  }
  stroke3({-.009,.002,.103},{0,.009,.105},{.009,.002,.103},.0017,rim,.0017,9);
  F=save;return;
 }
 if(mom){
  // Shoulder-length chestnut hair, parted fringe, loose strands and simple studs.
  oval({0,.055,-.045},{.102,.116,.102},0x452c29,64);
  form({{0,.132,-.021},{0,.072,-.047},{0,-.045,-.086},{.002,-.151,-.113},{0,-.207,-.138}},
   {.076,.105,.112,.118,.102},0x402828,X,.47,64,55);
  for(int side:{-1,1}){
   float s=side;
   for(int j=0;j<13;j++){
    float k=j/12.f;
    V a(-.022,.155,-.005),b(s*(.078+.013*k),.114,.048-.091*k),
      c(s*(.096+.021*k),.015,.026-.08*k),
      d(s*(.085+.036*k),-.109,.055-.111*k),
      e(s*(.108+.038*k)+.005*sin(4*t+j),-.196-.019*cos(2*j),.087-.145*k);
    M col(j%4==0?0x52312a:j%3?0x422628:0x643e30);
    form({a,b,c,d,e},{.024,.025,.015,.014,.0006},col,Z,.62,10,24);
    form({b+X*(.012*s),c+X*(.009*s),d+X*(.01*s),e},{.001,.0016,.001,.0002},0x865340,Z,.64,6,16);
   }
   for(int j=0;j<14;j++){
    float u=j/13.f;
    V root(-.032,.148,.018),mid(s*(.024+.051*u)-.008,.132,.104-.032*u);
    V tip(s*(.002+.085*u)-.006,.04+.022*sin(u*4)-.016*u+.008*cos(j*5),.109-.048*u*u);
    lockOfHair(root,mid,tip,.018,j%3?0x492927:0x58322b);
   }
   for(int j=0;j<3;j++)
    lockOfHair({s*.071,.084,.065},{s*.099,.012,.061},{s*(.075+.005*j),-.118-.013*j,.092},.006,0x5d392b);
   oval({s*.083,-.04,.036},.0055,brass,20);
   ring({s*.083,-.051,.037},X,Y,.008,.0015,brass,32);
  }
  F=save;return;
 }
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
 if(id==3){
  oval({0,.119,0},{.124,.092,.132},0x163753,48);
  oval({0,.087,.109},{.116,.012,.091},0x123054,40);
  oval({0,.09,.112},{.114,.009,.091},0xffb520,40);
  for(int i=0;i<3;i++)box({.016*i-.016,.13,.133},{.011,.027-i*.006,.004},0xffae18);
 }
 F=save;
}

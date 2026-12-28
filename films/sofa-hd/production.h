// ST60-P02. The seat is one continuous woven surface. The clean area lives
// in its own coordinate frame even after the entire cushion is carried away.
const int PAD=23,PRINT=24,STEEL=22;
Frame seatSpace,flowerSpace;
float progress,clean,wet,handZ;
V printColor(int col){return rgb(col);}
void detail(int&k,V &c,V &n,V p){
 if(k==PAD){
   V q=p-seatSpace.o;
   float x=q.dot(seatSpace.x),y=q.dot(seatSpace.y),z=q.dot(seatSpace.z);
   float fuzz=.0029*(N(x*207,z*212)-.5)+.0022*sin(25*z);
   float stripe=1-smooth(sat((abs(x+fuzz)-.084)/.009));
   float revealed=smooth(sat((progress-z+.009)/.017));
   float cover=smooth(sat((-.178-z+fuzz)/.017))*smooth(sat((z+.255-fuzz)/.028));
   float top=smooth(sat((y-.018)/.025));
   float area=clean*stripe*revealed*smooth(sat((z+.192)/.018));
   float boundary=max(area,cover*clean)*top;
   V dye=rgb(0x51bf93)*(.98+.07*sin(21*x)*sin(35*z));
   float grime=fb(11*x+5,z*13,4);
   V old=rgb(cue("Answer")||cue("Rule")?0xab7150:0x818278)*(.79+.37*grime);
   c=c*mix(old,dye,boundary)*(1-.31f*wet*area);
   float warp=sin(2800*x+.33*sin(110*z)),weft=sin(2630*(z+y*.8));
   c=c*(.92+.044*warp*weft+.115*(N(841*x,819*z+832*y)-.5)+.056*grime);
   k=PLAIN;
 }else if(k==PRINT){
   V q=p-flowerSpace.o;
   float x=q.dot(flowerSpace.x),y=q.dot(flowerSpace.y);
   int row=int(floor((y+.047f)/.095f));x+=row*.055;
   x=x-.11*roundf(x/.11);y=y-row*.095;
   float a=atan2f(y,x),r=hypotf(x,y);
   c=rgb(r<.010?0x974528:r<.031+.0075*cos(6*a)?0xfff5cc:r>.042&&r<.046?0xe59b2d:0xf7b53f);
   k=LINEN;
 }else if(k==STEEL){
   c=c*(.948f+.116f*N(p.y*440,p.x*32));k=METAL;
 }
}
float advance(){
 return .081+.28*S(9.64,11.76)-.278*S(11.77,12.42)+.313*S(12.43,14.03);
}
V nozzle(){
 float z=-1.448+advance()*1.292;
 return V(.004*sin(4*t),.487-.012*powf(sat((z+1.06)/.146),3)+.114*(1-S(8.94,9.66))+.071*S(13.92,14.32),z);
}
void padMesh(){
 seatSpace=F;
 // The padded lip and the rear return share the same material coordinates.
 auto geo=[&](float a,float b){
   auto sp=[](float x){return abs(x)<.000001?0.f:copysignf(powf(abs(x),.406),x);};
   float x=sp(cosf(a))*sp(cosf(b)),z=sp(sinf(a))*sp(cosf(b)),h=sp(sinf(b));
   float wrinkle=(sin(x*39+.7*z)+.6f*sin(21*z-x))*powf(abs(z),9)*.018;
   V p(x*1.02f,.105f*h*(1+wrinkle-.113*gauss(h*5.6)),.358f*z);
   if(!lobby&&h>0){
      float sink=.005*beat(10.91,2.82)*gauss((p.z-nozzle().z-1.241)/.056)*gauss(p.x/.135);
      sink+=.005*span(21.46,22.9)*gauss((p.z-handZ-1.241)/.083)*gauss(p.x/.072);
      p.y-=sink;
   }
   return p;
 };
 grid([&](float u,float v){return geo(TAU*u,(v-.5f)*PI);},M(V(1),PAD),112,42);
 for(float b:{-.27f,.27f}){
   for(int j=0;j<148;j++)pipe(geo(j*TAU/148,b),geo((j+1)*TAU/148,b),.0037,M(V(.49),PAD),7,-1,false);
 }
}
float liftBack(){return .99*hold(25.06,26.02,27.67,28.65)+.032*beat(25.94,.13)-.014*beat(25.11,.064);}
void seating(){
 float back=liftBack();
 progress=t<9.7?-2.f:t<11.81?nozzle().z+1.241:t<13.55?.256:.306;
 clean=t<9.7||cue("Answer")||cue("Rule")?0:1;wet=1-S(20.65,21.62);
 handZ=-1.193+.066*sin(6.1*t);
 auto f=place({0,.384,-1.241});padMesh();F=f;
 pads(back);
}
void throwPillow(V p,float yaw,float pitch,float roll){
 auto f=pose(p,yaw,pitch,roll);flowerSpace=F;
 auto sheet=[](float a,float b,float d){
   float bulge=(1-a*a)*(1-b*b);
   return V(.193*a*(1+.077*b*b),.188*b*(1+.07*a*a),d*(.003+.086*powf(sat(bulge),.64)+.005*sin(21*a+8*b)*bulge));
 };
 for(int s:{-1,1})grid([&](float u,float v){return sheet(2*u-1,2*v-1,s);},M(0xfabe48,PRINT),36,30);
 for(int s:{-1,1})for(int i=0;i<38;i++){
  float a=i/19.f-1, b=(i+1)/19.f-1;
  pipe(sheet(s,a,0),sheet(s,b,0),.0045,0xb75628);
  pipe(sheet(a,s,0),sheet(b,s,0),.0045,0xb75628);
 }
 F=f;
}
// Hard parts use bevelled, continuous superellipsoids. Sizes are full dimensions.
void smoothBox(V p,V size,M m,float power=.19,int res=28){
 auto g=[&](float x){return abs(x)<.000001f?0.f:copysignf(powf(abs(x),power),x);};
 grid([&](float u,float v){
  float a=u*TAU,b=PI*(v-.5f);
  return p+V(g(sin(a))*g(cos(b)),g(sin(b)),g(cos(a))*g(cos(b)))*size*.5;
 },m,res,res/2);
}
const M porcelainBlue(0x116272),rubySwitch(0xe76a33),frost(0xefeadd),ink(0x142f3e),clearPoly(0xf4faff,GLASS);
void hose(vector<V> track,float radius=.019){
 vector<float> widths(track.size(),radius);form(track,widths,ink,Y,1,14,58);
 for(int i=1;i<60;i++){
  float q=i/60.f;
  pipe(spline(track,q-.0029),spline(track,q+.0029),radius+.0017,M(0x355362),12,-1,false);
 }
}
// Top of the handle is the character's grasp anchor.
void cleaner(V grip,float angle,float level=0,bool packed=true){
 auto restore=pose(grip,angle,0);
 smoothBox({0,-.227,0},{.397,.137,.242},porcelainBlue,.266,48);
 smoothBox({0,-.271,0},{.395,.034,.237},ink,.244,32);
 smoothBox({0,-.161,0},{.112,.209,.21},porcelainBlue);
 smoothBox({0,-.081,0},{.207,.042,.165},frost);
 for(int s:{-1,1}){
  float x=.121*s;
  smoothBox({x,-.143,0},{.144,.18,.204},M(0x83abb0),.26);
  smoothBox({x,-.084,-.004},{.151,.073,.213},frost,.31);
  smoothBox({x,-.114,.017},{.119,.035,.194},porcelainBlue,.36);
  smoothBox({x,-.195,.102},{.133,.098,.018},M(0x628596),.202);
  float fill=s<0?.043:(.002f+.048*level);
  smoothBox({x,-.238+fill*.5,.115},{.117,fill,.007},s<0?M(0x8bdbec):M(0x916247),.18);
  panel({x,-.194,.121},X*.13,Y*.098,clearPoly);
  for(int i=0;i<4;i++)box({x-.036,-.225+.021*i,.125},{.027,.002,.002},frost);
  for(int a:{-1,1})pipe({x+a*.062,-.231,.124},{x+a*.062,-.152,.124},.002,silver);
 }
 pipe({-.092,0,0},{.092,0,0},.016,ink,26);
 for(int i:{-1,1}){
  pipe({.088*i,0,0},{.098*i,-.075,0},.0135,porcelainBlue,20);
  oval({.088*i,0,0},.015,ink,18);
  oval({.137*i,-.289,.041},{.029,.012,.036},dark,16);
 }
 pipe({0,-.099,.105},{0,-.099,.112},.022,ink,22);
 pipe({0,-.099,.112},{0,-.099,.116},.016,rubySwitch,22);
 for(int i=-3;i<=3;i++)box({.009*i,-.148,.108},{.004,.025,.006},ink);
 pipe({0,-.216,.088},{0,-.216,.161},.039,ink,22,.028);
 ring({0,-.216,.128},X,Y,.036,.004,rubySwitch,28);
 if(packed){
  hose({{0,-.216,.158},{.091,-.282,.171},{.194,-.23,.159},{.222,-.132,.091},{.215,-.081,-.027},{.182,-.099,-.121},{.06,-.139,-.142},{-.062,-.141,-.138},{-.199,-.145,-.12},{-.221,-.071,-.029}},.014);
  pipe({-.218,-.204,.032},{-.218,-.03,.01},.021,ink,18);
  smoothBox({-.218,-.038,0},{.051,.047,.135},porcelainBlue);
  smoothBox({-.218,-.016,.004},{.054,.026,.149},M(0x97bfc2));
 }
 F=restore;
}
void wash(){
 V p=nozzle();
 auto prev=place(p);
 // Rubber lips, tapered intake, single-sided transparent shroud over the stream.
 const V d=V(0,.71,.7042).unit(),n=d.cross(X);
 V a(0,.005,0),end=a+d*.161;
 auto skinPoint=[&](float v,float x,float offset){
   return a+d*(.16*v)+X*(x*(.092-.064*powf(v,.61)))+n*offset;
 };
 for(int s:{-1,1}){
  pipe({-.093,.003,.012*s},{.093,.003,.012*s},.004,ink,12);
  V edge=skinPoint(0,s,0);
  pipe(edge,skinPoint(1,s,0),.006,porcelainBlue,16);
  grid([&](float x,float y){return skinPoint(y,s,(x-.5)*.026);},silver,3,14);
 }
 grid([&](float x,float y){return skinPoint(y,x*2-1,y*.005-.008);},M(0xc4e0df),16,24);
 float flow=hold(10.06,10.59,11.51,11.98)+.58*hold(12.5,12.86,13.46,13.97);
 float lead=S(10.06,10.59)+S(12.5,12.95)-S(11.95,12.39);
 float tail=S(11.47,11.94)+S(13.45,13.98)-S(11.95,12.39);
 if(flow>.012 && lead>tail){
  grid([&](float u,float v){
    float x=u*2-1;
    float q=mix(tail,lead,v)+.072*sin(x*12+t*13)*flow+.037*sin(31*x+t*11);
    return skinPoint(sat(q),x*(.942f+.029f*sin(v*14+u*7)),.0006+.003*v);
  },t<12?M(0x875237):M(0xb39774),31,22);
  for(int i=0;i<43;i++){
   float v=fmodf(t*1.83f+hash2(i,11),1.f);
   float x=.86*(2*hash2(i,3)-1)+.066*sin(v*9+t*12+i);
   if(v<lead&&v>tail)oval(skinPoint(v,x,.006),V(.0017,.0027,.0028)*(.43+hash2(i,28)),i%3?M(0xedc696):M(0x6d452c),8);
  }
 }
 grid([&](float x,float y){return skinPoint(y,x*2-1,.0115+.005*y);},clearPoly,12,18);
 for(int s:{-1,1})pipe(skinPoint(.027,.92*s,.013),skinPoint(.95,.87*s,.016),.0018,ivory,8);
 pipe(end-d*.018,end+d*.067,.034,porcelainBlue,32,.026);
 pipe(end+d*.009,end+d*.022,.034,rubySwitch,26);
 V hdir=V(0,.335,.943).unit(),hub=end+d*.051;
 pipe(hub,hub+hdir*.189,.022,ink,28);
 oval(hub,.028,porcelainBlue,20);
 pipe(hub+hdir*.153,hub+hdir*.184,.027,sea,24);
 smoothBox(hub+hdir*.038+Y*.022,{.021,.009,.043},rubySwitch,.31);
 V cent=hub+hdir*.096;
 V inward=V(-1,-.13,0).unit();
 V f=inward.cross(hdir).unit();
 V b=hdir.cross(f).unit();
 // Back of the hand is above the horizontal suction wand.
 V up=hdir.cross(X).unit();
 float angle=.48+.115*sin((t-9.84)*3.32);
 f=-X*cosf(angle)-up*sinf(angle);b=-up*cosf(angle)+X*sinf(angle);
 V wrist=cent-f*.082-b*.039;
 insert(2,1,wrist,f,b,GRAB,{.86,.56,.52});
 hose({hub+hdir*.176,hub+hdir*.302,hub+V(-.008,.036,.428),hub+V(.07,-.19,.611),hub+V(.26,-.528,.711)});
 if(t<10.f)for(int i=0;i<68;i++){
  float v=fmodf(hash2(10,i)+t*3.72f,1.f);
  V pos=V(0,.065,.051)+V(.16*(hash2(i,3)-.5),-.064,-.144)*v;
  oval(pos,.0017,M(0xa9e8ff),6);
 }
 F=prev;
}
// A prop coupon with a simple 50 denomination. No reproduction of a banknote.
void fifty(V p,float turnZ){
 auto restore=pose(p,-.21,.16,turnZ);
 auto note=[](float x,float y,float z=0.f){return V(x,y,z+.0038*cos(27*x)+.035*x*y);};
 grid([&](float x,float y){return note((x-.5)*.158,(y-.5)*.077);},M(0x9fcfb3),12,4);
 const M outline(0x236456);
 for(int j:{-1,1}){
  for(int i=0;i<14;i++){
    float x=(i-7)*.0104;
    pipe(note(x,.033*j,.0007),note(x+.0104,.033*j,.0007),.001,outline,6);
  }
  pipe(note(j*.0728,-.033,.001),note(j*.0728,.033,.001),.001,outline,6);
 }
 oval(note(-.032,0,.001),{.024,.025,.001},M(0xcbe5c6),26);
 ring(note(-.032,0,.0025),X,Y,.021,.0012,outline,30);
 auto segment=[&](float x,float y,float u,float v){pipe(note(x,y,.002),note(u,v,.002),.00245,outline,10);};
 for(int j:{-1,1})segment(.042+.009*j,-.016,.042+.009*j,.016);
 for(int j:{-1,1}){
  segment(.033,.016*j,.051,.016*j);
  segment(.003,.016*j,.021,.016*j);
 }
 segment(.003,0,.021,0);segment(.003,0,.003,.016);segment(.021,-.016,.021,0);F=restore;
}
void mobile(V p,int dir,float angle){
 auto f=pose(p,angle,-.1f,dir*-.125);
 smoothBox({}, {.079,.157,.014},M(0x0d2534),.145);
 smoothBox({0,0,.006},{.078,.156,.01},M(0x336472),.143);
 smoothBox({-.016,.046,.012},{.038,.049,.006},dark,.165);
 for(int i=0;i<2;i++){
  V v(-.021,.056-.021*i,.018);
  pipe(v-Z*.006,v,.0084,iron,18);
  ring(v,X,Y,.0081,.0012,silver,20);
  oval(v+Z*.001,.0045,M(0x132652,METAL),12);
 }
 oval({-.005,.045,.018},.003,ivory,12);F=f;
}
void talk(int id,int side){
 V a=faceCenter(id)+chest[id].x*(.117*side)+chest[id].z*.017-Y*.021;
 V front=chest[id].z.unit(),out=chest[id].x.unit()*side;
 float f= (id==0&&cue("Phone"))?S(36.8,37.38):1.f;
 V p=a-Y*(.36*(1-f))+front*(.214*(1-f));
 float ang=actors[id].turn+side*1.24;
 mobile(p,side,ang);
 V w=p+out*.036-Y*.082+front*.026;
 reach(id,side,w,Y-front*.38,-out-front*.09,PHONE,1,out*.9-Y-front*.17);
}
V throwAt(float k){
 return {-.047,.585+.182*k,-1.136+.063*k};
}
// Parked upright by the sofa. The motor housing is the target of Zhou’s double take.
void stickVacuum(){
 auto keep=pose({-1.334,.01,-.997},.43,-.121);
 smoothBox({0,.033,0},{.279,.063,.151},ink,.28);
 pipe({-.114,.043,.061},{.114,.043,.061},.022,rubySwitch);
 pipe(Y*.038,Y*.188,.036,porcelainBlue,22);
 pipe(Y*.151,Y*1.105,.021,chrome,24);
 for(int j=0;j<3;j++)pipe(Y*(.946+j*.037),Y*(.979+j*.037),.027,j==1?rubySwitch:ink,24);
 pipe(Y*1.05,Y*1.23,.071,M(0x7b979f),32);
 pipe(Y*1.05,Y*1.081,.073,ink,32);
 pipe(Y*1.22,Y*1.28,.085,rubySwitch,32);
 pipe(Y*1.276,Y*1.364,.082,ink,32);
 for(int j=0;j<8;j++)pipe(Y*(1.291+j*.009),Y*(1.294+j*.009),.084,porcelainBlue,28);
 form({V(-.047,1.328,0),V(-.128,1.333,0),V(-.177,1.291,0),V(-.161,1.167,0),V(-.022,1.119,0)},{.027,.024,.021,.021,.032},ink,Z);
 F=keep;
}
void opening(){
 float retract=S(1.92,2.86),stow=S(4.7,5.9);
 float pass=S(.03,.93)-.85*S(2.18,3.07);
 float nod=.136*beat(3.16,.24)+.14*beat(7.22,.24);
 actor(0,{-.372,0,-.377},.536,.547f-.064*retract-.382*S(7.55,8.41),.052+.314*beat(1.8,.8)+.42*S(7.68,8.54)+nod,.38+.48*beat(7.74,.82),.09*pass+.175*S(7.7,8.55));
 actor(2,{.368,0,-.328},-.54,-.48+.36*stow,.021+.21*beat(2.71,.6)+.42*S(5.5,6.57),.63,.064+.081*pass);
 V h(-.122+.019*sin(1.43*t)-.103*retract,1.054+.061*S(.12,1.26)+.122*beat(2.41,.26)-.106*retract-.149*stow,-.03+.071*pass);
 cleaner(h,.03+.1*retract);
 propGrip(0,1,h);
 V bill(.123-.103*pass+.051*retract,1.151+.052*pass-.278*S(4.33,4.89),.077-.138*retract);
 if(t<4.91){
   fifty(bill,.119*sin(4*t)-.09);
   reach(2,-1,bill+V(.192,-.024,.011),-X+Y*.033,-Z,PINCH);
 }else{
   float a=S(4.905,5.69);
   reach(2,-1,V(.301,.893,-.116)+V(-.156,.311,-.211)*a,(-X*.45-Y*.77-Z*.6).unit(),X*.69-Y*.36+Z*.23,POINT,a);
 }
 idle(2);idle(0);
}
void sold(){
 float move=S(18.75,20.97);
 if(cue("Ask")||cue("Sold")){
  float look=cue("Ask")?S(14.23,14.85):1;
  actor(2,{.325+.62*move,.008*sin(move*12),-.475+.59*move},-.31+1.1*move,-.41*look+.44*move,.42*(1-look)-.05*look+.1*move,.44+.49*beat(15.88,.91)+.31*move,.24*(1-look)+.048);
  if(cue("Sold")){
   V c(.061+.504*move,.836+.127*S(18.1,19.14)+.017*sin(16*move),-.153+.462*move);
   cleaner(c,.16+.721*move,.94);
   propGrip(2,-1,c);
  }
  idle(2);
 }else{
  actor(0,{-.37,0,-.449},.32,.23-1.141*S(16.86,17.65),.412-.268*S(16.85,17.75),.076,.324-.209*S(16.87,17.77));
  idle(0);
 }
}
void insertAction(){
 if(cue("Uncover")){
  float a=S(8.62,9.41);
  V p=throwAt(0)+V(-.446,.326,.236)*a;
  throwPillow(p,-.035,-1.442+.453*a,-.157*a);
  insert(0,-1,p+V(-.217,.042,.049),X,-Y,CUP,{-.75,.74,.161});
  if(t>9.1)wash();
 }else if(cue("Nozzle")||cue("Water"))wash();
 else if(cue("Stripe")){
   float y=.509+.113*(1-S(21.16,21.64))+.085*S(22.18,22.59);
   float s=S(21.41,21.93)-S(21.93,22.42);
   V p(-.168+.192*s,y,handZ);
   insert(0,-1,p,V(1,0,-.25).unit(),-Y,FLAT,{-.773,.714,.459});
 }else if(cue("Under")){
   float a=liftBack();float h=1-S(24.45,24.98);
   auto save=pose({0,.727+.442*a,-1.526+.068*a},0,-.14+.19*a,-.145*a);
   Frame pad=F; F=save;
   for(int s:{1,-1}){
    float away=1-S(24.44+(s<0?.12:0),24.95+(s<0?.08:0));
    V w=pad.pt({s*(.183+.088*away),.285+.113*away,.006+.046*away});
    V f=(pad.z-pad.x*(.22*s)-pad.y*.11).unit();
    insert(1,s,w,f,-pad.y,EDGE,{.07+s*.31,.94,.27},1-away);
   }
 }else if(cue("Hide")){
   float a=S(29.89,30.49),b=S(30.74,31.68);
   V p=throwAt(0)+V(-.317,.239,.254)*(1-a)+V(.467,.403,.235)*b;
   throwPillow(p,.067,-1.416f+.916*b+.242*(1-a),.16-.22*b);
   if(t<31.1)insert(0,-1,p+V(-.208-.39*S(30.48,31.1),.028+.127*S(30.4,31),.084),X,-Y,CUP,{-.75,.74,.361});
   if(t>30.28)insert(1,1,p+V(.217+.386*(1-S(30.29,30.81)),.006,.001),-X,-Y,CUP,{.95,.73,.38});
 }
}
void passCushion(){
 float a=S(47.66,49.04);
 V p(.132-.269*a,1.112+.106*sin(PI*a)+.061*beat(49.48,.21),.082-.013*beat(49.53,.2));
 throwPillow(p,.1-.235*a,-.568+.371*a,.178-.36*a);
 insert(0,1,p+V(-.202,-.064,.035),X,Y,CUP,{-.8,-.292,-.6});
 insert(1,-1,p+V(.199+.242*S(48.98,49.85),-.051,.018),-X,Y,CUP,{.92,-.337,-.488});
}
void homeLife(){
 float at=beat(23.07,.212)+beat(28.56,.188);
 if(cue("Panic")||cue("Realize")){
   float tilt=cue("Panic")?S(23.24,24.33):S(27.8,28.74);
   actor(0,{-.357,0,-.521},.64f,.334+.16*tilt,.55-.63*tilt+.093*at,.046+.184*tilt,.268-.157*tilt);
   idle(0);
 }else if(cue("Suggest")||cue("Sell")||cue("Lend")){
   actor(0,{-.317,0,-.484},.483,.557-.313*S(32.8,34.22),.028+.273*S(32.7,34.05)-.17*S(35.8,36.43),.135,.097);
   actor(1,{.349,0,-.415},-.487,-.55+.426*beat(35.12,.42),-.047+.258*beat(35.14,.47),.628,.107);
   float offer=S(35.03,36.29);
   V p(.446+.064*offer,1.104+.015*pulse(2.6,.05),-.118);
   throwPillow(p,.247,-.155,.257);
   reach(1,1,p+V(.181,-.08,-.063),-X*.331+Z,Y*.035-X,CUP);
   if(t<34.44){
    reach(1,-1,p+V(-.192,-.056,.022),X*.26+Z,X,CUP);
   }else{
    V cell(.21-.255*offer,1.046+.175*offer,-.021+.034*offer);
    mobile(cell,-1,-.51+.58*offer);
    reach(1,-1,cell+V(-.038,-.087,.029),Y,Z*(-1),PHONE);
   }
   idle(0);idle(1);
 }else if(cue("Phone")||cue("Bargain")){
   float bright=S(42.06,42.76);
   actor(0,{-.363,0,-.481},.156,.114-.371*beat(41.98,.37)+.21*bright,.061+.29*beat(37.24,.486)-.087*bright,.114+.642*bright,.034,.036);
   talk(0,-1);idle(0);
 }else if(cue("Answer")||cue("Rule")){
   float turn=S(39.67,40.8);
   actor(2,{2.16,0,.684},.153,.32-.697*turn,.21-.279*turn+.141*beat(46.44,.4),.754,.023,-.039);
   talk(2,1);
   if(cue("Answer")){
     float loop=S(39.68,40.37)-S(40.4,41.64);
     V knot(2.039+.041*loop,1.092+.157*loop,.939+.031*loop);
     for(int k=0;k<5;k++)ring(knot-Y*.093+Z*(.0062*k),X,Y,.094+.002*sin(k*4),.0034,ink,36);
     pipe(knot-X*.091-Y*.13,knot-X*.033-Y*.69,.0037,ink,9);
     propGrip(2,-1,knot+Z*.015);
   }
   if(cue("Rule"))reach(2,-1,V(2.128,1.134,.934)+Y*(.178*S(45.77,46.46))+X*(.021*sin(17*t)*span(46.25,47.23)),Y*.99+Z*.06-X*.13,X*.67+Z*.63,POINT);
   idle(2);
 }else if(cue("Decoy"))passCushion();
}
float outStep(){return .57*S(51.68,52.94)+.43*S(52.94,53.66);}
void elevator(){
 float door=S(50.81,52.31);
 doors(door);
 if(cue("Measure")){
   actor(2,{1.447,0,.443},-.714,-.36+.23*u,-.293+.621*S(54.2,55.44)-.32*S(55.49,56.22),.146,.007,-.117);
   idle(2);return;
 }
 float a=outStep(),g=S(55.76,56.67);
 float r=.041*sin(3.3*t)*(.3+.7*a)-.089*beat(53.21,.16)+.038*beat(53.51,.2)+.023*g;
 float dx=-.048*a+.077*g;
 float z=-.487+.872*a-.05*beat(53.19,.19);
 float dy=.021*sin(13.6*a)+.076*beat(53.13,.147)-.026*beat(53.4,.13)-.018*S(57.84,58.45)+.004*sin(t*4);
 V c(dx,1.106+dy,z);
 V ax(sin(r),cos(r),0),az(cos(r),-sin(r),0);
 clean=1;wet=0;progress=.306;
 auto old=place(c,ax,Z,az);
 padMesh();F=old;
 for(int id=0;id<2;id++){
   int s=id?1:-1;
   float peek=(.212+.07*g)*S(51.8,53.3)+.038*beat(53.41,.2);
   V root(s*(.247+.112*a+.031*g)+dx,.017*sin(12*a+.42*s)-.016*beat(53.34,.17),z-.304);
   actor(id,root,-s*.18,.17*s+.28-.22*id,.053+.281*beat(53.22,.32)-.113*g,id?.41:.18+.44*g,.04+beat(53.25,.26)*.082,-s*peek,-.81);
   for(int arm:{-1,1}){
      float h=arm==s?-.155f+.028f*s:.22f+.045f*s;
      V grasp=c+ax*h+az*(s*.351f);
      if(arm==s){
       V w=grasp+az*(s*.027)-Z*.014;
       reach(id,arm,w,Z-az*(s*.104),-az*s,EDGE,.99,V(s*.92,-.75,-.43));
      }else{
       V w=grasp-az*(s*.211)-Z*.131;
       reach(id,arm,w,az*s-ax*.18,Z,FLAT);
      }
   }
 }
}
void play(){
 if(lobby){elevator();return;}
 seating();stickVacuum();
 if(t<8.58|| (t>14.29&&t<20.66)){
    throwPillow(t<8.58?throwAt(0):V(-.569,.578,-1.196),.017,-1.439,.174);
 }
 if(frame<103)opening();
 else if(frame<172||cue("Stripe")||cue("Under")||cue("Hide"))insertAction();
 else if(frame<248)sold();
 else homeLife();
}

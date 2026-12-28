const M redSkin(0xdf2526,ENAMEL),greenSkin(0x91b834,ENAMEL),meat(0xffdc84),cut(0xffecbb),shadeGold(0xcf8431);
// Kitchen island in front of the gas range. A thin mat catches the peel.
void dish(V p,float r,M glaze){
 auto f=place(p,X*r,Y*r,Z*r);
 home::lathe({{0,.008},{.51,.007},{.56,.001},{.63,.002},{.65,.027},{.81,.065},{1,.142},{.998,.174},{.968,.18},{.795,.107},{.65,.069},{0,.065}},glaze,78);
 ring(Y*.178,X,Z,.975,.012,gilt,68);ring(Y*.101,X,Z,.779,.006,blue,68);
 F=f;
}
void counter(){
 for(int j:{-1,1})for(int k:{-1,1})box({.66*j,-.46,.265*k},{.072,.92,.072},kOak);
 box(-Y*.071,{1.56,.094,.59},walnut);
 box(-Y*.029,{1.667,.058,.699},M(0xbc8757,OAK));
 box({0,-.032,.349},{1.662,.009,.003},gilt);
 for(int i=-4;i<=4;i++)box({0,.0004,.081*i},{1.65,.00035,.00049},M(0x794130));
 for(auto p:{redDock,limeDock})dish(p-Y*p.y,.122,p.x<0?M(0x166273,ENAMEL):M(0xf0d19a,ENAMEL));
 dish(testPiece-Y*testPiece.y,.103,M(0xeee3c9,ENAMEL));
 // Leave two reference slices on the saucer when the top one is lifted.
 for(int j=0;j<2;j++){
  V p=testPiece-Y*(.014-.007*j)+X*(j?-.008:.009);
  pipe(p-Y*.0035,p+Y*.0035,.035,cut,42);
  ring(p,X,Z,.034,.0036,redSkin,40);
  ring(p+Y*.0035,X,Z,.008,.0015,shadeGold,26);
 }
 dish({.28,0,.185},.103,blue);
 auto q=pose({-.565,0,.08},-.19,0);
 for(int i=0;i<18;i++)for(int k=0;k<25;k++){
  int z=(i%4>1)+(k%4>1);box({-.105+.012*i,.003,-.153+.012*k},{.0121,.006,.0121},M(z==2?0x207789:z?0x95b5ab:0xfbe7bd,LINEN));
 }
 for(int k=-12;k<=11;k++)pipe({k*.009,.003,.136},{k*.009,.002,.153+.006*sin(1.3*k)},.0013,ivory,6);
 auto m=place({0,.006,.018});home::lathe({{0,0},{.043,0},{.053,.012},{.057,.112},{.051,.112},{.049,.017},{0,.013}},M(0x15434c,ENAMEL),50);
 ring(Y*.112,X,Z,.054,.002,gilt);
 ring({-.053,.066,0},X,Y,.032,.006,blue,38);
 cylinder(Y*.078,.049,.009,M(0x673922),.05);
 pipe({.012,.022,0},{.078,.187,.019},.0033,silver,12);oval({.076,.179,.019},{.006,.019,.004},silver,12);
 F=m;F=q;
 // A recipe notebook with cotton binding, cloth tab and flour smudges.
 q=pose({.621,.008,.096},.18,0);
 box({}, {.25,.014,.315},blue);
 box({0,.017,0},{.241,.025,.297},ivory);
 for(int j=0;j<8;j++)box({-.003,.009+j*.0025,.149},{.229,.00047,.001},M(0xd8ba90));
 box(Y*.035,{.252,.012,.315},sea);
 box({-.077,.042,0},{.013,.002,.317},golden);
 for(int k=0;k<13;k++)ring({-.124,.017,-.134+k*.022},X,Y,.028,.0017,gilt,16);
 for(int k=0;k<8;k++){float a=k*TAU/8;oval({.017+.036*sin(a),.042,.036*cos(a)},{.014,.001,.013},ivory,9);}
 oval({.017,.042,0},{.012,.002,.012},golden,16);F=q;
 // Baked loaf and oats at the edge of the shot.
 dish({-.707,0,-.168},.118,ivory);
 for(int i=0;i<3;i++){
  V v(-.746+.041*i,.036+.011*(1-abs(i-1)),-.174+.034*(i%2));oval(v,{.047,.031,.064},M(0xc57b32,WOOD),24);
  for(int j=-1;j<=1;j++)stroke3(v+V(-.024,.024,j*.026-.007),v+V(0,.038,j*.028),v+V(.023,.025,j*.026+.009),.0027,flour,.0019);
 }
 for(int i=0;i<53;i++){
  V p=V(-.652,.0005,-.127)+V(R(-.112,.142),.00038,R(-.067,.177));
  oval(p,V(.002,.0009,.0013),i%2?flour:kOak,6);
 }
}
void machine(){
 if(t<50.41)return;
 auto q=place(carriage());
 const M enamel(0x118889,ENAMEL),trim(0xffb332,ENAMEL);
 // Suction cup, steel foot and stand
 V base=V(-.094,0,0);
 auto a=place(base);
 home::lathe({{0,0},{.086,0},{.085,.007},{.074,.011},{.071,.021},{.062,.032},{0,.032}},dark,52);
 ring(Y*.014,X,Z,.073,.003,silver);
 home::lathe({{0,.026},{.067,.026},{.065,.036},{.041,.055},{0,.056}},enamel,60);F=a;
 beam({-.151,.049,0},{.079,.049,0},.033,.034,enamel);
 box({-.038,.065,0},{.235,.008,.022},trim);
 form({{-.125,.05,0},{-.174,.063,0},{-.203,.103,0},{-.205,.158,0},{-.203,.181,0}},{.026,.023,.016,.015,.021},enamel,Z,1.03,22,20);
 pipe({-.24,.18,0},{-.167,.18,0},.022,enamel,24);
 for(float x:{-.24f,-.18f})pipe({x,.18,0},{x+.01,.18,0},.023,silver,24);
 pipe({-.213,.184,.011},{-.213,.211,.039},.0065,brass,16);oval({-.213,.21,.042},.012,golden,14);
 V pivot(-.102,.046,.068),tip=leverTip()-carriage();
 pipe(base+Y*.045,pivot,.009,iron,16);
 pipe(pivot,tip,.005,silver,12);oval(tip,{.024,.012,.013},golden,22);
 // Lead screw with thread advancing one pitch every turn.
 V shaft=spindle()-carriage(),hub=shaft-X*.283;
 pipe(hub,shaft-X*.04,.0067,silver,16);
 for(int i=0;i<30;i++)ring(hub+X*(.007+i*.0081),Y,Z,.007,.0011,i%2?iron:chrome,12);
 pipe(shaft-X*.053,shaft-X*.044,.015,dark,24);
 for(int j=0;j<3;j++){
  V v=Y*(.006*cos(rotation()+TAU*j/3))+Z*(.006*sin(rotation()+TAU*j/3));
  pipe(shaft-X*.047+v,shaft-X*.021+v,.002,silver,10,.0007);
 }
 V knob=gripLoc()-carriage(),ankle=knob+X*.041;
 pipe(hub-X*.009,hub+X*.012,.015,trim,25);beam(hub,ankle,.015,.008,enamel);
 pipe(ankle,knob-X*.042,.008,silver,22);pipe(knob-X*.034,knob+X*.034,.016,walnut,26);
 oval(knob-X*.032,{.012,.016,.016},kOak,16);ring(knob+X*.032,Y,Z,.015,.002,trim,24);
 // Spring-loaded follower tracks the round shoulder of the fruit.
 V p=V(-.006,.078,.029);
 float r=sat(1-powf((shaft.x+.006)/.048,2));
 V shoe(-.006,.176,.019+.036*sqrtf(r));
 shoe.z=mix(.045f,shoe.z,span(74.5,98.75)+span(123.5,148.1));
 pipe(p-X*.023,p+X*.022,.011,iron,16);
 for(int j=0;j<9;j++)ring(p+X*(j*.003-.012),Y,Z,.012,.0011,silver,16);
 beam(p,shoe,.011,.012,enamel);
 pipe(shoe-X*.012,shoe+X*.013,.0065,silver,12);
 box(shoe+Y*.003,{.023,.006,.006},dark);
 for(int s:{-1,1})pipe(shoe+X*(s*.012),shoe+V(s*.012,.014,-.004),.0035,chrome,9);
 beam(shoe+V(-.012,.014,-.004),shoe+V(.012,.014,-.004),.005,.002,silver);
 // Flip the cutter through a quarter turn around the base hinge.
 float angle=(1-knife())*1.55;
 auto mount=pose({.044,.074,0},0,angle);
 V c=Y*.106;
 pipe(-X*.018,X*.018,.012,gilt,20);
 beam({},Y*.058,.014,.013,enamel);beam(Y*.055,Y*.093,.0032,.013,silver);
 for(int j=0;j<4;j++)ring(c+X*(j*.003-.005),Y,Z,.0132,.0019,j==3?iron:silver,38);
 ring(c+X*.006,Y,Z,.0132,.0014,brass,42);
 beam(c-Y*.013,c-Y*.05,.013,.002,silver);
 pipe(c-Y*.05-X*.007,c-Y*.013-X*.007,.0013,iron,8);

 for(int j=0;j<16;j++){
  float a=TAU*j/16;V h=Y*cos(a)+Z*sin(a);
  pipe(c+h*.013-X*.004,c+h*.012-X*.007,.0012,silver,6,.00012);
 }
 box({.002,.062,.015},{.019,.017,.023},enamel);
 pipe({0,.065,.016},{0,.065,.047},.006,silver,12);
 oval({0,.065,.047},.013,trim,18);F=mount;
 F=q;
}
float shape(float s){return .054*powf(max(.0001f,1-s*s),.45f)*(1+.088*s);}
void whole(V centre,bool red,float turn,float peel,float lean){
 // Polar axis along X. Lenticels, stem and leaf rotate with the fruit.
 auto a=pose(centre,0,turn,lean);
 M skin=red?redSkin:greenSkin;
 auto pt=[&](float u,float v){
  float h=u*2-1,b=v*TAU;
  float r=shape(h)*(.988f+.021f*cosf(b*5)*h*h);
  return V(h*.045,r*cos(b),r*sin(b));
 };
 int n=50,m=35;
 for(int i=0;i<m;i++){
  float u=float(i)/m,v=float(i+1)/m;
  for(int j=0;j<n;j++){
   float phi=j*1.f/n;
   bool bare=v>1-peel;
   float colour=.88+.082*sin(5*phi*TAU+u*3)+.043*cos(19*phi*TAU);
   M color=bare?meat.scale(.81+.12*cos(phi*TAU*4)):skin.scale(colour);
   quad(pt(u,phi),pt(v,phi),pt(v,phi+1.f/n),pt(u,phi+1.f/n),color);
  }
 }
 for(int j=0;j<124;j++){
  float u=.22+.74*hash2(j,10),v=hash2(j,78);if(u>1-peel)continue;
  V p=pt(u,v);oval(p,.00072,j%3?0xffc65c:0x992820,5);
 }
 if(peel<.05f){
  stroke3({.041,0,0},{.056,-.002,.004},{.064,-.009,.005},.0024,walnut,.0016,9);
  grid([&](float u,float v){return V(.052+.012*sin(PI*u)+.003*v,-.002-.034*u,.011*(v*2-1)*sin(PI*u)+.004*u);},M(0x387348,LEAF),12,5);
 }
 F=a;
}
// Cut fruit is a single continuous helical solid. A moving cut front reveals
// the outer wall and two faces. Adjacent turns separate when the hands part.
void spiral(){
 float stretch=extension(),rotationAngle=rotation();
 auto save=place(ribbonCentre());
 V x=ribbonAxis(),y=Z.cross(x),z=Z;
 const int n=468;float loops=10.65;
 float passed=clamp((spindle().x+.045f-.044f)/.09f,0.f,1.f);
 if(t>148.4)passed=1;
 float start=1-passed;
 auto corner=[&](float s,int idx){
  float h=s*2-1,theta=(s*loops)*TAU+rotationAngle;
  float dx=.0445*h+(idx==0||idx==3?-.00372:.00372);
  float ext=stretch*(s-.5);
  float radius=idx>=2?max(.017f,shape(h)*.97f):.0134f;
  V bow=z*(.012*sinf(PI*s)*sat(stretch/.18));
  return x*(dx+ext)+(y*cosf(theta)+z*sinf(theta))*radius+bow;
 };
 if(passed>0){
  V prev[4];for(int j=0;j<4;j++)prev[j]=corner(start,j);
  for(int i=1;i<=n;i++){
   float s=mix(start,1.f,i*1.f/n);V next[4];
   for(int j=0;j<4;j++)next[j]=corner(s,j);
   for(int j=0;j<4;j++){int k=(j+1)%4;quad(prev[j],prev[k],next[k],next[j],j==2?meat:(j==0?shadeGold:cut));}
   if(i==1)quad(prev[0],prev[1],prev[2],prev[3],cut);
   if(i==n)quad(next[0],next[1],next[2],next[3],cut);
   for(int j=0;j<4;j++)prev[j]=next[j];
  }
 }
 F=save;
}
void peeling(bool red){
 float progress=sat(((red?cranks(true):cranks(false))*.15f/18-.005)/.093f);
 if(progress<.001)return;
 float duration=red?146:96;
 float retire=S(duration-3.4,duration-2.95);
 int count=260;
 auto position=[&](float u,float side){
  float dist=progress*(1-u);
  float q=dist*TAU*8.2;
  float height=max(0.f,.18f-dist*.89f);
  height*=1-retire;
  float free=sat(height/.19f);
  V foot(.022+sin(q)*(.057-.022*free),0,.098+.042*cos(q));
  if(!red)foot.x-=.128;
  foot.y=.006+.00053*q+.002*cos(q*1.3);
  V start(-.006,.176,.053);
  V p=mix(foot,start,free)+V(.011*sin(q*1.8),-.007*cos(q*2),.018*cos(q+.8))*free;
  return p+V(.006*sin(q),.004*cos(q),.005*cos(q))*side;
 };
 auto state=place(carriage());
 grid([&](float u,float v){return position(u,2*v-1);},red?redSkin:greenSkin,count,1);
 grid([&](float u,float v){return position(u,2*v-1)-Y*.00086;},meat,count,1);
 F=state;
}
void apples(){
 float a=cranks(false),b=cranks(true);
 float g=sat((a*.15/18-.005)/.092),r=sat((b*.15/18-.005)/.092);
 whole(greenPos(),false,a*TAU,g,(1-on(69.82,71.54,99.11,100.13))*1.571);
 if(t<133.57)whole(redPos(),true,b*TAU,r,(1-S(119.54,120.8))*1.571);
 else {
  V p=spindle();
  float front=min(.045f,.044f-p.x);
  if(front>-.045){
   auto restore=place(p);
   for(int i=0;i<32;i++){
    float u=-.045+(front+.045)*i/32,v=-.045+(front+.045)*(i+1)/32;
    auto cone=[](float x,float a){return V(x,cos(a)*shape(x/.045),sin(a)*shape(x/.045));};
    for(int j=0;j<36;j++){
     float d=j*TAU/36,e=d+TAU/36;
     quad(cone(u,d),cone(v,d),cone(v,e),cone(u,e),u<-.006-p.x?redSkin:cut);
    }
   }
   F=restore;
  }
  pipe(p-X*.046,p+X*.046,.0115,flour,27);
  for(float dx:{-.017f,.007f,.02f})oval(p+V(dx,.002,.0106),V(.007,.003,.0016),walnut,10);
  pipe(p+X*.045,p+V(.064,.004,0),.002,walnut,10);
  spiral();
 }
 peeling(true);peeling(false);
 auto f=pose(samplePos(),0,sampleTilt(),0);
 pipe(-Y*.003,Y*.003,.035,cut,42);ring({},X,Z,.035,.003,redSkin,40);
 ring(Y*.003,X,Z,.008,.0015,shadeGold,26);F=f;
}

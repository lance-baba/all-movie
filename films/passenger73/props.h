const M graphite(0x252a30,METAL),ivory(0xd4d8d1,CONCRETE),black(0x10161e),orange(0xf69720,CONCRETE),oxide(0xa6391b,CONCRETE),silver(0x909da1,METAL),deep(0x38526a,METAL),rubber(0x151916),foil(0xc0904e,METAL);
const M ice(V(1.6,3.5,5),LIGHT),amber(V(5,1.51,.19),LIGHT),scarlet(V(5,.08,.025),LIGHT),mint(V(.09,2.2,1.4),LIGHT);
M dynamic(M v,int code){v.k=code;return v;}
V radial(float x){return {cosf(x),sinf(x),0};}
void cyl(V p,float r,float l,M m,int n=40){
 pipe(p-Z*l*.5f,p+Z*l*.5f,r,m,n);
}
void flange(V p,float r,float t,M m,int n=56){ring(p,X,Y,r,t,m,n);}
void bolts(V p,float r,int n,float s){
 for(int i=0;i<n;i++){V k=p+radial((i+.5f)*TAU/n)*r;cyl(k,s,s*.72,silver,6);cyl(k+Z*(s*.39),s*.47f,s*.1f,black,6);}
}
void plate(V p,float w,float h,float t,M m,float b=.06){
 b=min(b,min(w,h)*.44f);
 V q[]={V(-w*.5f+b,h*.5f,0),V(w*.5f-b,h*.5f,0),V(w*.5f,h*.5f-b,0),V(w*.5f,-h*.5f+b,0),V(w*.5f-b,-h*.5f,0),V(-w*.5f+b,-h*.5f,0),V(-w*.5f,-h*.5f+b,0),V(-w*.5f,h*.5f-b,0)};
 for(int i=0;i<8;i++){V a=q[i]+p,d=q[(i+1)%8]+p;tri(p,a,d,m);quad(a,d,d-Z*t,a-Z*t,m);tri(p-Z*t,d-Z*t,a-Z*t,m);}
}
void vent(V p,float w,float h,int n){
 plate(p,w,h,.035,graphite,.022);
 for(int j=0;j<n;j++)box(p+V(0,(j+.5f-n*.5f)*h/n,.006),{w*.91f,h*.55f/n,.018},silver);
}
void stripe(V p,int n,float w,float h){
 panel(p,X*w,Y*h,graphite);
 for(int i=0;i<n;i++)panel(p+X*((i+.5f-n*.5f)*w/n)+Z*.002,X*(w*.52/n),Y*h+X*(w*.48/n),orange);
}
void conduit(V a,V b,float r,M m){
 pipe(a,b,r,m,10);
 for(float t:{.09f,.28f,.75f,.91f})pipe(mix(a,b,t),mix(a,b,t+.018f),r*1.23,chrome,10);
}
void greeble(V p,float w,float h,int n){
 for(int i=0;i<n;i++){
  float depth=R(.016,.093);
  V a=p+V(R(-.42,.42)*w,R(-.43,.43)*h,depth*.45);
  box(a,{R(.01,.16)*w,R(.016,.118)*h,depth},i%3?graphite:chrome);
 }
}
void arm(V a,V b,float r){
 V t=(b-a).unit(),l=ortho(t);
 pipe(a,b,r*.53,chrome,16);pipe(a,mix(a,b,.68f),r,graphite,16);
 pipe(mix(a,b,.1f),mix(a,b,.51f),r*1.09f,orange,16);
 for(float v:{.06f,.49f,.59f,.92f})pipe(mix(a,b,v),mix(a,b,v+.048f),r*1.16,silver,16);
 for(int s:{1,-1})conduit(a+l*r*s,b+l*r*s,r*.145,iron);
 oval(a,V(r*1.27),iron);oval(b,V(r*1.19),graphite);
}
void finger(V p){
 plate(p,.245,.198,.112,orange,.047);cyl(p+Z*.016,.071,.046,iron,20);cyl(p+Z*.049,.043,.024,chrome,16);
 for(int s:{1,-1}){
  V a=p+V(.082*s,-.055,-.04);
  V b=a+V(s*.045,-.095,0),c=b+V(-.036*s,-.09,0);
  beam(a,b,.087,.07,iron);beam(b,c,.068,.046,silver);
  cyl(b,.043,.095,graphite,12);cyl(b+Z*.05,.019,.01,brass,8);
  box(c,{.047,.04,.08},rubber);}
}
void robot(bool arms=true){
 // Local +Z faces the observer. Back ring is coplanar with the pickup at z=-.61.
 plate({0,0,.144},.97,.83,.455,graphite,.14);
 plate({0,-.065,.245},.93,.72,.39,orange,.098);
 plate({0,.159,.293},.886,.475,.189,iron,.131);
 plate({0,.159,.311},.836,.42,.044,black,.112);
 for(int s:{1,-1}){
  box({.487f*s,.025,0},{.088,.45,.391},orange);
  pipe({.44f*s,.15,0},{.565f*s,.15,0},.143,graphite,24);
  pipe({.52f*s,.15,0},{.575f*s,.15,0},.1,silver,24);
  for(int i=0;i<3;i++)box({.389f*s,-.214f-i*.045f,.249},{.084,.022,.017},graphite);
  pipe({s*.29f,.34,-.1},{s*.29f,.47,-.1},.037,iron);
  if(arms){
   V a(s*.48,-.12,0),b(s*.693,-.277,.06),k(s*.58,-.551,.24);
   arm(a,b,.092);arm(b,k,.068);finger(k+Z*.058);}
  V back(s*.26,-.051,-.32);
  cyl(back,.179,.093,silver);cyl(back-Z*.051,.149,.056,black);flange(back-Z*.081,.121,.012,brass);
  bolts(back-Z*.06,.164,9,.012);
  for(int j=0;j<6;j++)cyl(back+radial(j*TAU/6)*.068f-Z*.08,.021,.012,graphite,8);
 }
 conduit({-.29,.47,-.1},{.29,.47,-.1},.035,chrome);
 pipe({-.39,.28,-.12},{-.465,.694,-.12},.012,silver);
 oval({-.465,.694,-.12},.029,dynamic(amber,22));
 plate({0,.35,-.37},.56,.101,.164,orange);
 flange({0,.16,-.458},.120,.031,chrome,32);
 box({0,-.014,-.418},{.16,.108,.145},iron);
 V e(-.044,.142,.316);
 cyl(e,.211,.041,silver,48);cyl(e+Z*.038,.192,.048,graphite,48);
 flange(e+Z*.062,.155,.015,iron);
 cyl(e+Z*.073,.141,.036,0x0b2835);
 cyl(e+Z*.106,.112,.038,M(0x24577a,GLASS));
 flange(e+Z*.131,.093,.012,dynamic(ice,20));
 cyl(e+Z*.137,.058,.007,black);
 cyl(e+Z*.143,.032,.013,dynamic(ice,20));
 oval(e+V(-.043,.039,.134),{.023,.018,.011},M(V(.9,1.2,1.4),LIGHT));
 bolts(e+Z*.036,.198,12,.008);
 for(int j=0;j<3;j++)cyl({.26f,.218f-j*.06f,.32},.014,.022,dynamic(j==0?amber:ice,20),12);
 vent({-.302,.16,.323},.112,.195,6);
 label(0,{-.132,-.205,.248},.247,.158,black);
 label(1,{-.13,-.329,.249},.267,.031,black);
 for(int i=0;i<6;i++){
  V a=radial(i*TAU/6);oval(V(.185,-.212,.246)+a*(.061f+.007f*sin(i)),{.036,.038,.009},M(0xf9edf0),10,.1);}
 cyl({.185,-.212,.262},.034,.012,oxide,16);
 plate({0,-.43,.198},.62,.077,.295,iron);
 for(int s:{-1,1})for(int i=0;i<5;i++)cyl({s*(.25f-.11f*i),-.433,.202},.01,.012,chrome,6);
}
// Passenger and cargo bulkheads share the same circular pressure seal.
void hatch(bool cargo=false){
 box({0,0,-.54},{12,9,.46},iron);
 for(int s:{-1,1}){
  for(int i=0;i<7;i++){
   box({s*(1.46f+i*.29f),0,-.245},{.276,6,.27},i%3?deep:graphite);
   conduit({s*(1.58f+i*.17f),-2,-.084},{s*(1.58f+i*.17f),2,-.084},i%2?.048:.072,i%2?silver:oxide);}
  plate({s*1.79f,0,.103},.48,2.48,.232,graphite);
  box({s*1.78f,.21,.134},{.076,1.55,.087},ice);
  vent({s*1.78f,-.84,.174},.339,.39,8);}
 cyl({0,0,-.159},1.445,.32,graphite,72);
 cyl({0,0,.007},1.34,.117,silver,80);
 flange({0,0,.089},1.29,.052,iron);bolts({0,0,.083},1.195,40,.028);
 cyl({0,0,.083},1.14,.09,rubber,80);
 cyl({0,0,.139},1.037,.054,cargo?deep:ivory,80);
 for(int j=0;j<16;j++){
  V u=radial(j*TAU/16),v=Z.cross(u);
  Frame save=place(u*1.09+Z*.161,u,v,Z);
  plate({},.242,.16,.077,j%2?graphite:orange,.033);
  cyl({0,0,.02},.041,.035,iron,8);
  if(j%2==0)panel({.08,0,.003},X*.02,Y*.103,dynamic(scarlet,22));
  F=save;}
 flange({0,0,.17},.881,.029,silver);
 flange({0,0,.17},.826,.01,iron);
 label(cargo?10:3,{0,.61,.171},.78,.108,black);
 for(int j=0;j<26;j++){
  float a=TAU*j/26;
  V d=radial(a);
  if(fabsf(d.x)>.69){
   Frame old=place(d*.661+Z*.18,d,Z.cross(d),Z);
   box({},{.236,.009,.008},silver);cyl({.078,.048,.004},.021,.012,iron,6);F=old;}}
 cyl({0,0,.17},.374,.092,graphite);flange({0,0,.229},.317,.048,cargo?chrome:oxide);
 for(int i=0;i<4;i++)beam({0,0,.233},radial(i*PI/2+.39)*.319+Z*.244,.053,.05,silver);
 cyl({0,0,.266},.123,.077,iron,12);bolts({0,0,.313},.086,8,.015);
 stripe({0,-.554,.177},13,.87,.113);
 label(2,{0,-.71,.169},.113,.084,graphite);
}
void corridor(){
 for(int j=0;j<9;j++){
  Frame s=place({0,0,2.5f-j*2.6f});
  box({0,-1.51,0},{4,.22,2.59},iron);
  box({0,1.64,0},{4,.23,2.59},graphite);
  for(int t:{1,-1}){
   box({t*1.9f,0,0},{.32,3.12,2.59},deep);
   for(int r:{-1,1}){
    V a(t*1.55,r*.641,0);
    box(a,{.591,1.207,2.54},graphite);
    box(a+X*(-.318*t),{.144,1.1,2.27},ivory.scale(.7));
    box(a+X*(-.4*t),{.063,.672,1.94},black);
    box(a+X*(-.44*t),{.051,.551,1.81},M(0x195068,GLASS));
    for(int i=0;i<4;i++)box(a+V(-.43*t,-.438,-.898+i*.089),{.067,.044,.065},i?mint:amber);
   }
   for(float y:{-1.25f,1.26f})conduit({t*1.09f,y,-1.3},{t*1.09f,y,1.3},.066,chrome);
   for(int h=0;h<6;h++)box({.49f*t,-1.38,-1.1f+h*.43f},{.945,.039,.411},deep);
   box({.833f*t,-1.341,0},{.052,.033,2.49},orange);
   for(int h=0;h<12;h++){
    float pos=h*.196f-1.107f;
    box({t*.58f,1.473,pos},{.132,.042,.146},h%3?iron:chrome);
    for(int r:{-1,1}){box({t*1.086,r*.64,pos},{.018,.58,.024},graphite);
    box({t*1.092,r*.97,pos},{.051,.044,.098},chrome);}
   }
   for(int h=-1;h<=1;h++)conduit({t*(.3f+.116f*h),1.385,-1.31},{t*(.3f+.116f*h),1.385,1.31},.043,h==0?oxide:silver);
   box({.782f*t,1.465,0},{.157,.084,2.184},dynamic(ice,21));
   box({t*1.14f,0,1.235},{.235,2.8,.123},iron);
   box({t*1.058f,.54,1.31},{.048,.319,.039},dynamic(scarlet,22));}
  F=s;}
 Frame old=place({0,0,-19});hatch(true);F=old;
}
void display(bool count){
 box({0,0,-.32},{7,5,.421},iron);
 plate({0,0,0},2.55,1.36,.16,chrome,.15);
 plate({0,0,.065},2.47,1.281,.122,graphite,.13);
 plate({0,0,.093},2,.941,.075,M(0x081820),.063);
 for(int t:{-1,1}){
  for(int j=0;j<8;j++)box({1.11f*t,j*.115f-.39f,.111},{.11,.074,.046},j==2?amber:iron);
  for(int k:{-1,1})cyl({1.085f*t,.54f*k,.088},.043,.051,silver,6);
  conduit({t*1.391f,-1,.012},{t*1.391f,1,.012},.072,chrome);}
 for(int i=0;i<22;i++)panel({-.88f+i*.083f,-.339,.108},X*.057,Y*.017,i%3?mint:deep);
 if(count){
  for(int j=0;j<3;j++){
   auto seg=[&](int i,V a,float w,float h){plate(a+V((j-1)*.474,.025,.127),w,h,.026,dynamic(ice,30+j*7+i),.012);};
   for(int k=0;k<3;k++)seg(k,{0,(1-k)*.277f,0},.284,.041);
   for(int k=0;k<4;k++)seg(3+k,{k%2?.161f:-.161f,k<2?.139f:-.139f,0},.046,.229);}
  label(7,{0,.396,.108},.593,.053,ivory);
 }else{
  for(int i=0;i<4;i++){
   float x=(i-1.5)*.456;
   cyl({x,.01,.128},.177,.06,chrome);cyl({x,.01,.169},.149,.037,graphite);
   cyl({x,.01,.198},.104,.029,i==3?dynamic(scarlet,23):mint);
   label(i==3?2:i==2?13:i==1?16:19,{x,.313,.104},.169,.109,ivory);}
 }
}
void deck(){
 for(int j=-5;j<=5;j++){
  box({j*.802,0,-.23},{.79,8,.41},j%2?deep:graphite);
  for(int h=-3;h<=3;h++){
   plate({j*.802,h*1.13,.01},.748,1.084,.053,(j+h)%3?ivory:chrome);
   for(int s:{1,-1})cyl({j*.802+s*.291,h*1.13+.45,.02},.026,.018,iron,6);
  }}
}
void magnet(){
 deck();
 for(int j=0;j<10;j++){
  V u=radial(j*TAU/10);Frame f=place(u*1.48,u,Z.cross(u),Z);
  box({0,0,.085},{1.19,.26,.16},iron);box({0,0,.193},{.7,.11,.067},orange);
  conduit({0,.226,.112},{1.93,.226,.112},.076,chrome);F=f;}
 cyl({0,0,.15},1.2,.26,graphite,80);flange({0,0,.302},1.08,.081,silver);
 bolts({0,0,.312},.939,36,.043);
 for(int i=0;i<8;i++)flange({0,0,.315},.493f+.054f*i,.026,i%2?foil:dynamic(ice,24),48);
 cyl({0,0,.345},.464,.12,iron);cyl({0,0,.404},.36,.055,chrome);
}
void handle(){
 deck();plate({0,-.2,.052},1.33,1.35,.075,graphite);
 for(int s:{-1,1}){conduit({s*.441,-.63,.16},{s*.441,.372,.16},.067,chrome);
  plate({s*.442,.38,.225},.232,.181,.224,orange);}
 stripe({0,-.739,.072},10,1.04,.114);label(5,{0,-.424,.066},.56,.154,ivory);
 plate({0,.843,.12},1.12,.47,.14,orange);
 label(10,{0,.843,.13},.82,.213,black);
}
void bar(){
 for(int s:{-1,1})box({s*.443,.154,.18},{.192,.195,.184},iron);
 pipe({-.51,.154,.309},{.51,.154,.309},.077,orange,32);
 for(int i=-4;i<=4;i++)pipe({.08f*i,.154,.309},{.08f*i+.021,.154,.309},.0785,graphite,16);
}
void shuttle(){
 // Forward +X. The magnet sits in a reinforced belly fairing.
 pipe({-3,0,0},{2.28,0,0},1.02,graphite,20);
 pipe({2.26,0,0},{3.53,0,0},1.012,ivory,20,.533);
 pipe({3.51,0,0},{3.76,0,0},.53,deep,20,.33);
 for(int i=0;i<12;i++){
  V n=radial(TAU*i/12);n={0,n.y,n.x};
  Frame f=place(n*1.006,X,n.cross(X),n);
  for(int j=0;j<6;j++){
   float x=j*.81-2.27;
   plate({x,0,.068},.786,.489,.126,j==1?oxide:ivory,.046);
   if(i%3==0){plate({x,0,.074},.5,.221,.02,graphite);box({x,0,.09},{.38,.111,.046},j%2?amber:ice);}
   else if(i%3==1&&j%2)vent({x,0,.081},.4,.26,5);
   else greeble({x,0,.055},.62,.32,6);}
  conduit({-2.7,.246,.096},{2.24,.246,.096},.017,chrome);
  F=f;}
 for(int s:{1,-1}){
  pipe({-3.47,.443*s,0},{-2.86,.443*s,0},.447,iron,30,.39);
  pipe({-3.49,.443*s,0},{-3.5,.443*s,0},.327,ice,32);
  box({-.91,-.01,s*1.21},{2.71,.161,.65},graphite);
  box({-1.09,.01,s*2.44},{2.23,.106,2.23},M(0x203d5f,METAL));
  for(int k=0;k<16;k++)box({-2.17f+k*.144,0,s*2.44},{.012,.127,2.21},silver);
  for(int k=0;k<6;k++)box({-1.08,.01,s*(1.39f+.417f*k)},{2.22,.127,.023},silver);}
 pipe({0,-1.04,0},{0,-1.32,0},.756,iron,36);
 pipe({0,-1.315,0},{0,-1.34,0},.561,dynamic(ice,24),36);
 // Hull call signs are confined to the pressure panels.
}
void station(){
 for(int i=0;i<44;i++){
  float a=TAU*i/44;
  V n=radial(a);Frame f=place(n*10,Z.cross(n),n,Z);
  box({},{1.53,1.55,1.84},iron);
  plate({0,0,1.031},1.32,1.42,.29,i%6?chrome:oxide,.12);
  greeble({0,0,1.03},1.28,1.36,13);
  for(int j=0;j<4;j++)box({j*.276-.412,-.43,1.135},{.14,.064,.101},i%5?amber:scarlet);
  F=f;
  if(i%4==0){
   beam(n*1.1,n*9.81,.392,.45,silver);
   for(int s:{-1,1})beam(n*2,n*9.7+Z*.69*s,.104,.119,iron);}}
 cyl({},2.2,5,graphite);flange(Z*2.58,1.73,.281,chrome);
 bolts(Z*2.55,1.18,16,.132);
 for(int s:{-1,1})conduit({s*.61,-16,0},{s*.61,16,0},.351,chrome);
}

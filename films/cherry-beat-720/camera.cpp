// A single world for the two actors, table, and all reverse angles.
float focusDist,iris;
void aim(V from,V at,float lens,float irisRadius,float ev=1.04){
 eye=from;target=at;fov=lens;iris=irisRadius;exposure=ev;
 focusDist=(at-from).len();
}
void sleeve(V shoulder,V elbow,V wrist,M material){
 V a=mix(shoulder,elbow,.71f),b=mix(elbow,wrist,.43f);
 form({shoulder,mix(shoulder,elbow,.27f),a,elbow,b,mix(elbow,wrist,.84f),wrist},
 {.057,.07,.061,.061,.055,.046,.042},material,Z,.97,28,30,.0042);
 V u=(wrist-elbow).unit();
 pipe(wrist-u*.042,wrist+u*.004,.044,material.scale(.8),30,.041);
 pipe(wrist-u*.036,wrist-u*.031,.0446,material.scale(1.24),30);
}
void palm(V wrist,V reach,V out,float curl,int hand){
 V n=(reach.cross(out)).unit(),dir=reach.unit(),u=n.cross(dir);
 Frame state=place(wrist,u,n,dir);
 form({{0,0,-.022},{0,0,.018},{0,.002,.052},{0,.001,.083},{0,.003,.091}},
 {.023,.032,.043,.039,.021},flesh,X,.57,25,23);
 for(int j=0;j<4;j++){
  float x=(1.5-j)*.018,l=j==3?.061:j==1?.085:.074;
  float q=curl*(1+.16*j);
  form({{x,0,.072},{x*1.06,.002,.093},{x*1.16,.006+.11*l*q,.09+.45*l},{x*1.27,.006+.39*l*q,.09+l*(.87-.17*q*q)},{x*1.28,.005+.59*l*q,.09+l*(1-.28*q*q)},{x*1.28,.006+.62*l*q,.093+l*(1-.28*q*q)}},
   {.0096,.009,.00865,.0075,.006,.0023},flesh,X,1,14,18);
 }
 form({{.012*hand,0,.019},{.037*hand,.011,.043},{.055*hand,.019,.059},{.063*hand,.027,.081},{.062*hand,.034,.088}},
 {.016,.015,.012,.009,.004},flesh,X,1,17,18);
 F=state;
}
struct Body {Frame mat;V clav[2],head;};
Body actor(bool wife){
 float jolt=stroke(),thrust=S(62,77);
 float height=wife?.962:1.0;
 float dx=wife?.012*sin(t*3)-.057*bump(65,13)-.046*bump(193,15):-.025*bump(41,6)+.066*thrust-.055*bump(175,4);
 float roll=wife?.08*bump(58,7)+.097*bump(186,11):-.08*bump(210,6)+.055*bump(43,6)-.045*thrust;
 float bend=wife?.045+.145*bump(61,9)+.083*bump(192,10):
 .048+.187*bump(42,6)+.095*thrust+.138*bump(175,5)-.099*bump(209,4);
 float turnTo=wife?-.406+.091*bump(64,15):.31+.073*sin(t*3);
 V at(wife?.326:-.315,0,wife?-.434:-.42);
 at=at+V(dx,(wife?.003*sin(t*4):-.024*jolt+.014*sin(2*t)),.009*sin(t*4)+.02*thrust);
 Frame back=pose(at+Y*(.96*height),turnTo,bend,roll);
 place(-Y*(.96*height),X*height,Y*height,Z*height);
 M cloth=wife?cinnamon:knit;
 player(wife?2:0);
 pipe(Y*1.425,Y*1.646,.059,flesh,36);
 form({Y*.79,Y*.99,Y*1.12,Y*1.29,Y*1.38,Y*1.419,Y*1.456},{.171,.181,.168,.193,.211,.174,.076},cloth,X,.66,46,59,.004);
 for(int i=0;i<4;i++){
  float h=1.434+i*.016;
  pipe(Y*h,Y*(h+.017),.086-i*.0011,wife?ivory:band,48);
 }
 for(int i=0;i<7;i++)ring(Y*(.98+i*.006),X,Z*.66,.181,.0023,cloth.scale(.79),54);
 if(wife){
  for(int j=0;j<3;j++)ring(Y*(1.447+.018*j),X,Z,.085-j*.001,.0015,ivory.scale(.87),48);
 }else{
  for(int j=0;j<3;j++)ring(Y*(1.447+.018*j),X,Z,.085-j*.001,.0015,band.scale(1.4),48);
 }
 Body data;data.mat=F;data.head=F.pt({0,1.645,.105});
 for(int i:{-1,1}){
  V sh(i*.177,1.357+(wife?.012*bump(186,6):.018*bump(60,7)+.019*bump(170,6)-.019*jolt*(i==1)),0);
  oval(sh,{.066,.067,.073},cloth,32);
  data.clav[(i+1)/2]=F.pt(sh);
 }
 F=back;
 return data;
}
void splitHands(){
 V p=handFruit();
 float apart=split();
 for(int s:{-1,1}){
  auto g=pose(p+X*(s*apart),.48*s*S(2,12),-.21,-s*.13);
  auto h=place({},X*s,Y,Z);
  form({{.237,-.026,-.177},{.133,-.017,-.114},{.114,-.018,-.08},{.096,-.011,-.074}},
    {.05,.043,.038,.036},knit,Y,1,32,26);
  form({{.109,-.012,-.081},{.079,0,-.054},{.06,.002,-.033},{.044,0,-.025}},
    {.026,.032,.036,.028},flesh,Y,.64,24,18);
  form({{.068,.012,-.042},{.047,.012,-.015},{.037,.005,.012},{.021,.004,.017},{.012,.003,.013}},
    {.019,.015,.013,.011,.0074},flesh,Y,1,20,25);
  oval({.022,.006,.0274},{.007,.005,.0014},0xe9a381,24);
  for(int i=0;i<4;i++){
   float y=.009-.016*i,x=.005*i;
   form({{.055,y,-.028},{.037+x,y,-.032},{.018+x,y,-.028},{.009+x,y,-.014},{.006+x,y,-.011}},
    {.0095,.009,.0087,.008,.004},flesh,Y,1,22,27);
  }
  F=h;F=g;
 }
}
// Arm stays on the same side of the axis, the palm carries the plunger.
void workHand(Body m){
 float down=stroke();
 float reach=S(58,76);
 V pad=origin+mill+Y*(cap(down)+.0012-.00079*down);
 V p=pad+V(-.116,-.022,-.082)*(1-reach)+Y*(.099*bump(69,4)+.064*bump(180,4)+.043*bump(211,6));
 V sh=m.clav[1],wr=p+V(.038,.022,-.079);
 V e=mix(sh,wr,.52f)+V(.158,-.163-.012*down,.008);
 sleeve(sh,e,wr,knit);
 auto f=pose(p,-.47,-.01,0); place({},-X,Y,Z);
 form({{0,.024,-.091},{0,.021,-.065},{0,.019,-.034},{0,.017,-.009},{0,.015,.016},{0,.014,.026}},
 {.026,.034,.041,.041,.038,.029},flesh,X,.437,34,28);
 for(int i=0;i<4;i++){
  float length[]={.013,.002,0,.005};
  float x=(i-1.5)*.0189,d=length[i]+.003*(1-down);
  float curl=.004*down+.002*bump(179,6);
  form({{x,.017,.011},{x,.016,.029},{x*1.03,.011,.045},{x*1.06,-.005+d,.053},{x*1.07,-.023+d,.052-curl},{x*1.06,-.029+d,.046-curl}},
    {.0106,.01,.009,.0086,.0075,.0045},flesh,X,.99,24,30);
  oval({x*1.07,-.017+d,.060-curl*.7},{.0055,.0062,.00118},0xe5a781,24);
  stroke3({x-.005,.020,.041},{x,.022,.04},{x+.005,.020,.041},.00036,0xd99570,.00025,8);
 }
 form({{.017,.016,-.053},{.041,.01,-.031},{.047,-.004,-.012},{.045,-.015,.008},{.04,-.02,.016}},
   {.017,.016,.013,.011,.005},flesh,Z,1,16,22);
 F=f;
}
void family(){
 Body m=actor(false),w=actor(true);
 if(frame>=60)workHand(m);
 else{
  V sh=m.clav[1];
  float v=S(26,41)-S(48,60);
  V wrist=mix(V(-.177,1.03,-.134),V(-.182,1.34,-.128),v);
  sleeve(sh,sh+V(.086,-.211+.068*v,.067),wrist,knit);
  palm(wrist,mix(V(-.43,-.32,.83),V(-.73,.58,.56),v),V(-1+1.28*v,0,.961*v),.34,1);
 }
 V sh=m.clav[0];V wr=V(-.545,1.015,-.139);
 float offer=S(198,207)-S(218,228);
 wr=wr+V(.085,.27,.037)*offer;
 sleeve(sh,sh+V(-.062,-.25+.092*offer,.078),wr,knit);
 palm(wr,mix(V(.04,-.39,.92),V(-.38,.39,.9),offer),V(-1+1.2*offer,-.22*offer,.91*offer),.34,-1);
 for(int j:{0,1}){
  V p=w.clav[j],e=p+V(j?.056:-.067,-.239,.074);
  float q=j?0:S(53,65)-S(67,76);
  V wrist=mix(V(j?.514:.214,1.017,-.154),V(.166,1.328,-.046),q);
  e=e+V(.03,.107,.02)*q;
  sleeve(p,e,wrist,cinnamon);
  palm(wrist,mix(V(j?.21:-.11,-.34,.89),V(-.94,-.51,.104),q),V(1-.96*q,0,.95*q),.28,j?-1:1);
 }
}
void camera(){
 shift=0;focusDist=1;iris=.004;
 counter();
 if(frame<18)splitHands();else family();
 if(frame<18){
  V p=origin+saucer+V(0,.069,.005);
  aim(p+V(.031,.205,.267),p,.925,.00195,.91);
 }else if(frame<38){
  float u=S(18,35);
  V p(-.062,1.331,-.205);
  aim(p+V(.095,.229,1.655+.105*u),p,1.106,.005,1.03);
 }else if(frame<54){
  V p(-.309,1.519,-.248);
  aim(p+V(.300,.048,.739),p,.973,.005,1.08);
 }else if(frame<69||frame>=184&&frame<203){
  V p(.238,1.466,-.237);
  aim(p+V(-.293,.047,.671),p,.99,.006,1.05);
 }else if(frame<103){
  float u=S(82,99);
  V p=origin+mill+V(.08+.013*u,.149-.014*u,.052);
  aim(p+V(.211,.263,.489+.048*u),p,1.042,.0027,1.013);
 }else if(frame<118){
  V p=origin+mill+V(.004,.117,.008);
  aim(p+V(.035,.082,.342),p,1.027,.0022,1.10);
 }else if(frame<135){
  V p(-.21,1.419,-.202);
  aim(p+V(.235,.102,.795),p,1.01,.006,1.07);
 }else if(frame<171){
  V p=origin+mill+V(.066,.139,.041);
  aim(p+V(.192,.399,.525),p,1.04,.0034,.992);
 }else if(frame<184){
  V p(-.225,1.496,-.22);
  aim(p+V(.212,.044,.678),p,.953,.006,1.088);
 }else{
  float u=S(204,226);
  V p(-.029,1.326,-.23);
  aim(p+V(-.03,.171,1.72-.098*u),p,1.075,.006,1.06);
 }
}

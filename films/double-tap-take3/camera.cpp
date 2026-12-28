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
 float dip=bump(3,7)+.64*bump(113,8);
 float jolt=hits(200),flat=S(206,213),offer=S(151,165)-S(184,201);
 float height=wife?.962:1.0;
 float dx=wife?.02*sin(t*3)-.075*bump(191,18):-.092*bump(2,4)+.068*bump(11,5)+.054*offer-.046*flat;
 float roll=wife?.065*bump(21,5)+.122*S(180,194):-.13*offer+.097*bump(4,6)-.05*bump(56,4)+.105*flat;
 float bend=wife?.05+.14*bump(30,8)+.14*bump(76,9)+.11*bump(190,13):
 .04+.43*dip+.14*bump(28,8)+.052*offer-.11*bump(123,5)+.19*flat;
 float turnTo=wife?-.45+.32*bump(80,15):.39-.54*bump(2,5)+.09*sin(t*4);
 V at(wife?.349:-.333,0,wife?-.445:-.451);
 at=at+V(dx,(wife?.003*sin(t*4):-.115*dip-.015*jolt-.058*flat+.023*bump(122,3)),.01*sin(t*4)+.044*offer);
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
void blocking(Body m,Body w){
 float search=S(0,10)-S(12,19),offer=S(150,165)-S(181,195);
 float q=S(47,56)-S(64,75)+.97*offer;
 float beatArm=.24*bump(54,3)+.27*bump(65,3)+.39*bump(171,3);
 for(int i:{0,1}){
  float sign=i==0?-1:1;
  V p=m.clav[i],e=p+V(.062*sign,-.267,.064);
  
  V wrist=V(i?-.091:-.587,1.008,-.205);
  V dir=V(i?.08:.39,-.36,.96);
  
  if(!i){
   V pinchPoint=origin+tab()+V(-.01,.009,.002)+V(-.022,.049,-.089)*S(12,19);
   wrist=pinchPoint+V(-.024,.053,-.089);
   e=mix(p,wrist,.625f)+V(-.056,-.026,-.074);
   sleeve(p,e,wrist,knit);
   pinch(pinchPoint);continue;


  }else{
   e=e+V(.04*q,.106*q+.047*beatArm,.087*q);
   wrist=mix(wrist+V(.08*sin(t*5)*search,.041*search,.139*search),p+V(-.013+.031*offer,-.062+.102*beatArm,.241),q);
   dir=mix(dir,V(.52-.94*offer,.55+.64*beatArm,.83),q);
  }
  if((frame>=50&&frame<68)||(frame>=156&&frame<178)){
   float up=frame<68?S(47,56)-.16*S(61,67):S(155,166)-.13*S(174,179);
   V from=V(-.098,1.014,-.196);
   float handBeat=bump(55,3)+bump(62,3)+bump(170,4);
   V to=p+V(.046+.018*handBeat,.014+.055*handBeat,.229);
   wrist=mix(from,to,up);
   e=p+V(.088+.047*up,-.251+.09*up,.074+.039*up);
   V axis=mix(V(-.27,-.38,.92),V(-.88,.42+.33*handBeat,.39),up).unit();
   V across=mix(V(-1.f,0,0),V(.29,0,1.f),up);
   sleeve(p,e,wrist,knit.scale(1.24));
   V dir=(wrist-e).unit();
   for(int r=0;r<2;r++){
    V b=wrist-dir*(.014+.014*r);
    pipe(b,b+dir*.0034,.0444,0x497479,28);
   }
   palm(wrist,axis,across,.17+.12*handBeat,1);
   continue;
  }
  sleeve(p,e,wrist,knit);
  palm(wrist,dir,V(-1,-.422*q,.1),.34+.14*sin(t*7.7),i?-1:1);
 }
 float reach=S(184,196)-S(207,215),twice=hits(200);
 for(int i:{0,1}){
  V sh=w.clav[i],e=sh+V(i?.086:-.068,-.272,.071),wr=V(i?.52:.18,1.015,-.195);
  if(i==0&&frame>=178){
   V tip=m.clav[1]+V(-.018,.055+.067*(1-twice),.021);
   tip=mix(V(-.017,1.035,-.152),tip,reach);
   V wrist=tip+V(.155,.053,.026);
   e=mix(e,V(.236,1.132,-.095),reach);
   sleeve(sh,e,wrist,cinnamon);
   point(tip);continue;
  }
  if(i==0){
   float gesture=S(20,32)-S(38,51)+S(67,80)-S(112,131);
   wr=wr+V(-.25*gesture,.086*gesture,.136*gesture);
   e=e+V(-.085*gesture,.047*gesture,.04*gesture);
  }
  sleeve(sh,e,wr,cinnamon);
  palm(wr,V(i?-.41:-.7,-.44,.85),V(.91,0,.2),.27,i?-1:1);
 }
}
// The camera is not attached to a performer. Any tracking starts and ends at rest.
// The shots share the second version's time, action, lighting and render settings.
void camera(){
 shift=0;focusDist=1;iris=.004;
 if(frame>=216){washing();focusDist=(target-eye).len();iris=.005;return;}
 tabletop();
 if(frame>=31&&frame<50){
  V p=origin+V(-.346,.037,-.013);
  aim(p+V(-.027,.467,.163),p,1.021,.0035,.817);
  return;
 }
 if((frame>=78&&frame<116)||(frame>=142&&frame<156)){
  // Both taps get a planted camera. Move only on the chime. No orbit or roll.
  float u=frame<116?S(91,108):1.f;
  V p=origin+mix(V(.131,.011,.066),V(.148,.011,.012),u);
  V along=V(-.063,.934,.352).unit();
  aim(p+along*(.286+.080*u),p,.99,.0028,.833);
  return;
 }
 Body m=actor(false),w=actor(true);
 blocking(m,w);
 if(frame<31){
  float u=S(0,27);
  V p=mix(V(-.478,1.164,-.045),V(-.02,1.334,-.224),u);
  aim(p+mix(V(.112,.24,1.12),V(.132,.224,1.614),u),p,1.108,.006,.983+.031*u);
  focusDist=mix(1.016f,1.72f,S(4,22));
 }else if(frame<68){
  V p(-.206,1.518,-.289);
  aim(V(.252,1.61,.317),p,.993,.0054,1.09);
 }else if(frame<78||frame>=132&&frame<142||frame>=178&&frame<189){
  // Leave room for her to look down and then lean into the answer.
  V p=frame<78?V(.288,1.516,-.235):frame<142?V(.279,1.541,-.292):V(.183,1.522,-.228);
  aim(p+V(-.322,.015,.563),p,.932,.007,1.04);
 }else if(frame<132){
  V p(-.25,1.548,-.277);
  aim(V(.037,1.566,.435),p,1.032,.0065,1.11);
 }else if(frame<178){
  float u=S(157,174);
  V p(-.131,1.493,-.246);
  aim(p+mix(V(.461,.067,.66),V(.369,.067,.702),u),p,.978,.006,1.08);
 }else{
  float u=S(190,210);
  V p=mix(V(-.006,1.361,-.261),V(-.081,1.428,-.274),u);
  aim(p+V(-.028,.104,1).unit()*(1.571-.096*u),p,1.078,.008,1.082);
 }
}

// Arm endpoint animation. Each hand has a target palm, approach and finger opening.
struct Hand{V p;float hold;float alert;};
Hand goal(int id,int side){
 float s=side,sp=id?1.f:-1.f,inner=s*sp<0;
 float talking=syllable[id];
 float f=inner?.74:.39;
 V p=V(sp*.35+s*.166,.033,-.162)+V(.015*pulse(3.3,id),.004,.012*pulse(4.5,side));
 float gesture=(.5+.5*pulse(1.17,id+side))*.46+.54;
 float wave=smooth(sat(talking))*f*gesture;
 wave*=1-.49*span(53,146.45);
 if(t>124&&t<146&&id&&side<0)p.x+=.128*span(125.55,145.7);
 if(t>168&&t<176&&id&&side<0)p.x+=.106*span(168.8,175.6);
 if(t>150&&t<167&&!id&&side>0)p.x-=.041*span(150.5,166.2);
 p=p+V(-sp*.037,.133,.042)*wave+V(.02*sin(4.3*t),.026*pulse(.61,id),.011)*wave;
 float hold=.31+.19*(1-talking),attention=0;
 auto act=[&](V to,float a,float close=1.f,float arc=.033f){
  p=blend(p,to,a,arc);hold=mix(hold,close,a);attention=max(attention,a);
 };
 if(!id&&side>0){
  act(redPos()+V(.023,-.008,-.002),on(-1,-.01,6.53,7.08)+on(18.88,19.57,24.24,24.76)+on(28.12,28.71,36.52,37.15)+on(45.1,45.68,51.38,51.87)+on(117.56,118.51,124.49,125.09),.67);
  act(V(-.052,.286,-.128),on(11.31,11.75,12.61,13.13),.15);
  act(V(-.229,.447,-.148),on(15.15,15.49,16.3,16.92),.03);
  act(samplePos()+V(-.049,.011,-.006),on(37.61,38.32,42.83,43.53),.84);
  act(carriage()+V(-.17,.082,-.04),on(58.61,59.16,63.53,63.86),.35);
  act(leverTip()+V(0,.019,-.001),on(64.56,65.15,65.92,66.47),.82);
  act(V(-.096,.295,-.082),on(71.44,71.83,75.62,76.08),.21);
  act(V(-.222,.521,-.146),on(77.18,77.49,78.37,78.73),.34);
  act(V(-.12,.265,-.095),on(87.06,87.48,90.62,91.01)+on(108.52,108.92,110.66,111.23)+on(147.07,147.64,148.36,149),.06);
  act(V(-.146,.374,-.095),on(154.84,155.27,157.46,157.94)+on(161.53,161.88,162.47,163.12)+on(168.03,168.32,169.44,169.96),.09);
  act(spindle()+V(-.006,.069,-.012),on(170.42,171.33,174.73,175.23),.32);
  act(greenPos()+V(-.018,-.023,.001),on(177.23,178.1,181,182),.63);
 }
 if(!id&&side<0){
  act(gripLoc(),on(59.21,59.98,62.85,63.56)+on(79.44,80.25,97.03,97.88)+on(100.53,101.27,102.47,102.95)+on(127.69,128.45,146.71,147.5),.96);
  act(V(-.294,.331,-.092),on(30.24,30.53,31.31,31.67)+on(55.53,55.94,56.8,57.27)+on(156.78,157.16,158.9,159.33),.1);
 }
 if(id&&side<0){
  act(greenPos()+V(.021,-.009,-.001),on(8.28,8.75,10.98,11.48)+on(12.77,13.25,17.51,18.1)+on(68.59,69.38,75.42,75.89)+on(98.02,98.73,100.29,100.94)+on(174.69,175.08,178.23,178.62),.64);
  act(V(.096,.413,-.098),on(18.82,19.36,20.61,21.01)+on(22.7,23.12,24.32,24.77)+on(125.62,126.03,126.67,127.12),.21);
  act(redPos()+V(.067,-.016,-.007),on(28.83,29.63,30.25,30.61),.49);
  act(carriage()+V(-.184,.111,-.016),on(51.03,52.09,54.43,55.01),.72);
  act(tiltHandle()+V(.026,.022,-.023),on(105.12,105.91,107.71,108.25),.84);
  act(V(.132,.244,-.009),on(111.51,111.95,113.45,114.22),.26);
  act(V(.23,.324,-.129),on(138.69,139.36,142.35,142.87),.07);
  act(coilEnd(-1)+V(.005,-.033,.001),on(150.39,151.94,171.74,172.17),.73);
 }
 if(id&&side>0){
  act(carriage()+V(.058,.065,.006),on(51.05,51.84,54.59,55.13),.75);
  act(V(.426,.402,-.192),on(76,76.36,77.2,77.49)+on(138.7,139.52,142.18,142.76),.08);
  act(carriage()+V(.052,.089,.019),on(63.67,64.12,65.92,66.48),.73);
  act(coilEnd(1)+V(.020,.002,-.009),on(147.57,148.4,171.77,172.43),.78);
 }
 return {p+origin,hold,attention};
}
void arm(V shoulder,Hand g,int side,int id,M fabric){
 V palm=g.p;
 V line=palm-shoulder;
 V reach=V(.26*line.x+.073*(id?-1:1),-.082+.036*g.hold,.156).unit();
 if(!id&&side<0) reach=mix(reach,V(.2,-.69,.7).unit(),g.hold).unit();
 float knob=(!id&&side<0)?smooth(sat((g.hold-.53f)*2.32f)):0;
 V wrist=palm-reach*(.137-.044*g.hold)+Y*(.006+.002*g.hold);
 float wroll=(1-g.alert)*(.17+.53*syllable[id]);
 wrist=mix(wrist,palm+V(-.003,.080,-.053),knob);
 V diff=wrist-shoulder;
 V pole=V(side*.15,-.71,-.16);
 V perp=(pole-diff.unit()*pole.dot(diff.unit())).unit();
 float dist=diff.len();
 float angle=sqrtf(max(.001f,.307f*.307f-.25f*dist*dist));
 V elbow=mix(shoulder,wrist,.51)+perp*angle;
 elbow.y=max(.998f,elbow.y);
 form({shoulder,mix(shoulder,elbow,.7),elbow,mix(elbow,wrist,.42),wrist},{.064,.068,.061,.057,.037},fabric,Z,.97,21,26,.003);
 V vec=(wrist-elbow).unit();
 pipe(wrist-vec*.045,wrist+vec*.008,.044,fabric.scale(.65),24,.038);
 for(int k=0;k<5;k++)pipe(wrist-vec*(.043-k*.007),wrist-vec*(.041-k*.007),.044-k*.00088,fabric.scale(.86),19);
 V ax=Y.cross(reach).unit(),up=reach.cross(ax);

 ax=ax*cosf(wroll)+up*(side*sinf(wroll));up=reach.cross(ax);
 if(knob>.001){
  reach=mix(reach,V(0,-.82,.572).unit(),knob).unit();
  ax=Y.cross(reach).unit();up=reach.cross(ax);
 }
 auto f=place(wrist,ax,up,reach);
 float grip=g.hold;
 form({{0,0,-.014},{0,.006,.028},{0,.018*grip,.064},{0,.025*grip,.083},{0,.025*grip,.093}},{.027,.033,.043,.035,.022},flesh,X,.51,19,17);
 for(int i=0;i<4;i++){
  float x=(i-1.5)*.018,l=.068+.009*(i==1)-.008*(i==3);
  float curl=grip;
  if(i!=1)curl+=.48*sat((.53-grip)*4.4)*smooth(sat((g.alert-.46)*3.2));
  V k(x,.022*grip,.078),a(x*1.09,.005+.023*grip,.103),mid(x*1.14,.001+.012*grip,.083+l*.69),tip(x*1.22,-.004-.036*curl,.082+l-.028*curl*curl);
  a=mix(a,V(x,.014,.125),knob);mid=mix(mid,V(x,-.012,.136),knob);tip=mix(tip,V(x,-.036,.106),knob);
  form({k,a,mid,tip,tip+V(0,-.005*curl,.004*(1-curl))},{.0103,.009,.0086,.0068,.002},flesh,X,.92,11,14);
  oval(tip+V(0,.004,.0007),{.0047,.002,.0046},0xf0ad8a,10);
 }
 float sign=-side;
 form({{sign*.018,0,.022},{sign*.036,-.006,.051},{sign*.053,-.013,.071},{sign*(.056-.021*grip),-.021,.096},{sign*(.056-.031*grip),-.022,.11}},{.018,.015,.013,.011,.006},flesh,Y,1,14,15);
 F=f;
}
void person(int id){
 float h=id?.964:1,dir=id?1:-1;
 float flinch=beat(30.56,.22)+beat(54.64,.27)+beat(155.24,.24)+beat(161.73,.32);
 float wrench=span(81,96.6)+span(129.2,146.22);
 float press=(!id)*wrench;
 float side=dir*(.332-.037*span(82,95)-.046*span(132,147)+.072*flinch);
 float move=id?.20*on(50.53,51.6,52.45,54.05)-.108*span(151.85,166)+.082*span(139.1,142):.078*span(119,125)-.079*span(61.1,62.6)-.071*span(14,16.5);
 V at(side+move+.011*pulse(3.64,id),.005*pulse(2.43,id)+.009*syllable[id]+.011*press*cos(rotation()),-.401-.052*flinch+.02*pulse(4.7,id));
 float lean=.078+.10*span(37.6,43)+.143*span(60.2,66.3)+.091*span(70.42,76)+.087*span(81,96)+.143*span(105,113)+.097*span(129,147)-.119*flinch;
 float turnTo=-dir*(.299+.094*checkPartner()-.362*span(51.1,52.78)*id);
 float roll=.021*pulse(3.94,id)+.043*flinch+.024*press*sin(rotation());
 auto back=pose(at+Y*(.96*h),turnTo,lean,roll);
 place(-Y*(.96*h),X*h,Y*h,Z*h);
 M cloth=id?cinnamon:knit;
 player(id?2:0);
 pipe(Y*1.411,Y*1.647,.058,flesh,28);
 form({Y*.76,Y*.98,Y*1.12,Y*1.29,Y*1.385,Y*1.419,Y*1.456},{.171,.181,.168,.193,.211,.174,.076},cloth,X,.66,40,45,.004);
 for(int i=0;i<4;i++){float h=1.434+i*.016;pipe(Y*h,Y*(h+.017),.086-i*.0011,id?ivory:band,36);}
 for(int j=0;j<3;j++)ring(Y*(1.447+.018*j),X,Z,.085-j*.001,.0015,id?gilt:knit,42);
 V sh[2];
 for(int i:{-1,1}){
  V s(i*.173,1.356+.011*syllable[id],.012);
  oval(s,{.066,.067,.073},cloth,24);sh[(i+1)/2]=F.pt(s);
 }
 F=back;
 for(int i:{-1,1})arm(sh[(i+1)/2],goal(id,i),i,id,cloth);
}
void cast(){person(0);person(1);}

const float wall=-1.9665;
const M sleeve(0x295062,WOOL),cuff(0x163244,WOOL),rag(0x1caca9,LINEN),rubber(0x215e60),aqua(0x8aeaec);
V path(float u,int tool){
 if(tool==4)return V(.465+.012*sin(u*8),1.445-.29*smooth(sat((u-20.52)/1.35)),wall);
 if(tool==0)return V(-.33+.462*smooth(sat((u-.4)/1.39)),1.219+.005*sin((u-.65)*4),wall);
 if(tool==1){
  float q=sat((u-6.08)/1.06);
  return V(.104+(.105-.073*q)*sin(PI*(8*q-2.5*q*q)),1.39-.102*q+.018*sin(q*9),wall);
 }
 float f=sat((u-(tool==2?10.06:14.78))/(tool==2?4.35:1.75))*3;
 int lane=min(2,int(f));float a=f-lane;
 float x=.292*(lane%2?1:-1)*cos(PI*sat(a/.85));
 float y=1.443-.147*(lane+(lane<2?smooth(sat((a-.81)/.19)):0.f))-.013*cos(6.28*a);
 return {x,y,wall};
}
struct Mark{float hand,foam,dry;};
Mark stains[700][1200];
void trail(int k,float start,float end){
 for(float u=start;u<=min(t,end);u+=.005){
  V p=path(u,k);int x=(p.x+.6)*1000,y=(p.y-.9)*1000;
  for(int j=-90;j<=90;j++)for(int i=-107;i<=107;i++){
   float d=(k==2||k==4)?sqrtf(i*i+j*j)/88:max(abs(i)/106.f,abs(j)/(k==3?89.f:58.f));
   if(d>1)continue;
   auto &m=stains[y+j][x+i];float v=k<2?sat((1-d)*4.8+.42*(N((x+i)*.035,(y+j)*.24)-.5)):sat((1-d)*12);
   if(k==2||k==4)m.foam=max(m.foam,v);else if(k==3)m.dry=max(m.dry,v);else m.hand=max(m.hand,v);
  }
 }
}
void surfaces(int &k,V&c,V&n,V p){
 if(k!=TILE){roomSurface(k,c,n,p);return;}
 float x=p.x,y=p.y;
 V base=c;
 roomSurface(k,c,n,p);
 float grit=N(177*x,146*y);
 float heat=gauss((y-1.21)/.32)*(.63*gauss((x+.19)/.31)+.62*gauss((x-.25)/.34));
 float haze=heat*(.48+.53*fb(x*11,y*9)+.11*grit);
 float drop=sat((N(x*128,y*137)-.86)*11)*heat;
 c=mix(base,c,.24)*mix(V(1,1,1),V(.73,.56,.32),sat(haze+.36*drop));
 int i=int((x+.6)*1000),j=int((y-.9)*1000);
 if(i<0||i>=1200||j<0||j>=700)return;
 auto m=stains[j][i];
 float sauce=pow2k((x+.144)/.026)+pow2k((y-1.215)/.037);
 if(sauce<1+.43*grit||pow2k(x+.102)+pow2k(y-1.245)<.000049||pow2k(x+.172)+pow2k(y-1.265)<.000022)c=V(.39,.027,.004);
 float f=N(x*55,y*784+sin(x*41)*2);
 c=mix(c,base,sat(m.hand*(.87+.13*f)+m.dry));
 float bubbles=fb(x*60,y*61);
 float wet=sat(m.foam*(1-m.dry)*(.78+.33*bubbles));
 c=mix(c,V(1.18,1.30,1.36)*(.91+.31*grit+.11*sin(258*y+8*sin(x*35))),wet);
}
void flatHand(V p,bool other=false){
 auto a=pose(p,0,0,other?.12:-.19);
 V wrist(.086,-.057,.061);
 form({V(.72,.18,.56),V(.37,-.088,.26),V(.244,-.099,.171),wrist},{.14,.071,.058,.039},other?ivory:sleeve,Y,.96,28,22,.002);
 pipe(wrist,wrist+V(.041,-.019,.036),.043,other?biscuit:cuff,30,.048);
 oval({.036,-.022,.03},{.064,.045,.025},skin,28);
 for(int i=0;i<4;i++){
  V v(.033,.009-.017*i,.027);
  form({v,v+V(-.046,.014,.001),v+V(-.091+.006*abs(i-1),.014,.001),v+V(-.103+.006*abs(i-1),.012,-.002)},{.011,.01,.009,.003},skin,Y,1,14,12);
 }
 form({{.071,-.012,.029},{.047,.023,.025},{.003,.04,.023},{-.008,.038,.023}},{.019,.014,.011,.003},skin,X,1,16,16);
 F=a;
}
void cloth(V p,bool wide=false,bool other=false){
 float shake=(frame>=171&&frame<188)?ramp(7.14,7.37)*(.31+.32*sin((t-7.37)*30)):0;
 auto a=pose(p+V(.081*(1-cos(shake))-.073*sin(shake),-.073*(1-cos(shake))-.081*sin(shake),0),0,0,shake);float h=wide?.092:.061;
 cushion({0,0,.014},{.11,h,.014},other?sunflower:rag);
 for(int s:{-1,1})for(float j:{.008f,.015f})pipe({s*(.108-j),-h*.88,.025},{s*(.108-j),h*.88,.025},.0019,ivory,9);
 flatHand({0,0,.019},other);F=a;
}
void brush(V p){
 auto a=place(p);
 float angle=15*(frame>=(2*242)?max(0.f,t-20.52f):min(4.35f,max(0.f,t-10.06f)));
 for(int j=0;j<5;j++)for(int i=0;i<44;i++){
  V u=V(cos(angle+i*TAU/44),sin(angle+i*TAU/44),0);
  V o=u*(.041+j*.0105);pipe(o,o+Z*.037,.005,((i+j)/5)%2?porcelain:aqua,6);
 }
 pipe(Z*.034,Z*.055,.088,rubber,64,.083);
 pipe(Z*.055,Z*.084,.082,porcelain,64,.061);
 ring(Z*.057,X,Y,.082,.003,gilt,80);
 for(int i=0;i<5;i++){
  V r=V(cos(angle+i*TAU/5),sin(angle+i*TAU/5),0);
  pipe(r*.046+Z*.085,r*.078+Z*.061,.005,rubber,10);
 }
 V ax(.72,-.52+.33*(1-smooth(sat((p.y-1.16)/.14))),.46);ax=ax.unit();
 V o=Z*.091;
 oval(o,{.05,.052,.041},porcelain,40);
 pipe(o,o+ax*.298,.023,porcelain,40,.021);
 pipe(o+ax*.1,o+ax*.28,.024,rubber,40);
 oval(o+ax*.075+Z*.03,{.017,.013,.009},aqua,24);
 // Fingers follow the cylindrical grip, with the thumb crossing from the other side.
 V palm=o+ax*.187;
 V side=Z.cross(ax).unit(),up=(ax.cross(side)+side*.54).unit(),out=ax.cross(up).unit();
 auto point=[&](float along,float height,float front){return palm+ax*along+up*height+out*front;};
 V w=point(.052,.008,.072);
 V arm=V(1.2,-.075,1.02).unit();
 form({w+arm*.026,w,point(.026,.009,.049),point(-.012,.009,.043),point(-.036,.008,.041),point(-.044,.006,.038)},
 {.029,.032,.043,.042,.031,.004},skin,up,.63,40,42);
 for(int i=0;i<4;i++){
  float shift=(i-1.5)*.020,rr=.0106-i*.00047;
  vector<V> path;vector<float> sizes;
  for(int j=0;j<=8;j++){
   float ang=-.99+j*(3.92-i*.104)/8;
   path.push_back(point(shift+.002*sin(ang),.033*cos(ang),.033*sin(ang)));
   sizes.push_back(rr*(j==0?.18:j==1?.85:j==8?.23:1));
  }
  form(path,sizes,skin,ax,1,24,40);
 }
 form({point(.013,-.008,.045),point(-.009,-.025,.039),point(-.033,-.034,.023),point(-.051,-.032,.001),point(-.053,-.025,-.019),point(-.053,-.012,-.026)},
 {.023,.019,.014,.012,.01,.002},skin,ax,.9,30,36);
 form({w,w+arm*.032,w+arm*.15,w+V(.237,-.045,.168),w+V(.57,.19,.415)},{.033,.041,.051,.064,.092},sleeve,up,1,36,36);
 pipe(w+arm*.016,w+arm*.048,.039,cuff,44,.043);
 F=a;
}
void stage(){
 trail(0,.4,1.8);trail(1,6.08,7.14);trail(2,10.06,14.41);trail(3,14.78,16.53);
 if(frame<(2*34))cloth(path(t,0)+V(-.117*(1-ramp(0,.4))+.238*ramp(1.8,2.43),-.13*ramp(1.8,2.5),.168*(1-ramp(0,.4))+.18*ramp(1.8,2.5)));
 if(frame>=(2*70)&&frame<188){
  float drop=ramp(7.14,7.43),shake=drop*sin((t-7.37)*30);
  cloth(path(min(t,7.14f),1)+V(.035*drop,.028*shake-.087*drop,.157*(1-ramp(5.83,6.08))+.115*drop));
 }
 if(frame>=(2*100)&&frame<(2*177))brush(path(t,2)+V(.246*(1-ramp(8.48,10.06))+.224*ramp(14.41,14.75),-.129*(1-ramp(8.38,9.4)),.38*(1-ramp(9.4,10.06))+.178*ramp(14.41,14.75)));
 if(frame>=(2*177)&&frame<(2*204))cloth(path(t,3)+V(.42,-.22,.12)*ramp(16.51,16.97)+Z*(.086*(1-ramp(14.74,14.78))+.143*ramp(16.53,16.67)),true);
 if(frame>=(2*119)&&frame<(2*200)){
  for(int i=0;i<650;i++){
   float u=10.08+R()*4.312;V d=turn(i*2.4);
   V q=path(u,2)+V(d.x,d.z,0)*R(.012,.087);
   float r=R(.0016,.008)*sat(1-(t-u)*.078);
   if(u>t||stains[int((q.y-.9)*1000)][int((q.x+.6)*1000)].dry>.1)continue;
   oval(q+Z*.005,{r,r,r*.74},i%3?M(0xf7ffff):M(0xd1f3ff),9);
  }
 }
 if(frame>=(2*242)){
  trail(4,20.52,22);
  brush(path(t,4)+V(.1,-.13,.24)*(1-ramp(20.16,20.52)));
 }
 if((frame>=188&&frame<200)||(frame>=(2*49)&&frame<(2*70))||(frame>=(2*218)&&frame<(2*242))){
  auto back=pose({-.31,0,-.881},2.53,0);
  player(0);
  pipe(Y*1.43,Y*1.64,.057,flesh,36);
  form({Y*.89,Y*1.19,Y*1.402,Y*1.46},{.182,.17,.225,.085},sleeve,X,.7,48,60,.002);
  pipe(Y*1.431,Y*1.513,.083,cuff,44);
  for(int i:{-1,1}){V sh(i*.175,1.39,0);oval(sh,{.079,.078,.081},sleeve,30);
   pipe(sh,sh+V(i*.084,-.505,.094),.074,sleeve,30,.044);
  }F=back;
 }
}

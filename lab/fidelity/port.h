void instruments(V pos,float size,bool orbitView){
 Frame prev=place(pos,X*size,Y*size,Z*size);
 M blue(V(.062,.39,.59),LIGHT),green09(V(.23,1.45,1.08),LIGHT),warm09(V(1.88,.81,.22),LIGHT),white(V(.55,.89,1.2),LIGHT);
 for(int i=-2;i<=2;i++)panel({0,.037*i,0},X*.394,Y*.0007,blue);
 for(int i=-8;i<9;i++)panel({i*.024,0,0},Y*.148,X*.0006,blue);
 V p(-.128,0,.001);
 if(orbitView){
  for(int i=0;i<3;i++)ring(p,X,Y,.024+i*.021,.00065,white,60);
  for(int i=0;i<36;i++){
   V n={cosf(i*TAU/36),sinf(i*TAU/36),0};
   beam(p+n*.065,p+n*(i%3?.061:.056),.00094,.00094,white);}
  beam(p+V(-.066,.023,.001),p+V(.066,-.023,.001),.0016,.0016,green09);
  beam(p,p+V(.048,.036,.001),.002,.002,warm09);
  label(27,{.016,.057,.002},.108,.013,V(2,3,4));
  label(56,{.139,.058,.002},.066,.013,V(2,3,4));
 }
 for(int j=0;j<(orbitView?2:3);j++){
  float x=orbitView?-.04f:-.109f,w=orbitView?.228f:.297f;
  V last;
  float y=.046f-j*.047f-(orbitView?.043f:0.f);
  if(!orbitView)label(32+j,{-.159,y,.002},.076,.012,V(2,3,4));
  for(int i=0;i<=142;i++){
   float t=i/142.f;
   V q(x+t*w,y+.008*sin(t*14+j*2)+.003*sin(t*50+j)+.002*sin(t*96)+.002*R(-1,1),.002);
   if(i)beam(last,q,.0016,.0016,j==0?green09:j==1?white:warm09);
   last=q;}
 }
 F=prev;
}
const M ivory09(0xdad9c9,FABRIC),poly(0xe4e2d8),carbon(0x222626),buckle(0x626569,ALLOY),navy(0x242e39),flame(0xec5922);
void screw(V p,float r=.006){
 pipe(p,p+Z*(r*.4),r,nickel,10);
 pipe(p+Z*(r*.4),p+Z*(r*.45),r*.48,coal,6);
}
void rack(V p,float w,float h,int number){
 Frame b=place(p);
 M face=number%3?M(0xaeafa5,ALLOY):navy;
 box({0,0,-.09},{w,h,.17},iron);
 box({},{w-.006,h-.006,.009},face);
 for(int i:{-1,1})for(int j:{-1,1})screw({i*(w*.5f-.016),j*(h*.5f-.016),.005});
 int id=number%4;
 box({-.041,h*.34,.006},{w*.53,.031,.005},poly);
 label(32+id,{-.041,h*.34,.009},.154,.019,carbon);
 int cols=number%3+4;
 for(int k=0;k<cols;k++){
  float x=(k+.5f-cols*.5f)*.071;
  V a(x,-.007,.006);
  if(id==1){
   pipe(a,a+Z*.014,.027,iron,24);
   pipe(a+Z*.014,a+Z*.037,.021,poly,16);
   beam(a+Z*.038,a+Z*.038+V(R(-.012,.012),.014,0),.003,.004,coal);
  }else if(id==2){
   box(a,{.053,.071,.018},carbon);
   for(int k=0;k<7;k++)box(a+V(0,k*.01-.03,.012),{.048,.003,.004},buckle);
  }else{
   pipe(a,a+Z*.009,.015,coal,6);
   pipe(a+Z*.009,a+Z*.017,.012,nickel,10);
   V q=a+Z*.034+Y*(R()<.3?-.015f:.015f);pipe(a+Z*.014,q,.005,nickel);
   oval(q,.0075,k==3?flame:coal,8);
   if(k%3==0)for(int j:{-1,1})pipe(a+X*(j*.023),a+X*(j*.023)+Z*.039,.003,nickel);
  }
  box(a-Y*.058,{.054,.017,.003},poly);
  for(int j=0;j<14;j++)box(a+V(-.022+.003*j,-.058,.002),{.0017,R(.004,.011),.001},coal);
  if(id==3||id==0)pipe(a+Y*.04,a+Y*.04+Z*.006,.004,R()<.45?M(V(.21,1.6,.71),LIGHT):coal);
 }
 F=b;
}
void blanket(V p,float w,float h){
 Frame q=place(p);
 box({0,0,-.066},{w,h,.12},ivory09);
 int m=36;
 auto vert=[&](int i,int j){
  float x=i/float(m),y=j/float(m);
  float a=powf(max(.0f,sinf(x*PI)*sinf(y*PI)),.33f);
  float crease=powf(abs(cosf(x*7+y*11+N(x*4,y*4)*2)),8);
  return V((x-.5f)*w,(y-.5f)*h,a*(.055f+.023f*fb(5*x,7*y)-.014f*crease)+R(-.0014,.0014));
 };
 V vs[37][37];for(int i=0;i<=m;i++)for(int j=0;j<=m;j++)vs[i][j]=vert(i,j);
 for(int i=0;i<m;i++)for(int j=0;j<m;j++)quad(vs[i][j],vs[i+1][j],vs[i+1][j+1],vs[i][j+1],ivory09);
 for(int i:{-1,1}){
  box({w*.49f*i,0,0},{.014,h,.025},cream);
  box({0,h*.49f*i,0},{w,.014,.025},cream);}
 F=q;
}
void handle09(V p,float l,M m){
 for(int t:{-1,1}){
  V a=p+X*(l*.5*t);
  box(a,{.052,.062,.03},buckle);pipe(a,a+Z*.082,.013,nickel,12);
  pipe(a+Z*.081,a+Z*.081-X*(t*.032),.019,coal,12);
 }
 pipe(p+Z*.081-X*(l*.5),p+Z*.081+X*(l*.5),.014,m,20);
}
void loom(V a,V b,V c,V d,int count){
 for(int i=0;i<count;i++){
  V t(i*.009f,.007f*(i%2),.01f*(i%3));
  cable(a+t,b+t+V(0,R(-.05,.05),0),c+t,d+t,.0053,i%7==1?M(0xc6a45d):i%9==3?navy:ivory09,36);
  for(V p:{a+t,d+t})pipe(p-Z*.032,p+Z*.027,.007,iron,10);
 }
}
// Soft stowage with two tension bands. The shell sinks beneath the webbing.
void stowage(){
 Frame save=place({-.061,-.698,.068});
 M canvas(0xe2d9bd,23),strap(0x484c48,23);
 box({0,0,-.018},{.556,.696,.057},carbon);
 auto surface=[](float x,float y){
  float d=min(.289f-fabsf(x),.35f-fabsf(y));
  float seal=expf(-1800*powf(abs(x)-.181f,2));
  float g=fb(x*9+25,y*9+23);
  float fold=.007f*powf(fabsf(sinf(y*25+x*8+g*6)),6);
  return .053f+smooth(sat(d*14))*(.135f+.032f*g-fold-.041f*seal);
 };
 auto pt=[&](float x,float y){return V(x,y,surface(x,y));};
 for(int i=0;i<80;i++)for(int j=0;j<90;j++){
  float x=i*.007f-.28f,y=j*.0076f-.342f;
  quad(pt(x,y),pt(x+.007,y),pt(x+.007,y+.0076),pt(x,y+.0076),canvas);}
 box({0,0,.025},{.56,.684,.056},canvas);
 for(int s:{-1,1}){
  for(int i=0;i<80;i++){
   float x=i*.007f-.28f;
   pipe(pt(x,s*.32),pt(x+.007,s*.32),.0056,ivory09,6);}
  float x=s*.181;
  for(int j=0;j<90;j++){
   float y=j*.0076f-.342f;
   auto band=[&](float u,float v){return pt(x+u,v)+Z*.009;};
   for(int k=-3;k<3;k++){
    float u=k*.009f;
    quad(band(u,y),band(u+.009,y),band(u+.009,y+.0076),band(u,y+.0076),strap);}
   for(int e:{-1,1})if(j%2)pipe(band(e*.021,y),band(e*.021,y+.006),.0013,cream,4);
  }
  for(int e:{-1,1})box({x,e*.342,.029},{.055,.016,.077},strap);
  V a(x,.073f*s,.182);
  box(a,{.073,.092,.039},navy);
  box(a+Z*.021,{.056,.063,.017},buckle);
  box(a+Z*.031,{.043,.048,.006},carbon);
  box(a+Z*.037,{.051,.008,.009},nickel);
 }
 box({0,.056,.218},{.224,.128,.017},ivory09);
 label(60,{0,.078,.229},.173,.026,navy);
 for(int k=0;k<42;k++)box({-.078+.0038*k,.026,.228},{R(.001,.003),.032,.001},coal);
 cable({-.122,-.152,.175},{-.146,-.232,.351},{.164,-.236,.28},{.126,-.156,.181},.012,flame);
 F=save;
}
void filterPanel(){
 Frame b=place({-.076,.597,.063});
 box({},{.559,.457,.043},poly);
 box({-.089,.007,.024},{.296,.376,.014},buckle);
 V a(-.089,.025,.042);
 pipe(a,a+Z*.027,.139,navy,56);
 for(int j=-7;j<=7;j++){
  float x=j*.016f,dy=sqrtf(.0169f-x*x);
  box(a+V(x,0,.03),{.005,dy*2,.011},iron);
  box(a+V(0,x,.034),{dy*2,.005,.008},buckle);}
 for(float r:{.04f,.113f,.133f})ring(a+Z*.042,X,Y,r,.004,nickel,48);
 pipe(a,a+Z*.051,.035,buckle,28);
 label(59,{-.088,-.144,.034},.22,.026,cream);
 for(int j=0;j<3;j++){
  V p(.166,.137-j*.119,.022);
  box(p,{.146,.09,.007},navy);
  label(38+j,p+Y*.021+Z*.005,.104,.018,cream);
  for(int k=-2;k<=2;k++)box(p+V(k*.021,-.019,.009),{.012,.016,.011},k==1?flame:buckle);}
 for(int s:{-1,1})for(int j:{-1,1})screw({s*.26,j*.212,.024});
 F=b;
}
// Replace repeated switch racks with a framed air manifold and protected duct.
void manifold(){
 Frame old=place({-.076,0,.051});
 box({0,0,-.008},{.566,.702,.041},M(0x485359,ALLOY));
 box({0,.305,.021},{.353,.056,.014},navy);
 label(46,{0,.305,.032},.272,.027,ivory09);
 for(int side:{-1,1}){
  box({side*.262,0,.026},{.026,.699,.023},buckle);
  for(int k=-2;k<=2;k++)screw({side*.262,k*.154,.039},.008);
 }
 box({0,.029,.035},{.427,.308,.049},carbon);
 for(int j=-9;j<=9;j++)box({0,.03+j*.015,.063},{.405,.005,.014},buckle);
 for(int i:{-1,1}){
  V a(i*.133,.156,.069);
  pipe(a-Y*.354,a,.026,nickel,20);
  for(float y:{-.337f,-.289f,-.033f}){
   V v=a+Y*y;
   pipe(v,v+Y*.032,.037,brass,6);
  }
  pipe(a-Y*.337,a-Y*.337+Z*.057,.042,iron,22);
  for(int j=0;j<3;j++){
   V v=a-Y*.337+Z*(j*.02);
   pipe(v,v+Z*.009,.045,nickel,24);
  }
  V c=a-Y*.337+Z*.061;
  pipe(c,c+Z*.012,.035,navy,8);
  box(c+Z*.017,{.046,.013,.017},i<0?flame:ivory09);
  box({i*.133,-.258,.036},{.185,.036,.012},poly);
  label(i<0?54:55,{i*.133,-.258,.044},.124,.018,carbon);
  pipe(a-Z*.063,a+Z*.037,.034,nickel,16);
 }
 for(int k=-2;k<=2;k++)pipe({-.214f,.213f+k*.017f,.061},{.184f,.213f+k*.017f,.061},.006,k==1?flame:ivory09);
 box({.087,.213,.063},{.031,.099,.029},navy);
 F=old;
}
void checklist(){
 float r=-.078;
 Frame old=place({.07,-.912,.14},{cosf(r),sinf(r),0},{-sinf(r),cosf(r),0},Z);
 box({0,0,-.036},{.441,.535,.072},navy);
 for(int i=0;i<3;i++)box({.004f*i,0,.002f*i},{.388,.489,.002},ivory09);
 M ink(0x243a49);
 box({0,.215,.015},{.22,.053,.028},buckle);
 box({0,.194,.032},{.161,.015,.012},carbon);
 label(47,{0,.143,.008},.253,.033,ink);
 for(int i=0;i<6;i++){
  float y=.084-i*.054;
  label(32+i,{-.097,y,.009},.122,.014,ink);
  for(int j=0;j<2;j++){
   float w=.083f+.024f*sinf(7*i+j*2);
   box({.052,y-.01f*j,.009},{w,.003,.001},ink);
  }
  box({.145,y,.009},{.026,.025,.001},ink);
  box({.145,y,.011},{.022,.021,.001},poly);
  if(i<4)beam({.133f,y-.008f,.014},{.164f,y+.016f,.014},.005,.004,navy);
 }
 box({.188,-.041,.014},{.047,.094,.009},ochre);
 pipe({-.211,-.186,.031},{-.211,.143,.031},.012,navy,14);
 pipe({-.211,.091,.031},{-.211,.15,.031},.014,nickel,14);
 box({-.211,-.047,.028},{.038,.031,.067},carbon);
 F=old;
}
void port(){
 eye={-.662,1.56,3.07};target={.05,1.476,0};fov=75;shift=0;
 exposure=.86;sun=V(-.424,.284,-1).unit();
 V center(0,1.62,0);
 Frame save=place(center);
 panel({0,0,-.068},X*1.87,Y*1.87,glass);
 for(int side:{-1,1}){
  V a=side<0?V(-1.42,1.06,1.19):V(1.18,.57,2.15);
  box(a,{.413,.071,.058},iron);
  box(a-Z*.032,{.374,.047,.011},M(side==1?V(4,2.2,.85):V(1.4,2.7,4),LIGHT));
  for(int i=0;i<6;i++){
   V p(.57*i-1.42,side*1.386,1.51);
   box(p,{.55,.096,2.51},ivory09);
   pipe(p-Y*(side*.08)-Z*1.25,p-Y*(side*.08)+Z*1.25,.031,iron,16);
   box({side*1.771f,i*.478f-1.18f,2.156},{.091,.47,1.21},ivory09);
  }
 }
 for(int t:{-1,1})box({t*2.08,0,1.32},{.12,4.22,4.25},iron);
 box({0,0,3.64},{4.3,3.75,.13},navy);
 for(int i=0;i<4;i++)box({.8f*i-1.32f,1.14f,3.51},{.49,.028,.1},M(V(.26,.38,.48),LIGHT));
 // Pressure window and its retaining rings, gasket, and eight separate covers.
 for(int i=0;i<8;i++){
  V u=disk(i*TAU/8);u={u.x,u.z,0};V v=Z.cross(u);
  Frame f=place({},u,v,Z);
  for(int j=0;j<4;j++){
   float r=.832+j*.042;
   box({r,0,-.19+j*.064},{.056,r*.832,.33},j==0?carbon:j==1?nickel:j==2?coal:poly);
  }
  for(int j=-6;j<=6;j++)screw({.965f,.056f*j,.169},.011);
  box({1.8,0,-.03},{1.67,1.67,.19},iron);
  box({1.26,0,.09},{.53,.837,.088},buckle);
  if(i%2==0)blanket({1.27,0,.141},.511,.824);
  else {
   for(int j=-1;j<2;j++)rack({1.275,j*.267,.15},.506,.262,i*3+j);
  }
  box({1.19,.453,.165},{.38,.093,.067},navy);
  for(int j=-1;j<=1;j++)pipe({1.03,.451+j*.024,.21},{1.55,.451+j*.024,.21},.011,j==1?brass:ivory09,16);
  F=f;
 }
 box({0,1.135,.235},{.459,.081,.022},navy);
 label(26,{0,1.135,.247},.337,.051,cream);
 box({0,.974,.196},{.279,.056,.016},poly);label(27,{0,.974,.206},.226,.027,navy);
 for(int t:{-1,1}){
  handle09({0,t*.944f,.174},.46,t<0?flame:ivory09);
  for(int j:{-1,1}){
   V p(j*.643f,t*.66f,.18);
   box3(p,V(.114f,j*t*-.114f,0),V(.046f,j*t*.046f,0),Z*.047,coal);
   pipe(p,p+Z*.043,.032,nickel,24);
   pipe(p+Z*.043,p+Z*.052,.019,navy,10);}
  Frame f=place({1.43f*t,0,.52},{.695,0,.719f*t},Y,{-.719f*t,0,.695});
  box({0,0,-.103},{.894,3.4,.257},carbon);
  for(int i=-5;i<6;i++){
   if(t<0&&(i==2||i==-3||i==-4))continue;
   if(t>0&&i>=-4&&i<=3)continue;
   rack({-.076*t,i*.237,.052},.568,.232,13+i+2*t);
  }
  for(int i=0;i<2;i++){
   float x=t*(.266+i*.055);
   pipe({x,-1.43,.108},{x,1.56,.108},.023,ivory09,16);
   for(int j=-4;j<=4;j++)pipe({x,j*.29,.108},{x,j*.29+.035,.108},.0255,navy,16);}
  if(t>0){
   manifold();
   stowage();
   filterPanel();
  }else handle09({.066,.724,.114},.32,flame);
  if(t<0){
   checklist();
   box({.07,.47,.046},{.51,.208,.048},navy);
   box({.07,.47,.074},{.434,.176,.018},M(V(.011,.056,.069),LIGHT));
   instruments({.07,.47,.085},1,false);
  }
  F=f;
  for(int j=-1;j<2;j++){
   V p(.998*t,j*.27,.188);
   if((t>0&&j!=0)||(t<0&&j==-1)){
    pipe(p,p+Z*.042,.038,buckle,18);
    pipe(p+Z*.043,p+Z*.058,.031,navy,12);
    screw(p+Z*.058,.017);
    continue;
   }
   V axis(-.719*t,0,.695);
   V end=t==1?V(1.285,.036,.57):V(-1.404,j*.24,.69);
   float r=t>0?.047:.022;
   pipe(end-axis*.113,end,r*1.26,nickel,32);
   for(int b=0;b<4;b++)pipe(end-axis*(.019*b),end-axis*(.019*b+.009),r*1.33,coal,18);
   pipe(p,p+Z*.055,r*1.51,buckle,24);
   pipe(p+Z*.055,p+Z*.089,r*1.29,navy,16);
   auto arc=[&](float u){
    float v=1-u;
    V a=p+Z*.073,b=p+Z*(j?.37f:.56f);
    V c=end+axis*.204f+Y*(t>0?-.13f:j==0?-.28f:.016f);
    return a*(v*v*v)+b*(3*u*v*v)+c*(3*u*u*v)+end*(u*u*u);
   };
   for(int i=0;i<84;i++){
    V a=arc(i/84.f),b=arc((i+1)/84.f);
    M skin=t>0?ivory09:j?navy:flame;
    pipe(a,b,r,skin,16);
    if(t>0||i<11||i>72)pipe(a,(a+b)*.5,r*1.087,i<7||i>77?nickel:t>0?M(0x847e6c,23):coal,16);
    if(i==17||i==58)pipe(a,arc((i+3)/84.f),r*1.111,t<0?cream:navy,16);
   }
  }
  if(t<0)loom({1.46f*t,.76,.79},{1.21f*t,.73,.38},{1.11f*t,.28,.57},{.69f*t,.846,.223},9);
  if(t>0)loom({1.58,.91,.88},{1.38,1.27,.92},{.86,.81,.43},{.72,.826,.231},6);
  else loom({1.31f*t,-.42,.61},{1.29f*t,-.92,.55},{.81f*t,-.84,.49},{.82f*t,-.68,.22},13);
  for(int j=0;j<4;j++)blanket({t*1.815f,-1.112f+.698f*j,1.08},.413,.67);
  V bar={t*1.63f,-1.41,1.05};
  pipe(bar,bar+Y*2.8,.025,flame,20);
 }
 box({.77,-.93,.222},{.564,.123,.267},navy);
 for(int j=0;j<2;j++){
  V a(.63+j*.28,-.927,.358);
  box(a,{.247,.081,.013},flame);
  label(j==0?28:43,a+Z*.008,.204,.039,cream);
 }
 for(int i=0;i<3;i++){
  V p(-1.66+.066*i,1.3,1.38);
  cable(p,p-Y*.418-Z*.14,V(-1.67,.53+.041*i,.92),V(-1.54,.186+.039*i,.82),.012,i==1?flame:carbon);
 }
 for(int t:{-1,1}){
  for(int j=0;j<7;j++){
   float y=(j-3)*.212;
   V p(t*.891,y,.097);
   if(abs(y)>.42)continue;
   box(p,{.035,.123,.011},t==1?navy:poly);
   for(int k=0;k<11;k++)box(p+V(.003*t,.01*k-.05,.007),{k%3?.009:.019,.0016,.002},t==1?cream:coal);
  }
 }
 // Latch lever and inspection strip
 for(int j=0;j<2;j++){
  V p(.659f,j==1?.716f:-.726f,.186f);
  pipe(p,p+Z*.077,.038,nickel,30);
  beam(p+Z*.078,p+Z*.079+X*.114,.032,.018,iron);
  pipe(p+Z*.079+X*.065,p+Z*.079+X*.158,.019,flame,18);
 }
 // folded work surface and laptop
 Frame f=place({-.35,-.986,.73},X,V(0,.906,-.424),V(0,.424,.906));
 box({0,0,-.068},{.672,.401,.028},coal);
 box({0,0,-.051},{.61,.345,.012},M(V(.011,.046,.061),LIGHT));
 instruments({0,.045,-.041},1.46,true);
 for(int i=-4;i<=4;i++){
  box({i*.064,-.127,-.041},{.059,.023,.002},M(V(.03,.17,.29),LIGHT));
  label(32+(i+4)%8,{i*.064,-.127,-.039},.047,.008,V(2,3,4));}
 F=f;
 box({0,-1.204,.886},{2.35,.124,1.27},ivory09);
 F=save;
}

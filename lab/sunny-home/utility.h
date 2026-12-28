// Face the object from +Z. A washer and a vented hamper are separate props.
void detergent(V p,float h,M m,bool pump=false){
 auto f=place(p);
 float w=h*.185;
 cylinder({},w,h*.67,m);cylinder(Y*(h*.67),w,.17*h,m,w*.565);
 cylinder(Y*(h*.84),w*.605,.135*h,pump?brass:ivory);
 cylinder(Y*(h*.18),w+.0008,.32*h,M(0xfff1d4));
 oval({0,.358*h,w+.001},{w*.46,h*.064,.0015},blue,20);
 if(pump){
  cylinder(Y*(.966*h),.006,.024,steel);
  pipe(Y*(.966*h+.024),Y*(.966*h+.024)-X*.044,.005,steel,18);
 }
 F=f;
}
void washer(V at){
 auto f=place(at);
 const M gloss(0xf2eee4,KPAINT),rubber(0x252d2c);
 box({0,.431,0},{.592,.825,.584},gloss);
 for(int i:{-1,1})for(int j:{-1,1})cylinder({i*.242,0,j*.24},.021,.02,rubber);
 V p={0,.402,.292};
 pipe(p,p+Z*.023,.246,steel,104);
 pipe(p+Z*.023,p+Z*.035,.232,rubber,104);
 pipe(p+Z*.035,p+Z*.038,.185,M(0x4c5c66,MIRROR),108);
 for(int j=0;j<5;j++)ring(p+Z*(.034-j*.001),X,Y,.187+j*.007,.0024,j==4?steel:ironK,96);
 box({0,.752,.295},{.59,.143,.011},porcelain);
 box({-.201,.762,.302},{.175,.107,.009},gloss);
 box({-.201,.788,.307},{.141,.009,.004},steel);
 p={-.035,.759,.303};
 pipe(p,p+Z*.029,.051,ironK,56);
 pipe(p+Z*.029,p+Z*.033,.046,steel,56);
 ring(p+Z*.034,X,Y,.041,.001,porcelain,76);
 for(int j=-6;j<=6;j++){
  V v(.062*sin(.405*j),.062*cos(.405*j),0);
  pipe(p+v,p+v+Z*.002,.0025,ironK,10);
 }
 box({.151,.763,.304},{.203,.078,.01},rubber);
 for(int i=-2;i<3;i++)pipe({.151+.036*i,.707,.30},{.151+.036*i,.003+.707,.304},.008,steel);
 for(int i=0;i<4;i++)box({.11+.015*i,.76,.310},{.007,.019,.001},M(V(.24,.79,.73),LIGHT));
 ring({.235,.763,.31},X,Y,.015,.0015,porcelain,20);
 box({-.208,.078,.293},{.089,.057,.003},gloss);
 F=f;
}
void terry(V p,M m){
 cushion(p+Y*.034,{.201,.035,.135},m);
 for(int s:{-1,1})for(int j=0;j<3;j++)
  box(p+V(0,.022+j*.008,s*.135),{.348,.002,.001},ivory);
}
void basket(V p){
 auto f=place(p);
 M wicker(0xc69254,WOOD);
 cylinder({},.177,.018,walnut);
 for(int i=0;i<52;i++)pipe(turn(i*TAU/52)*.163,turn(i*TAU/52)*.212+Y*.398,.0058,wicker,8);
 for(int i=0;i<29;i++)ring(Y*(i*.014+.007),X,Z,.164+i*.00172,i==28?.009:.0058,i%5==0?ashWood:wicker,68);
 for(int i:{-1,1})for(int j=0;j<26;j++){
  auto grip=[&](int k){float a=k*PI/26;return V(.2*i,.397+.079*sin(a),.072*cos(a));};
  pipe(grip(j),grip(j+1),.008,walnut,8);
 }
 for(int j=0;j<3;j++){
  auto q=pose({0,.294+.053*j,0},j*1.37,-.07);
  cushion({},{.134,.044,.136},j==2?ivory:seafoam);F=q;
 }
 grid([&](float u,float v){
  float bend=min(1.f,v*2.5f);
  return V(.23*(u-.5)+.054,.439+.012*sin(18*u+v)-max(0.f,v-.335f)*.43,.06+.147*sin(bend*1.57)+.02*sin(26*u+v));},clay,72,50);
 F=f;
}
void laundry(){
 auto w=pose({-4.28,0,4.30},PI,0);
 washer({.213,0,.33});
 for(int i:{-1,1}){
  float x=i<0?-.690:.921,wd=i<0?1.155:.785;
  box({x,.437,.311},{wd,.818,.598},walnut);
  for(int j:{-1,1})door({x+.25*wd*j,.459,.615},wd/2,.775,sage);
 }
 box({0,.868,.352},{2.587,.041,.71},kStone);
 for(int j=0;j<2;j++){
  float y=1.49+.478*j;
  box({.172,y,.165},{2.193,.038,.308},ashWood);
  for(int i:{-1,1})box({.172+.922*i,y-.11,.053},{.027,.197,.097},brass);
  for(int i=0;i<3;i++)detergent({-.718+.122*i,y+.019,.157},.228+.07*((i+j)%3),i%2?blue:porcelain);
 }
 sprig({.864,1.989,.173},.514,12,porcelain);
 for(int j=0;j<5;j++)terry({.731,1.51+.067*j,.157},j%2==0?seafoam:ivory);
 for(int j=0;j<3;j++)terry({.843,.89+.066*j,.281},j==2?clay:linen);
 for(int j=0;j<3;j++)detergent({-.09+.124*j,.89,.17},.215+j*.057,j==0?blue:j==1?porcelain:melon);
 pipe({-1.155,2.31,.476},{-.496,2.31,.476},.011,walnut);
 for(int i=0;i<2;i++)pipe({-1.15+.648*i,2.31,.476},{-1.15+.648*i,2.9,.476},.008,brass);
 for(int i=0;i<3;i++){
  auto h=pose({-.938+.152*i,2.306,.476},1.09,0);
  ring({0,-.022,0},X,Y,.029,.004,brass);
  for(int s:{-1,1})pipe({0,-.054,0},{s*.204,-.14,0},.011,ashWood);
  pipe({-.199,-.141,0},{.199,-.141,0},.006,ashWood);F=h;
 }
 basket({.867,0,1.21});
 F=w;
}
void bath(){
 // Joints and terracotta accent tiles, a mirrored sink and a screened shower.
 for(int i=0;i<8;i++)for(int j=0;j<9;j++)box({-2.673+.304*i,.004,1.617+.314*j},{.302,.008,.312},M(0xc8bbab,STONE).scale(R(.92,1.05)));
 towelRail({-.372,1.204,3.603},-PI/2);
 for(int i=0;i<7;i++)for(int j=0;j<5;j++)box({-2.656+.322*i,.157+j*.306,4.286},{.32,.302,.025},M(0xe3d6be,TILE).scale(R(.9,1.1)));
 box({-2.312,.011,3.942},{.119,.01,.119},steel);
 for(int k=-3;k<=3;k++)box({-2.312+k*.013,.017,3.942},{.005,.002,.094},charcoal);
 auto f=pose({-2.828,0,2.134},PI/2,0);
 for(int i=-20;i<7;i++)for(int j=0;j<17;j++)box({.102*i,.085+.17*j,.008},{.099,.167,.015},M(0x65978e,TILE).scale(R(.78,1.13)));
 box({0,.482,.268},{1.134,.531,.484},ashWood);
 for(int k=0;k<2;k++){
  box({0,.36+.253*k,.517},{1.127,.244,.02},kOak);
  handle({0,.412+.253*k,.529},.148);
 }
 box({0,.766,.285},{1.19,.043,.551},kStone);
 auto b=place({-.026,.789,.315});
 home::lathe({{0,0},{.119,0},{.148,.017},{.197,.082},{.201,.131},{.192,.131},{.177,.073},{.123,.027},{.039,.019},{0,.017}},porcelain,110);
 cylinder(Y*.016,.028,.004,steel);F=b;
 cylinder({-.024,.788,.081},.021,.27,brass);
 pipe({-.024,1.056,.081},{-.024,1.056,.24},.012,brass,24);
 cylinder({-.024,1.033,.24},.013,.027,brass);
 detergent({.323,.788,.225},.184,blue,true);
 sprig({-.431,.788,.203},.384,6,porcelain);
 pipe({0,1.611,.026},{0,1.611,.061},.485,M(0xbacace,MIRROR),120);
 ring({0,1.611,.064},X,Y,.491,.013,gilt,124);
 for(int j:{1,-1})pipe({j*.574,1.422,.078},{j*.574,1.8,.078},.032,M(V(2.0,1.509,.896),LIGHT),28);
 // Mixer, downpipe and shower rose.
 cylinder({-1.534,1.112,.097},.013,1.184,steel);
 pipe({-1.534,2.286,.097},{-1.534,2.286,.489},.014,steel,24);
 cylinder({-1.534,2.241,.478},.143,.048,steel);
 for(float h:{1.126f,2.116f})pipe({-1.534,h,.02},{-1.534,h,.101},.025,steel);
 F=f;
 panel({-1.792,1.075,3.652},Z*1.23,Y*2.146,M(0x84b4c7,GLASS));
 for(int j:{-1,1})box({-1.792,1.075,3.652+j*.612},{.024,2.149,.026},charcoal);
 box({-1.792,2.133,3.652},{.024,.023,1.233},charcoal);
 auto c=place({-1.038,.008,3.822});
 cylinder({0,0,.084},.171,.366,porcelain,.187);
 oval({0,.329,0},{.21,.099,.322},porcelain,60);
 cushion({0,.436,0},{.212,.025,.317},porcelain);
 cushion({0,.53,.329},{.217,.268,.099},porcelain);
 cylinder({0,.797,.342},.023,.006,steel);
 F=c;
}

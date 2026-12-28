namespace street {
void clockAt(V p){
 pipe(p,p+Z*.047,.19,ink,56);pipe(p+Z*.047,p+Z*.051,.175,paper,56);
 for(int i=0;i<12;i++){
  V a(cos(i*PI/6),sin(i*PI/6),0);pipe(p+a*.13+Z*.053,p+a*.162+Z*.053,.004,ink);
 }
 float minutes=beat==3?527.f:beat==1?633.f:631.f;
 auto hand=[&](float period,float z,float r,float w,M m){
   float a=minutes*TAU/period;
   V o=p+Z*z;pipe(o,o+V(sin(a),cos(a),0)*r,w,m,10);
 };
 hand(720,.056,.104,.007,ink);
 hand(60,.064,.153,.004,red);
}
void shadeTree(V p,float h){
 Frame f=place(p);
 pipe({},Y*h*.8,.174,M(0x563b2b,BARK),12,.071);
 for(int j=0;j<14;j++){
  V a=Y*(h*R(.39,.76)),b=Y*(h*R(.74,1.19))+disk(j*2.4)*R(.21,2.18);
  pipe(a,b,.057,walnut,8,.014);
  for(int k=0;k<27;k++){
   V q=b+ball()*.51;pipe(b,q,.017,walnut,5,.003);
   for(int m=0;m<39;m++){
    V r=q+ball()*R(.05,.5),u=disk(R(0,TAU))*.122,v=Y.cross(u)*.41+Y*R(-.08,.08);
    quad(r-u,r+v,r+u,r-v,M(0x8bac31,LEAF).scale(R(.26,1.15)));
   }
  }
 }
 F=f;
}
void planter(V p,float s=1){
 Frame f=place(p,X*s,Y*s,Z*s);
 pipe({},Y*.414,.151,M(0xb45734,19),30,.214);
 pipe(Y*.348,Y*.42,.227,M(0xc96941,19),32);
 pipe(Y*.421,Y*.422,.202,ebony,32);
 for(int j=0;j<10;j++)leafBranch(Y*.4,j*2.4,R(.19,.56),R(.38,.86));
 F=f;
}
void block(V p,int wall){
 Frame f=place(p);
 box({0,2.4,-.25},{4.8,6,.4},M(wall,PLASTER));
 for(int j:{0,1}){
  float y=1.25+2.73*j;
  for(int i:{-1,1}){
   V c={i*1.06,y,0};
   panel(c,X*1.4,Y*1.91,M(0x435e66,FARGLASS));
   trim(c,1.4,1.91,.104,ivory);
   box(c+Z*.04,{.07,1.91,.066},ebony);
   box(c+Y*.381,{1.4,.06,.05},ebony);
   if(j){
    box(c+V(0,-.98,.264),{1.86,.14,.81},stone);
    for(int k=-8;k<=8;k++)pipe(c+V(k*.105,-.94,.591),c+V(k*.105,-.159,.591),.013,iron);
    pipe(c+V(-.86,-.159,.591),c+V(.86,-.159,.591),.024,iron);
   }
  }
 }
 F=f;
}
void pane(V p,float width,float height){
 trim(p,width,height,.082,mint);
 panel(p,X*width,Y*height,glass);
 box(p+Y*.491,{width,.039,.073},ink);
 for(int i:{-1,1})box(p+X*(i*width*.188),{.032,height,.05},ink);
}
void route(){
 box({0,-.17,-3},{31,.2,28},stone);
 for(int j=-7;j<10;j++)for(int i=-10;i<11;i++){
  M m=loc?M(0xb7a28c,CONCRETE):M(0xcac1b1,PLASTER);
  box({(i+.5*(j%2))*.649,-.036,j*.488},{.646,.072,.484},m.scale(R(.88,1.04)));
 }
 for(int i=-3;i<=3;i++)block({i*4.8,-.055,-7.1},i%2?0xffe3b5:0xdb8b67);
 shadeTree({2.03,0,-5.32},3.13);shadeTree({-3.72,0,-5.51},3.87);
}
void placard(V p,int t){
 soft(p,{1.792,.434,.089},.033,t?mint:ink);
 word(t,p+V(.152,0,.046),1.17,.314);
 V q=p+V(-.586,0,.048);
 if(t){
  pipe(q,q+Z*.008,.124,gold,52);
  oval(q+V(.07,.12,.014),{.063,.028,.009},0x94c748,22);
  stroke3(q+V(-.044,.039,.011),q+V(-.023,.065,.011),q+V(.008,.066,.011),.01,paper,.005);
 }else{
  soft(q+Z*.005,{.225,.188,.013},.006,gold);
  panel(q+V(0,.046,.013),X*.039,Y*.092,cream);
  for(int i=1;i<3;i++)panel(q+V(-.051,-.023*i,.013),X*.064,Y*.011,ink);
 }
}
void stand(float x,int id){
 Frame back=place({x,0,-1.507});
 for(int s:{1,-1})for(int t:{1,-1}){
  box({s*.521,1.045,t*.261},{.039,2.09,.044},ink);
  for(int i=0;i<20;i++)panel({s*.521,.08+.101*i,t*.261+.0227},X*.013,Y*.024,chrome);
 }
 for(int j=0;j<6;j++){
  float y=.112+j*.381;
  box({0,y-.019,0},{1.076,.038,.561},navy);
  for(int s:{-1,1})pipe({s*.514,y-.019,.281},{s*.514,y-.019,.288},.005,chrome,10);
  if(j>=5)continue;
  int n=j%3==0?4:j%2==0?2:3;
  for(int i=0;i<n;i++){
   if(R()<.125)continue;
   V size(.94/n*R(.8,1),R(.105,.324),R(.187,.41));
   M card=M(R()<.18?0xf4e6cf:R()<.21?0x949f9b:0xd99d62,19).scale(R(.72,1.19));
   parcel({(.97/n)*(i-(n-1)*.5),y+size.y*.5,R(.142,.237)-size.z*.5},size,card,j+i+id);
   if(size.y<.18)parcel({(.97/n)*(i-(n-1)*.5),y+size.y+.041,-.015},{size.x*.91,.082,.197},ivory,id+i);
  }
 }
 soft({0,2.081,.262},{.432,.158,.04},.014,gold);
 word(id+10,{0,2.081,.287},.398,.152,ink);
 F=back;
}
void shade(V top,float len,M finish){
 V p=top-Y*len;pipe(top,p,.009,ink,16);pipe(p,p-Y*.093,.031,brass,16);
 pipe(p-Y*.081,p-Y*.182,.062,finish,42,.176);
 ring(p-Y*.184,X,Z,.176,.004,brass,44);
 oval(p-Y*.17,{.078,.046,.078},M(0xffedba,LIGHT).scale(2.2),26);
}
void post(){
 shade({-1.872,3.111,.244},.713,ink);
 box({0,1.59,-1.966},{6.45,3.18,.156},creamWall);
 box({0,.494,-1.86},{6.45,1,.095},jade);
 for(int i:{0,1,2,3})stand((i-1.5)*1.128,i);
 placard({0,2.553,-1.723},0);
 clockAt({-1.876,2.514,-1.846});
 for(int s:{-1,1}){
  Frame f=pose({3.15*s,0,.072},-s*PI/2,0);
  box({0,.321,0},{4.2,.642,.17},jade);
  pane({0,1.693,0},4.2,2.111);
  box({0,2.956,0},{4.2,.58,.2},creamWall);
  F=f;
 }
 box({0,3.209,.036},{6.4,.183,4.18},creamWall);
 for(int i:{-1,1}){
  box({1.661*i,3.086,0},{.128,.084,2.482},iron);
  box({1.661*i,3.04,0},{.106,.011,2.373},M(0xfff4d5,LIGHT).scale(4));
 }
 Frame c=pose({-1.87,0,-.017},.214,0);
 soft({0,.468,0},{2.012,.936,.776},.024,ink);
 for(int i=-23;i<=23;i++)
  box({i*.042,.476,.388},{.032,.836,.022},M(0x265675,WOOD).scale(R(.84,1.14)));
 soft({0,.957,0},{2.069,.058,.843},.017,birch);
 soft({0,.554,.409},{.862,.291,.026},.012,gold);
 word(7,{0,.554,.433},.7,.22,ink);
 parcel({-.494,1.136,.041},{.416,.30,.345},wheat,1);
 parcel({-.494,1.379,.041},{.382,.186,.311},wheat,2);
 for(int j=0;j<4;j++)box({-.044, .989+j*.006,.093+j*.003},{.227,.006,.15},j%2?wheat:paper);
 pipe({-.128,1.016,.066},{.038,1.016,.123},.0054,navy,12);
 pipe({.038,1.016,.123},{.048,1.016,.127},.005,chrome,12,.001);
 soft({.382,1.01,.031},{.428,.048,.26},.021,ink);
 soft({.382,1.038,.031},{.406,.01,.242},.005,chrome);
 pipe({.382,1.019,-.132},{.382,1.237,-.132},.016,chrome,24);
 soft({.382,1.253,-.132},{.246,.111,.062},.017,ink);
 soft({.382,1.253,-.099},{.163,.063,.012},.006,M(0x78bec0,METAL));
 word(29,{.354,1.253,-.092},.113,.044,ink);
 word(30,{.436,1.253,-.092},.059,.033,ink);
 // Hand scanner resting in a cradle, with a scan window and trigger.
 soft({-.776,1.002,.232},{.16,.032,.13},.014,ink);
 beam({-.786,1.017,.223},{-.79,1.156,.19},.04,.034,navy);
 soft({-.792,1.169,.172},{.113,.064,.108},.017,ink);
 soft({-.792,1.173,.226},{.084,.034,.006},.003,red);
 panel({-.79,1.175,.23},X*.065,Y*.009,walnut);
 F=c;
 // Pickup lockers, inset pulls and divider rails.
 Frame locker=pose({2.16,0,-.488},-.344,0);
 soft({0,1.09,0},{1.28,2.18,.446},.032,ink);
 for(int i=-1;i<=1;i++)for(int j=0;j<5;j++){
  V p(i*.413,.24+j*.39,.225);
  soft(p,{.395,.38,.027},.011,(j+i)%4?M(0x5f959d,PLASTER):gold,2);
  soft(p+V(.143,.102,.019),{.041,.094,.013},.005,ink,2);
  box(p+V(.143,.102,.029),{.011,.055,.008},chrome);
  panel(p+V(-.122,.112,.016),X*.08,Y*.035,paper);
  word(14+(4-j)*3+i+1,p+V(-.122,.112,.017),.079,.039,ink);
 }
 word(2,{0,2.081,.232},.588,.137);
 F=locker;
 planter({2.641,0,.512},.96);
}
void kiosk(){
 for(int i:{1,-1}){
  box({i*2.03,.47,-1.551},{2.523,.94,.189},jade);
  pane({i*2.03,1.707,-1.551},2.522,1.525);
  for(int j=0;j<13;j++)box({i*(.866+j*.19),.472,-1.45},{.172,.923,.035},M(0x146056,WOOD));
  box({i*2.03,.94,-1.423},{2.622,.066,.187},birch);
  for(int k:{-1,1}){
   pipe({i*.76,2.081,-1.19},{i*.76,2.592,.352},.022,iron);
   pipe({i*(k<0?.76:3.15),0,-1.208},{i*(k<0?.76:3.15),2.903,-1.208},.06,walnut);
  }
 }
 box({0,3.68,-1.57},{6.6,2.5,.21},M(0xf7b67f,PLASTER));
 for(int i=-9;i<=9;i++){
  float x=i*.356;
  M stripe=i%2?M(0xf7dfb6,LINEN):M(0x1c7260,LINEN);
  grid([&](float u,float v){return V(x+(u-.5)*.356,3.114-.457*v-.07*sin(PI*v)-.009*sin(u*PI),-1.43+v*2.154);},stripe,8,12);
  grid([&](float u,float v){return V(x+(u-.5)*.356,2.658-v*(.112+.095*sqrtf(sat(1-(2*u-1)*(2*u-1)))),.724+.015*sin(PI*u));},stripe,16,3);
 }
 pipe({-3.33,2.62,.68},{3.33,2.62,.68},.025,chrome,32);
 for(int s:{-1,1})pipe({.68*s,2.485,.703},{.68*s,2.65,.684},.013,iron);
 placard({0,2.287,.736},1);
 for(int i:{1,-1}){
  shade({i*1.762,2.738,-.11},.524,mint);
  Frame stall=pose({i*1.705,0,.212},-i*.243,0);
  for(int k=0;k<3;k++){
   float z=.398-k*.434,y=.548+.191*k;
   box({0,y*.5,z},{1.55,y,.451},M(0x895239,WOOD));
   for(int r=0;r<3;r++)box({0,y*.5+r*.104,z+.23},{1.57,.097,.012},oak);
   for(int j=-1;j<=1;j++)tray({j*.507,y,z},.496,.408,.117,(j+k+(i==1?1:2))%3,false,(i==1?9:0)+3*k+1+j);
  }
  for(int j=-1;j<=1;j++){
   V p(j*.507,.592,.624);
   soft(p,{.289,.118,.021},.01,birch);
   panel(p+Z*.012,X*.268,Y*.099,ink);
   word(4+(j+(i==1?1:2))%3,p+Z*.016,.262,.092);
  }
  F=stall;
 }
 planter({-2.93,0,-.01},1.09);
 planter({2.899,0,.06},.88);
 shadeTree({-4.85,0,1.1},3.42);
}
void shop(){
 route();
 if(loc)kiosk();else post();
}
}

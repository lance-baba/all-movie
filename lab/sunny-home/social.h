// Freestanding pieces. Each routine restores the local transform.
void galley(){
 auto f=place({-2.96,0,-4.0});
 auto back=place({0,0,-1.691});runK(4.046,7,false);F=back;
 backsplash();hob();
 for(int i:{-1,1}){
  float x=i*1.135;
  box({x,1.599,-1.812},{1.102,.047,.311},kOak);
  box({x,1.57,-1.724},{1,.012,.021},M(V(3.1,2.1,.99),LIGHT));
  box({x,2.317,-1.802},{1.11,.792,.356},kOak);
  for(int j=-1;j<=1;j++)door({x+j*.37f,2.316,-1.61},.37,.795,kOak);
  for(int j:{-1,1})box({x+.468*j,1.764,-1.806},{.026,.315,.307},kOak);
 }
 jars({-.975,1.622,-1.776},3);jars({.75,1.622,-1.78},2);board(0);board(1);
 utensils({1.247,.908,-1.757});towel();rail();sprig({1.555,.908,-1.707},.467,8,porcelain);
 auto w=place({-2.64,0,.158},-Z,Y,X);
 auto s=place({0,0,.483});runK(2.98,6,true);sinkLife();F=s;
 sprig({-1.19,.91,.39},.48,10,porcelain);jars({1.04,.909,.379},2);F=w;
 box({1.821,2.186,-1.816},{.261,1.019,.345},kOak);
 for(int j=0;j<3;j++){
  box({1.821,1.847+j*.337,-1.636},{.226,.301,.043},ebony);
  cylinder({1.821,1.696+j*.337,-1.60},.071,.228,porcelain);
  cylinder({1.821,1.924+j*.337,-1.60},.072,.019,kOak);
 }
 box({2.32,2.465,-1.667},{.669,.447,.651},kOak);door({2.316,2.465,-1.347},.64,.44,kOak);
 box({2.316,1.12,-1.64},{.655,2.24,.68},ironK);
 for(int i=0;i<2;i++){
  float h=i?1.398:.792;
  box({2.316,(i?.82:.02)+h*.5,-1.255},{.648,h,.092},M(0xc4d2ca,METAL));
  pipe({2.072,i?.94:.31,-1.17},{2.072,i?1.64:.73,-1.17},.015,steel);
  for(int j:{0,1})pipe({2.072,(i?.94:.31)+j*(i?.7:.42),-1.17},{2.072,(i?.94:.31)+j*(i?.7:.42),-1.221},.013,steel);
  auto n=pose({2.29+.16*i,1.58-.22*i,-1.204},0,0,.16-.37*i);
  box({},{.147,.17,.003},i?sunflower:porcelain);
  for(int j=0;j<5;j++)box({0,.031-.02*j,.003},{.093-.01*(j%3),.003,.001},walnut);
  oval({0,.071,.008},{.02,.02,.009},i?jade:redK);F=n;
 }
 F=f;
}
void benchChair(V p,float yaw,M m){
 auto f=pose(p,yaw,0);
 for(int i:{-1,1})for(int j:{-1,1}){
  V a(.194*i,0,.195*j),b(.173*i,.422,.163*j);
  pipe(a,b,.016,walnut,18,.025);
  if(j<0)pipe(b,b+V(.015*i,.373,-.065),.019,kOak,18);
 }
 cushion({0,.416,0},{.224,.037,.216},m);
 for(int j=0;j<2;j++)grid([&](float u,float v){float x=u*2-1;return V(x*.245,.716+.115*v-.025*x*x,-.24+.061*x*x-.03*v+.024*j);},kOak,48,6);
 for(int i:{-1,1})grid([&](float u,float v){float x=u*2-1,h=i>0?1:0;return V(x*.245,.716+.115*h-.025*x*x,-.24+.061*x*x-.03*h+.024*v);},kOak,48,3);
 for(int i=0;i<5;i++){
  float x=(i-2)*.062;
  pipe({x,.428,-.158},{x,.732,-.232+x*x},.008,walnut,12);
 }
 F=f;
}
void bowl(V p,int count){
 for(int j=0;j<count;j++){
  auto f=place(p+Y*(j*.022));
  home::lathe({{0,0},{.042,0},{.043,.008},{.053,.011},{.074,.043},{.082,.073},{.079,.074},{.063,.041},{.042,.015},{0,.014}},porcelain,64);
  for(float y:{.059f,.064f})ring(Y*y,X,Z,.0786+(y-.059)*.27,.0013,blue,72);
  F=f;
 }
}
void dishes(V p,float yaw,int n){
 auto f=pose(p,yaw,0);
 for(int i=0;i<n;i++){
  auto prev=place(Y*(i*.012));
  home::lathe({{0,0},{.071,0},{.073,.004},{.106,.009},{.126,.021},{.126,.025},{.103,.015},{.07,.009},{0,.009}},porcelain,84);
  ring(Y*.023,X,Z,.126,.0016,blue,80);F=prev;
 }
 F=f;
}
void tableSetting(bool extra){
 // The two place settings can be struck or enlarged without moving the table.
 auto f=place({-3.03,.75,-.476});
 for(int i:{-1,1}){
  auto w=pose({i*.335,0,i*.193},i>0?-.06:.11,0);
  cylinder({},.177,.004,M(0xccae76,LINEN));
  for(int j=0;j<22;j++)ring(Y*.004,X,Z,.174-j*.003,.0012,j%5?0xb28658:0xefcea1,66);
  dishes(Y*.005,0,i>0&&extra?5:1);
  if(i<0)bowl(Y*.014,1);
  if(extra&&i>0)bowl(Y*.062,4);
  for(int j:{-1,1})pipe({-.144+j*.009,.007,-.085},{-.144+j*.009,.008,.095},.0029,walnut,12,.004);
  F=w;
 }
 home::mug({-.585,0,.032},-.71,.038,0x32756b);home::mug({.575,0,-.059},2.7,.015,0xae4829);
 sprig({-.62,0,.273},.365,7,blue);
 home::fruitBowl({.052,0,-.20});
 F=f;
}
void dining(bool extra){
 V p(-3.03,0,-.476);
 auto f=place(p);
 for(int i:{-1,1}){
  for(int j:{-1,1}){
   pipe({i*.687,0,j*.307},{i*.592,.717,j*.28},.029,walnut,28,.042);
  }
  box({0,.657,i*.292},{1.23,.106,.034},ashWood);
  box({i*.61,.657,0},{.034,.106,.58},ashWood);
  benchChair({i*.352,0,-.615},.027*i,seafoam);
  benchChair({i*.382,0,i==1?.593:.59},PI-(i==1?.24:.03),i==1?clay:seafoam);
 }
 auto rot=pose({0,.725,0},0,PI/2);
 slab({},1.57,.854,.05,.086,M(0xc89059,home::bind(home::Board)));F=rot;
 if(!atlas){
  V a(0,2.019,0);
  pipe(a,a+Y*.88,.006,ebony);cylinder(a+Y*.863,.084,.018,charcoal);
  auto g=place(a);
  home::lathe({{.329,0},{.33,.014},{.316,.019},{.298,.049},{.25,.095},{.099,.144},{.046,.166},{.036,.211},{0,.211}},blue);
  cylinder(Y*.207,.033,.047,brass);ring(Y*.008,X,Z,.329,.004,gilt,96);oval(Y*.014,{.17,.05,.17},M(V(1.8,1.29,.72),LIGHT),40);
  F=g;
 }
 F=f;
 tableSetting(extra);
 f=place({-1.568,0,1.34},-X,Y,-Z*.61);
 credenza(1.087);landscape({.337,1.57,.025},1.27,1);sprig({-.656,.57,.27},.849,15,jade);
 books({.267,.572,.275},6,2);
 F=f;
}
void lounge(){
 auto f=place({2.854,0,-4});
 characterWall();personal(false);comforts();pet({2.131,0,1.733});
 auto r=pose({1.897,0,.014},-1.12,0);
 seat({},.447,melon,true);F=r;
 V c(-.161,0,.214);
 cylinder(c,1.306,.017,biscuit);
 for(int j=0;j<8;j++)ring(c+Y*.017,X,Z,1.129+j*.021,.006,j%3==0?0x9b6046:0xc89e70,136);
 auto t=pose({-.161,.017,.214},.19,0);
 for(int s:{-1,1}){
  cylinder({s*.34,0,0},.159,.358,ashWood);
  for(int i=0;i<38;i++)cylinder(turn(i*TAU/38)*.159+X*(s*.34),.009,.358,ashWood.scale(.92));
 }
 home::top(Y*.358);home::mug({-.27,.407,.087},-.75);home::book({.201,.407,-.032},-.16);home::remote({.314,.407,.144},.36);
 F=t;
 if(!atlas)lantern({-.16,2.277,.08},.375,.623);
 F=f;
 auto g=pose({3.404,0,-.56},PI,0);
 for(int i=-24;i<=24;i++)box({.065*i,1.45,.033},{.041,2.9,.063},ashWood);
 box({0,1.54,.058},{2.56,1.783,.07},blue);
 box({0,1.53,.122},{2.08,1.193,.087},charcoal);
 panel({0,1.53,.167},X*2.026,Y*1.136,M(0x25343f,MIRROR));
 credenza(1.41);sprig({.94,.57,.31},.46,10,porcelain);books({-.83,.57,.28},6,2);
 F=g;
}

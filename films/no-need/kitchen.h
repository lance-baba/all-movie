const M sage(0x638778,KPAINT),kOak(0xb27545,OAK),kStone(0xf3ebd9,STONE),milk(0xfff6dd,PLASTER),ironK(0x2b3032),steel(0xb9c6c5,METAL),redK(0x982711,ENAMEL);
void handle(V p,float r=.073){
 for(int s:{-1,1})pipe(p+X*(s*r),p+X*(s*r)+Z*.033,.007,gilt);
 pipe(p-X*(r+.014)+Z*.033,p+X*(r+.014)+Z*.033,.008,gilt);
}
void door(V p,float w,float h,M m){
 box(p,{w-.005,h-.005,.025},m);
 trim(p+Z*.017,w-.059,h-.059,.054,m);
 trim(p+Z*.017,w-.118,h-.118,.009,m.scale(.84));
 handle(p+V(0,h*.5-.078,.045));
}
void runK(float width,int units,bool sink){
 float w=width/units;
 box({0,sink?.344:.466,0},{width,sink?.553:.797,.55},ironK);
 box({0,.05,-.045},{width,.1,.56},sage.scale(.51));
 for(int i=0;i<units;i++){
  float x=-width*.5+(i+.5)*w;
  if(!sink&&i==3){
   box({x,.485,.312},{w-.005,.765,.07},ironK);
   box({x,.726,.351},{w-.014,.124,.014},steel);
   for(int j:{1,-1})pipe({x+.19*j,.72,.354},{x+.19*j,.72,.38},.031,steel);
   box({x,.435,.348},{w-.116,.328,.012},M(0x353835,METAL));
   handle({x,.63,.36},.217);
   for(int k=0;k<4;k++)box({x,.203+.011*k,.35},{w-.11,.004,.01},charcoal);
  }else if(i%3==1){
   for(int j=0;j<3;j++)door({x,.226+j*.254,.304},w,.254,sage);
  }else door({x,.48,.304},w,.762,sage);
 }
 if(!sink)box({0,.884,.031},{width,.048,.694},kStone);
 else{
  for(int j:{-1,1}){
   box({j*(width+.66)*.25,.884,-.042},{(width-.66)*.5,.048,.84},kStone);
   box({0,.884,j>0?.312:-.323},{.66,.048,j>0?.13:.272},kStone);
  }
  for(int j:{-1,1}){
   box({.331*j,.91,.03},{.019,.006,.451},steel);
   box({0,.91,.03+j*.218},{.65,.006,.018},steel);
  }
  box({0,.701,.03},{.67,.021,.45},steel);
  for(int j:{-1,1}){
   box({j*.33,.8,.03},{.012,.2,.446},steel);
   box({0,.8,.03+j*.217},{.66,.2,.012},steel);
  }
  cylinder({0,.711,.04},.053,.005,ironK);ring({0,.716,.04},X,Z,.05,.004,steel);
  V q={0,.908,-.239};cylinder(q,.035,.026,ironK);cylinder(q,.017,.256,ironK);
  for(int i=0;i<48;i++){
   auto arc=[&](int k){return q+Y*(.25+.118*sin(k*PI/48))+Z*(.118-.118*cos(k*PI/48));};
   pipe(arc(i),arc(i+1),.016,ironK);
  }
  cylinder(q+Z*.236+Y*.181,.022,.077,ironK);
  cylinder(q+X*.052,.012,.112,ironK);
  cylinder(q+Y*.027,.018,.007,gilt);
  cylinder(q+Z*.236+Y*.194,.023,.006,gilt);
  pipe(q+X*.052+Y*.1,q+X*.052+Y*.1+Z*.055,.007,ironK);
 }
}
void backsplash(){
 box({0,1.53,-1.996},{5.46,1.27,.03},0x9a8b75);
 for(int j=0;j<9;j++)for(int i=-9;i<9;i++){
  V p((i+.5)*.30,.986+j*.15,-1.975);
  M m=M(0xfffbee,TILE).scale(R(.931,1.01));
  box(p,{.297,.147,.017},m);
  for(int s:{-1,1}){
   pipe(p+V(-.145,s*.071,.008),p+V(.145,s*.071,.008),.0025,m,10);
   pipe(p+V(s*.146,-.071,.008),p+V(s*.146,.071,.008),.0024,m,10);
  }
 }
 box({0,.928,-1.95},{5.4,.041,.035},kStone);
}
void hob(){
 box({0,.915,-1.626},{.794,.014,.498},M(0x262825,METAL));
 for(int s:{-1,1})for(int j:{-1,1}){
  V p(s*.193,.922,-1.636+j*.111);
  for(float r:{.064,.092,.096})ring(p,X,Z,r,.001,0x888982,80);
 }
 for(int i=-4;i<=4;i++)cylinder({i*.019,.922,-1.414},.002,.001,porcelain);
 auto f=place({-.175,.922,-1.54});
 home::lathe({{0,0},{.094,0},{.11,.008},{.122,.036},{.126,.115},{.131,.12},{.13,.126},{0,.126}},redK);
 for(int s:{-1,1}){
  for(int j:{-1,1})pipe({s*.119,.09,j*.038},{s*.167,.106,j*.038},.008,redK);
  pipe({s*.167,.106,-.04},{s*.167,.106,.04},.009,redK);
 }
 ring(Y*.117,X,Z,.129,.002,redK,100);ring(Y*.126,X,Z,.13,.003,ironK,96);
 home::lathe({{.132,.129},{.128,.136},{.108,.14},{.08,.149},{.03,.155},{0,.155}},redK);
 for(float r:{.067,.086,.1})ring(Y*(.166-r*.215),X,Z,r,.002,redK,80);
 cylinder(Y*.155,.015,.014,steel,.026);cylinder(Y*.169,.027,.009,gilt);F=f;
 box({0,2.244,-1.8},{.478,1.3,.344},milk);
 for(int i=0;i<30;i++)box({0,1.744+i*.011,-1.757-i*.002},{1.04-.019*i,.012,.49-.004*i},milk);
 box({0,1.717,-1.74},{1.08,.067,.528},kOak);
 box({0,1.68,-1.748},{1.007,.015,.46},steel);
 for(int j=-2;j<=2;j++)pipe({j*.04,1.719,-1.476},{j*.04,1.719,-1.47},.006,ironK);
}
void jars(V p,int n){
 for(int i=0;i<n;i++){
  auto f=place(p+X*(.141*i));float r=.057,h=.13+.037*(i%3);
  M m(i%3==0?0x365e54:i%3==1?0xeec686:0xfff4d9);
  cylinder({},r,h,m);ring(Y*h,X,Z,r,.003,gilt);
  cylinder(Y*h,r+.002,.017,kOak);cylinder(Y*(h+.017),.013,.012,gilt);
  for(int j=0;j<4;j++)ring(Y*(.02+j*.004),X,Z,r,.001,m.scale(.73),56);
  box({0,h*.55,r},{.056,.035,.002},milk);
  for(int j=0;j<3;j++)box({0,h*.55-.006+j*.006,r+.0014},{j==1?.039:.021,.002,.001},ebony);
  F=f;
 }
}
#include "lived.h"
#include "joinery.h"
void dress(){
 for(int s:{-1,1}){
  float x=s*1.135;
  box({x,1.599,-1.812},{1.102,.047,.311},kOak);
  box({x,1.57,-1.724},{1,.012,.021},M(V(3.1,2.1,.99),LIGHT));
  box({x,2.317,-1.802},{1.11,.792,.356},kOak);
  for(int i=-1;i<=1;i++)door({x+i*.37f,2.316,-1.61},.37,.795,kOak);
  for(int j:{-1,1})box({x+.468*j,1.764,-1.806},{.026,.315,.307},kOak);
 }
 jars({-.975,1.622,-1.776},3);jars({.75,1.622,-1.78},2);
 home::planter({1.35,1.622,-1.782});
 for(int i=0;i<6;i++)cylinder({-1.345,1.623+.014*i,-1.785},.091,.014,i==4?jade:porcelain,.107);
 board(0);board(1);
 for(int i=0;i<2;i++){
  V p(-.693-.105*i,.908,-1.818+.077*i);M m(i?0xae6824:0x495528,METAL);
  cylinder(p,.044,.178,m);cylinder(p+Y*.178,.044,.041,m,.017);cylinder(p+Y*.219,.017,.07,m);cylinder(p+Y*.284,.019,.039,gilt);
  cylinder(p+Y*.048,.045,.087,porcelain);
  for(float h:{.055f,.128f,.293f,.309f})ring(p+Y*h,X,Z,h>.2?.019:.045,.0012,gilt,64);
  V q=p+V(0,.099,.045);oval(q,{.015,.017,.001},i?redK:jade,24);
  for(int j=0;j<3;j++)box(q+V(0,-.026-j*.004,.001),{.032-.006*j,.0014,.001},ebony);
 }
 utensils({1.247,.908,-1.757});
 home::fruitBowl({1.588,.909,-1.584});
 home::mug({-1.204,.909,-1.465},-.45);
 home::planter({-1.57,.909,-1.72});
 towel();rail();
}
#include "breakfast.h"
void kitchen(){
 sun=V(-1,.49,.32).unit();
 box({0,2.96,.11},{5.6,.12,6.14},milk);
 box({0,1.45,-2.067},{5.6,2.9,.13},milk);
 box({2.768,1.45,.45},{.13,2.9,5.2},milk);
 box({0,1.45,3.19},{5.6,2.9,.14},milk);
 for(int i=0;i<29;i++)for(int j=-3;j<3;j++)box({1.42*j+i%3*.473,-.016,-1.92+i*.178},{1.418,.032,.177},M(0xd09b65,WOOD).scale(R(.78,1.08)));
 auto left=place({-2.7,0,0},-Z,Y,X);
 box({0,.527,0},{6.4,1.054,.12},milk);box({0,2.725,0},{6.4,.35,.12},milk);
 for(int i:{-1,1})box({.35+i*2.331,1.75,0},{2.21,1.6,.12},milk);
 trim({.35,1.748,.04},2.467,1.59,.087,kOak);
 for(int i:{-1,1})box({.35+i*.41,1.75,.024},{.04,1.56,.078},kOak);
 box({.35,2.16,.03},{2.47,.041,.078},kOak);
 box({.35,1.065,.091},{2.56,.06,.242},kOak);
 box({.35,1.75,-.01},{2.49,1.6,.008},M(0xd5efed,GLASS));
 for(int i=0;i<10;i++){auto blade=pose({.35,2.519-.034*i,.122},0,.34);box({},{2.437,.006,.069},ashWood);F=blade;}
 for(int s:{-1,1})pipe({.35+s*.954,2.17,.133},{.35+s*.954,2.55,.133},.003,ivory);
 home::planter({-.68,1.095,.14});home::planter({-.38,1.095,.139});
 auto s=place({-.348,0,.516});runK(3.32,6,true);sinkLife();F=s;
 jars({.884,.909,.405},2);home::mug({1.254,.909,.442},1.32);sprig({-1.021,.909,.433},.45,10,porcelain);
#include "garden.h"
 F=left;
 auto r=place({0,0,-1.691});runK(4.046,7,false);F=r;
 backsplash();hob();dress();breakfast();
 box({2.346,2.465,-1.667},{.703,.447,.651},kOak);door({2.334,2.465,-1.347},.675,.44,kOak);
 for(int s:{-1,1})box({2.334+.35*s,1.34,-1.66},{.024,2.68,.68},kOak);
 box({1.837,1.95,-1.816},{.273,1.55,.345},kOak);for(int j=0;j<4;j++){box({1.837,1.34+j*.349,-1.632},{.222,.295,.043},ebony);cylinder({1.837,1.196+j*.349,-1.60},.068,.226,porcelain);cylinder({1.837,1.422+j*.349,-1.60},.07,.02,gilt);}
 box({2.334,1.12,-1.64},{.67,2.24,.68},ironK);
 for(int i=0;i<2;i++){
  float h=i?1.398:.792;
  box({2.334,(i?.82:.02)+h*.5,-1.255},{.663,h,.092},M(0xc4d2ca,METAL));
  pipe({2.072,i?.94:.31,-1.17},{2.072,i?1.64:.73,-1.17},.015,steel);
  for(int j:{0,1})pipe({2.072,(i?.94:.31)+j*(i?.7:.42),-1.17},{2.072,(i?.94:.31)+j*(i?.7:.42),-1.221},.013,steel);
 }
 for(int i=0;i<2;i++){
  auto f=pose({2.29+.165*i,1.58-.22*i,-1.204},0,0,.16-.37*i);
  box({},{.147,.17,.003},i?sunflower:porcelain);
  for(int j=0;j<5;j++)box({0,.031-.02*j,.003},{.093-.01*(j%3),.003,.001},walnut);
  oval({0,.071,.008},{.02,.02,.009},i?jade:redK);F=f;
 }
}

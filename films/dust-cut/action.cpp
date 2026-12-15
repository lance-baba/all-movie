M teal(0x1b776e),tin(0xa8ccd0,METAL),charcoal(0x282c38),milk(0xfff5db),mustard(0xec9323);
const V base(0,0,1.95);
float rise(float a,float b,float c,float d){return span(a,b,c,d);}
void pan(float x,float lift){
 Frame save=place(V(x,lift*.195,0));
 // Dust tray. Black flexible front lip, shallow scooped sides.
 box({.109,.006,0},{.199,.009,.257},teal);
 box({.009,.003,0},{.021,.005,.25},charcoal);
 pipe({.204,.012,-.131},{.204,.012,.131},.009,teal,24);
 for(int s:{1,-1}){
  V a(.012,.008,.126*s),b(.212,.008,.126*s),c=b+Y*.064;
  tri(a,b,c,teal);pipe(a,c,.0043,teal,16);
 }
 box({.209,.04,0},{.006,.069,.26},teal);
 pipe({.21,.04,0},{.291,.10,0},.032,teal,22,.016);
 pipe({.291,.10,0},{.47,1.16,0},.013,tin,32);
 F=save;
}
void brush(float x,float y,int side,float scale){
 auto old=place({x,y,side==1?0:-.04f},X*(scale*side),Y*scale,Z*(scale*side));
 M body=side==1?mustard:M(0xce3d32);
 seed=285;
 box({0,.077,0},{.033,.029,.196},body);
 for(int s:{1,-1}){
  pipe({.017*s,.085,-.098},{.017*s,.085,.098},.005,body,16);
  oval({0,.076,.097*s},{.017,.014,.012},body,16);
 }
 box({0,.062,0},{.034,.006,.198},charcoal);
 pipe({0,.074,0},{-.019,.142,0},.022,body,28,.013);
 pipe({-.019,.142,0},{-.54,1.33,0},.012,oak,32);
 ring({-.018,.14,0},X,Z,.013,.002,brass);
 for(int j=-49;j<=49;j++)for(int i=-4;i<=4;i++){
   float z=j*.00194,dx=.003*i;
   pipe({dx,.061,z},{dx*1.46-.006+R(-.002,.002),.0006+R(0,.001),z*1.10+R(-.003,.003)},.00175,M(j%7==0?0x65362a:0xa26136).scale(R(.44,1.27)),5,.00136);
 }
 F=old;
}
void hoover(float x,float z,float up){
 auto old=place({x,.002+up,z});
 // white pivoting shoe, bronze roller and intake skirt
 box({0,.006,0},{.073,.012,.122},charcoal);
 box({0,.015,0},{.072,.014,.123},milk);
 for(float a:{-.032f,.031f})pipe({a,.015,-.061},{a,.015,.061},.008,milk,24);
 for(int i:{1,-1}){
  pipe({-.018,.015,.062*i},{-.018,.015,.064*i},.007,iron,20);
  pipe({-.018,.015,.064*i},{-.018,.015,.065*i},.004,gilt,16);
 }
 box({-.028,.023,0},{.004,.002,.113},M(0x5dfcee,LIGHT));
 pipe({.009,.021,-.024},{.009,.021,.024},.017,iron,28);
 auto h=pose({.01,.021,0},0,0,.976+.16*beat(9.27,.24)-.13*ramp(10.84,11.51));
 auto cyl=[](float a,float b,float r,M m,float r2=-1){pipe(X*a,X*b,r,m,36,r2);};
 cyl(.002,.069,.018,charcoal);cyl(.055,.061,.02,gilt);
 cyl(.064,.125,.023,milk,.039);cyl(.115,.192,.041,iron);
 for(int i=0;i<14;i++)cyl(.118+i*.005,.120+i*.005,.042,i%4==0?brass:tin);
 cyl(.185,.201,.044,gilt);cyl(.199,.284,.045,milk,.042);cyl(.282,.301,.041,iron,.031);
 for(int i=0;i<6;i++)cyl(.247+i*.004,.249+i*.004,.044,iron);
 pipe({.234,0,0},{.31,-.11,0},.017,iron,24);
 float leave=ramp(11.69,12.26);V p=V(.289,-.073,0)+V(.48,-.23,.03)*leave;
 oval(p,{.046,.038,.032},skin,24);
 for(int i=-2;i<=1;i++){
 V a=p+V(.008*i,-.015*i,.003);
 form({a+V(.02,.008,-.026),a+V(-.009,-.023,.018),a+V(-.033,-.012,.024),a+V(-.036,.005,.014)},{.012,.012,.01,.007},skin,X);
 }
 form({p+V(.008,.014,.004),p+V(.03,-.013,0),p+V(.28,-.139,0)},{.028,.034,.048},skin,Z);
 form({p+V(.09,-.045,0),p+V(.18,-.094,0),p+V(.41,-.21,0),p+V(.93,-.51,0)},{.046,.059,.077,.096},M(0x215257,WOOL),Z,1,36,48,.004);
 pipe(p+V(.082,-.041,0),p+V(.105,-.053,0),.048,ivory,36);
 // The second hand approaches from screen left, then supports the barrel.
 float a=ramp(10.58,11.59),curl=ramp(11.26,11.72);
 Frame save=place(V(.146,.002,0)+V(-.25,.6,.055)*(1-a));
 M hand(0xeeb08d,SKIN);
 V wrist(-.032,.106,.012);
 form({V(-.034,.18,.013),wrist,{0,.064,.015},{.007,.052,.009}},{.035,.029,.043,.039},hand,X,.6,24,20);
 form({wrist+Y*.028,V(-.056,.236,.026),V(-.145,.718,.103)},{.048,.061,.074},M(0x9c3127,WOOL),X,.93,32,36,.003);
 pipe(wrist+Y*.018,wrist+Y*.046,.045,ivory,24);
 for(int i=0;i<4;i++){
  float xx=(i-1.5)*.019;
  V u(xx,.054,.018),b(xx+.003,.032,.045),c(xx+.004,.002,.052),e(xx+.002,-.024,.045);
  form({u,b,c+Y*((1-curl)*.023),e+V(.002,.029,-.016)*(1-curl),e+V(0,-.006,-.003)+V(.002,.029,-.016)*(1-curl)},
     {.011,.010,.009,.008,.001},hand,X,.97,14,16);
 }
 form({{-.021,.067,.008},{-.04,.05,-.022},{-.038,.018,-.048},{-.03,.003,-.052}},{.018,.014,.011,.004},hand,X);
 F=save;F=old;
}
void action(){
 Frame old=place(base);
 float stop=ramp(7.52,8.37),back=ramp(9.15,9.71);
 brush(-.188+.077*ramp(7.7,8.22)-.31*ramp(10.02,10.67),.035*beat(8.01,.22),1,1);
 float x=-.010+.197*stop-.151*back-.305*ramp(12.08,13.18);
 hoover(x,.19-.19*stop,.038*stop+.036*beat(9.27,.21)+.08*ramp(10.66,11.53));
 F=old;
}

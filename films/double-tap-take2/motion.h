#include "../../lab/garnish-kit/meal.h"
using namespace garnish;
const M knit(0x264755,WOOL),band(0x162a38,WOOL), cinnamon(0xc05c3f,WOOL);
const V origin(0,.934,.12);
float S(float a,float b){return smooth(sat((frame-a)/(b-a)));}
float bump(float a,float w){return gauss((frame-a)/w);}
float touch(int a){return S(a-3,a)*(1-S(a,a+3));}
float hits(int a){return touch(a)+touch(a+6);}
void bowl(V p,bool orange,bool dirty=true){
 auto save=place(p);
 M bowl=orange?persimmon:teal;
 home::lathe({{.0,.002},{.038,.002},{.039,0},{.043,0},{.044,.005},{.051,.009},{.066,.021},{.077,.035},{.086,.052},{.091,.069},{.09,.071},{.088,.07},{.083,.055},{.07,.03},{.035,.009},{0,.008}},bowl,112);
 home::lathe({{.088,.070},{.082,.053},{.069,.028},{.03,.01},{0,.009}},rice,112);
 ring(Y*.0704,X,Z,.0897,.0016,rice,96);
 ring(Y*.064,X,Z,.0898,.00075,rice,96);
 ring(Y*.009,X,Z,.051,.0009,rice,96);
 if(dirty){
  for(int j=0;j<34;j++){
   float r=.026*sqrtf((j+.3)/34);
   V pt=disk(j*2.4+(orange?.4f:0.f))*r+Y*(.00912+.034*r);
   if(orange&&j%3==0)continue;
   oval(pt,{.001+.004*rng(17*j),.00042,.003},j%3?0xbb6121:0xe6a343,9);
   if(j%7==0)onion(pt+Y*.0009,j,1,1);
   if(j<16){
    float R=.034f+.002f*j;
    V crumb=disk(j*.145f+(orange?2.77f:4.56f))*R;
    crumb.y=.01f+.45f*(R-.03f);
    oval(crumb,{.0022,.0012,.0021},0xb47030,10);
    if(j%5==0)onion(crumb+Y*.0015,j,.26,1);
   }
  }
 }
 F=save;
}
// Pad of index touches the local origin. Other fingers stay curled above the work.
void point(V p,bool wife=true){
 auto save=place(p);
 M cuff=wife?cinnamon:knit;
 if(frame<178){
  form({{.443,.114,.034},{.246,.081,.029},{.191,.063,.025},{.158,.052,.025}}, {.053,.046,.04,.034},cuff,Z,.94,32,36,.0014);
 }
 form({{.18,.061,.025},{.142,.05,.025},{.109,.042,.026},{.084,.039,.026},{.075,.035,.023}},
 {.027,.027,.043,.039,.023},flesh,Z,.54,36,36);
 form({{.103,.043,.004},{.076,.034,0},{.05,.032,0},{.026,.022,0},{.009,.012,0},{.003,.008,0},{-.003,.007,0}},
 {.014,.010,.009,.0088,.008,.007,.002},flesh,Z,.96,24,44);
 auto nail=pose({.009,.0188,0},0,0,.54);
 oval({},{.007,.00175,.0052},0xf2b490,22);F=nail;
 for(int j=1;j<4;j++){
  float z=.0175*j,x=.005*j;
  form({{.099,.041,z},{.078+x,.037,z},{.053+x,.027,z},{.061+x,.014,z},{.076+x,.017,z}},
   {.013,.011,.0095,.008,.007},flesh,Z,.96,24,26);
 }
 form({{.135,.041,.051},{.106,.032,.062},{.084,.023,.063},{.068,.023,.051}},
  {.017,.014,.011,.008},flesh,Z,.94,22,26);
 F=save;
}
const V keyAt(.141,.004,.113),mobile(.168,.0055,-.053);
void keysAtRest(){
 // Original yellow locator, dark switch, metal ring and two keys from key-echo-720.
 auto h=place(keyAt,-Z,-X,Y);
 float press=hits(84);
 M yellow(0xffae06);
 ring(Y*.0213,X,Y,.0072,.0031,yellow,96);
 pipe(-Z*.0039,Z*.0034,.019,yellow,128);
 float top=.0052-.00138*press;
 pipe(Z*.0034,Z*top,.0146,0x152434,128);
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)
  oval({i*.0044,j*.0044,top},{.0011,.0011,.00027},0x77939a,10);
 bool lit=(frame>=84&&frame<=85)||(frame>=90&&frame<=94);
 oval({0,.0101,top},.0015,lit?M(V(.04,2.5,1.6),LIGHT):M(0x25afab));
 ring(Y*.034+Z*.0009,X,Y,.014,.0019,chrome,100);
 for(int i:{-1,1}){
  auto f=pose({.009*i,.044,-.001},0,0,PI+i*.51);
  M metal=i==1?brass:chrome;
  ring(-Y*.007,X,Y,.0077,.0028,metal,90);
  box(-Y*.03,{.009,.041,.003},metal);
  for(int k=0;k<4;k++)box({.005,-.028-k*.006,0},{.005+.002*(k%2),.003,.003},metal);
  F=f;
 }
 F=h;
 if(frame>=78&&frame<95){
  float away=1-S(78,82)+S(92,96);
  point(keyAt+V(.072*away,top-.0014+.035*(1-press)+.034*away,0));
 }
}
void phoneAtRest(){
 bool on=frame>=93&&frame<153;
 auto old=place(mobile+X*(on?.00065*sin(frame*2.8):0),X,-Z,Y);
 slab({},.076,.154,.011,.011,M(0xe2ad65,METAL));
 slab(Z*.006,.073,.151,.001,.01,0x060814);
 slab(Z*.0067,.069,.146,.0005,.008,on?M(V(.012,.055,.118),LIGHT):M(0x12192c));
 slab({0,.067,.007},.019,.004,.0005,.0019,0x040506);
 if(on){
  M glow(V(.03,1.5,1.3),LIGHT),gold(V(2,.82,.016),LIGHT);
  for(int j=0;j<3;j++)ring({0,.010,.0072},X,Y,.015+fmod((t-7.75)*.022+.006*j,.018),.00061,glow);
  ring({0,.023,.0075},X,Y,.0043,.0016,gold,72);
  pipe({0,.01,.0072},{0,.01,.00755},.0115,gold,80);
  pipe({0,.01,.0076},{0,.01,.0078},.0081,0x14212b,70);
  for(int i=-1;i<2;i++)for(int j=-1;j<2;j++)oval({i*.0026,.01+j*.0026,.0079},.00063,glow,8);
  slab({0,-.044,.0075},.049,.018,.0008,.009,M(V(2,.082,.035),LIGHT));
  box({0,-.044,.0085},{.008,.008,.0005},M(V(2),LIGHT));
 }
 F=old;
}
#include "napkin.h"
void tabletop(){
 for(int j:{-1,1})for(int k:{-1,1})box(origin+V(.57*j,-.46,.27*k),{.075,.92,.075},kOak);
 box(origin-Y*.071,{1.238,.094,.619},walnut);
 box(origin-Y*.034,{1.34,.068,.704},M(0xb48254,OAK));
 auto f=place(origin);
 bowl({-.348,0,.086},false);bowl({-.353,0,-.137},true);
 napkin();
 // Table-setting model: move the empty chopsticks into pairs beside the two bowls.
 for(int j=0;j<2;j++)for(int k:{-1,1}){
  V tip=V(-.454+.005*k,.0031,-.206+.243*j);
  pipe(tip,tip+V(.004,.0009,.184),.0029,walnut,16,.004);
 }
 home::coaster({-.096,0,.195});
 home::mug({-.096,.0065,.195},.61,.023,0x326870);
 keysAtRest();phoneAtRest();
 float move=S(98,109),x=.119-.246*move;
 float slope=atanf(.0127/(.2475-x))*(1-S(104,107));
 auto b=pose({x,.1175*sin(slope),-.053},0,0,slope);
 home::book({},0,0x923c2c);F=b;
 if(frame>=95&&frame<116){
  float away=1-S(95,98)+S(109,115);
  auto level=pose({x+.078-.079*away,.025+.1705*sin(slope)+.061*away,-.033},PI,0,-slope);
  point({});F=level;
 }
 if(frame>=31&&frame<50){
  float away=1-S(30,35)+S(43,48);
  point({-.356+.247*away,.077+.046*away,.094-.206*S(36,42)});
 }
 if(frame>=142&&frame<156){
  float away=1-S(144,150)+S(153,157);
  point(mobile+V(.214*away,.007+.053*away+.019*(1-touch(152)),.044));
 }
 F=f;
}
void washing(){
 auto root=place({-2.184,0,.348},-Z,Y,X);
 V p(.006,.716,.039);
 bowl(p,false,false);bowl({-.19,.712,.052},true);
 // Sleeve and fingers follow the sponge along the curved floor of the bowl.
 float phase=(frame-216)*.69;
 V spot=p+V(.019*sin(phase),.036+.004*sinf(phase)*sinf(phase),.011+.009*cos(phase));
 auto save=pose(spot,.27*sin(phase)-.48,-.06,.16*sin(phase));
 cushion({-.006,0,.001},{.046,.016,.029},sunflower);
 cushion({-.006,-.015,.001},{.044,.004,.028},jade);
 form({{.39,.33,.07},{.21,.221,.038},{.14,.142,.012},{.101,.088,.005}},
  {.063,.052,.044,.035},knit,Z,.93,30,34,.0013);
 form({{.12,.115,0},{.085,.072,0},{.049,.044,0},{.023,.039,0}},
   {.023,.024,.039,.032},flesh,Z,.59,28,25);
 for(int i=-1;i<=2;i++){
  float z=i*.016-.008;
  form({{.046,.043,z},{.021,.036,z},{-.007,.028,z},{-.026+.003*i,.023,z},{-.033+.003*i,.019,z}},
    {.012,.011,.009,.008,.005},flesh,Z,.96,18,22);
 }
 form({{.074,.062,.022},{.038,.043,.038},{.016,.018,.031},{-.009,.005,.025}},
   {.016,.014,.012,.009},flesh,Z,.87,22,29);
 F=save;
 // Faucet points straight down. The droplets start at the impact point.
 for(int j=0;j<10;j++){
  float a=j*2.4+sin(phase+j)*.14;
  V p0=V(0,1.09,-.003)+disk(a)*(.005*sqrtf(j*.1));
  pipe(p0,p0-Y*.358,.0014+.00043*sin(j+phase),j%3?M(0x90c6ce,GLASS):M(0xb6dbe2),9);
 }
 for(int i=0;i<100;i++){
  float f=fmodf(rng(i)+t*(2+rng(i+44)),1);
  V q=V(0,.738,-.003)+disk(2.4*i)*(.064*f)+Y*(f*(1-f)*(.04+.13*rng(44+i)));
  oval(q,.0005+.0016*rng(103+i),i%3?M(0xddf4f3):glass,8);
 }
 for(int i=0;i<120;i++){
  V q=disk(i*2.4+.055*sin(phase+i))*(.025+.038*rng(i));
  q.y=.021+.014*rng(299+i);
  oval(q+p,.002+.003*rng(i+71),i%4?M(0xf0f8fc):glass,9);
 }
 float w=S(214,238);
 target=F.pt(mix(V(-.015,.89,.034),V(-.027,.756,.037),w));
 eye=target+F.vec(mix(V(.189,.395,.471),V(-.04,.401,.175),w));
 exposure=1.19;fov=mix(.968f,.845f,w);
 F=root;
}

// Fixed furnishings. All lengths are metres.
const M ashWood(0xc18e62,WOOD), biscuit(0xdbcbb8,LINEN), seafoam(0x77a69e,LINEN);
const int partyTone[]={0xf56a46,0xfbb72c,0x38988a,0xf6a09b,0xffe6bc};
void cushion(V p,V d,M m){
 auto sp=[](float x){return copysignf(powf(abs(x),.31),x);};
 grid([&](float u,float v){
  float a=u*TAU,b=(v-.5)*PI,r=sp(cosf(b));
  return p+V(sp(sin(a))*d.x*r,sp(sin(b))*d.y,sp(cos(a))*d.z*r);
 },m,64,36);
}
void parcel(V p,float s,int k){
 auto back=pose(p,k*.32,0);
 M paper(partyTone[k%5]),bow(k%2?0xffeaba:0xff9973,SATIN);
 box(Y*(s*.46),V(1,.92,.92)*s,paper);
 box(Y*(s*.89),V(1.04,.12,.96)*s,paper.scale(1.16));
 for(int j=0;j<2;j++){
 box(Y*(s*.48),(j?V(1.05,.96,.1):V(.105,.96,.97))*s,bow);
 V p=Y*(s*.98);
 ring(p+X*((j?1:-1)*.11*s)+Y*(.057*s),X,Y,.096*s,.019*s,bow,30);
 }
 F=back;
}
const M charcoal(0x343c40),linen(0xf6eee0,LINEN),copper(0xb26e40,METAL),porcelain(0xeedcc3),sunflower(0xf6ae32,LINEN),melon(0xd46039,LINEN);
void cylinder(V p,float r,float h,M m,float end=-1){pipe(p,p+Y*h,r,m,48,end);}
void books(V p,int count,int seed0){
 for(int i=0;i<count;i++){
  float h=.185+.054*sin(i*7.2+seed0),w=.025+.008*cos(i*3);
  V q=p+X*(.5*w)+Y*(.5*h);
  box(q,{w,h,.154},i%4==0?charcoal:M(partyTone[(i+seed0)%5]));
  for(int j=0;j<3;j++)box(q+Z*.0775+Y*(.31*h-.009*j),{w*.67,.003,.001},ivory);
  box(q+Z*.0775-Y*.035,{w*.6,.008,.001},gilt);p=p+X*(w+.001);
 }
}
void sprig(V p,float h,int n,M pot){
 auto save=place(p,X*h,Y*h,Z*h);
 cylinder({},.121,.248,pot,.153);
 ring(Y*.249,X,Z,.151,.009,pot);
 cylinder(Y*.232,.144,.011,ebony);
 for(int i=0;i<n;i++){
  V u=turn(2.4*i),a=u*(.183+.092*cos(i*7))+Y*(.52+.22*sin(i*3.4));
  V r=Y*.23;
  pipe(r,r+a,.005,0x516436,7,.0017);
  for(int j=0;j<7;j++){
   V v=turn(i*2.4+j*2.7),w=Y.cross(v),o=r+a*(.27+.117*j);
   grid([&](float f,float g){return o+v*(.175*f)+Y*(.066*sin(f*PI)+f*(.09*sin(j*7.)))+w*((g-.5)*.124*sin(f*PI))+Y*(.02*abs(g-.5));},(i+j)%3?0x3e713d:0x799835,9,4);
  }
 }
 F=save;
}
void landscape(V p,float s,int variant){
 Frame save=place(p,X*s,Y*s,Z*s);
 box({},{.72,.93,.027},linen);trim(Z*.017,.725,.93,.023,ashWood);
 oval({variant?-.098:.091,.156,.018},{.107,.107,.003},variant?0xffde8a:0xff9e37,48);
 int tones[]={0xf0bf91,0xdd764b,0x396f69,0x1e4544};
 for(int i=0;i<4;i++)grid([&](float u,float v){
  float y=.49-i*.091+.071*sin(6*u+i*2+variant)+.022*sin(11*u+i);
  return V(.614*(u-.5),-.395+v*y,.023+.002*i);
 },tones[i],72,2);
 F=save;
}
void lantern(V p,float r,float top){
 pipe(p,p+Y*top,.004,charcoal);
 cylinder(p+Y*(top-.027),.073,.027,charcoal);
 oval(p,{r,r*.722,r},M(V(1.26,.938,.641),LIGHT),64);
 for(int j=-14;j<=14;j++){
  float f=j/14.8;
  ring(p+Y*(f*r*.722),X,Z,r*sqrt(1-f*f),.0027,M(V(.83,.57,.32),LIGHT),78);
 }
 cylinder(p-Y*(r*.73),r*.21,.023,ashWood);
}
void seat(V p,float w,M m,bool arm){
 auto prev=place(p);
 for(int s:{-1,1})for(int t:{-1,1})pipe({s*(w-.127),.007,t*.343},{s*(w-.159),.211,t*.312},.024,walnut,18,.039);
 m=M(m.c,home::bind(arm?home::Hide:home::Soft));
 home::pad({0,.206,0},{w,.08,.444},m);
 int n=arm?1:2;
 for(int i=0;i<n;i++){
  float dx=(w-.11)/n;V q((2*i+1-n)*dx,.377,.054);
  home::pad(q,{dx-.004,.12,.394},m,false,i?.07:.235);
  auto f=pose(q+V(0,.338,-.368),0,-.137);
  home::pad({}, {dx,.31,.13},m,true);
  for(int j:{-1,1})oval({dx*.45*j,0,.119},{.015,.015,.006},m.scale(.74),16);
  F=f;
 }
 for(int s:{-1,1})home::pad({s*(w-.07),.481,.002},{.093,.223,.439},m);
 F=prev;
}
void pillow(V p,float a,M m,bool striped=false){
 home::scatter(p,a,m,striped);
}
void characterWall(){
 // Reupholstered for a single detachable cushion. Keep the movable parts out of the fixed BVH.
 for(int i:{-1,1})for(int j:{-1,1})pipe({i*1.004f,.005f,-1.308f+j*.314f},{i*.971f,.21f,-1.308f+j*.307f},.029,walnut,18,.043);
 M moss(0x65746c,home::bind(home::Soft));
 home::pad({0,.205,-1.337},{1.189,.089,.432},moss);
 home::pad({0,.568,-1.687},{1.15,.366,.087},moss,true);
 for(int s:{-1,1}){
   home::pad({s*1.103,.482,-1.34},{.096,.245,.438},moss);
   auto reset=pose({s*.681,.721,-1.53},0,-.16);
   home::pad({},{.338,.259,.121},moss,true);
   F=reset;
 }
 pillow({-.832,.68,-1.155},1,sunflower);
 pillow({.836,.674,-1.175},-1,melon);
 sprig({-1.983,0,-1.221},1.65,12,biscuit);
 landscape({.48,1.88,-1.956},.97,0);
 landscape({-.127,1.87,-1.959},.55,1);
 // Floating oak shelves, a stoneware vase, books and a trailing plant.
 for(int j=0;j<2;j++){
  float y=1.21+.68*j;
  box({1.84,y,-1.85},{1.69,.048,.285},ashWood);
  for(int i=0;i<6;i++){
   float h=.19+.056*sin(8*i+j);
   V p(1.14+.053*i+.44*j,y+.024+h*.5,-1.846);
   box(p,{.05,h,.18},partyTone[(i+2*j)%5]);box(p+Z*.091-Y*(h*.21),{.045,.012,.002},ivory);
  }
  V p(1.95-.67*j,y+.024,-1.838);
  oval(p+Y*.094,{.115,.107,.11},j?ivory:0xb55830,32);
  pipe(p+Y*.119,p+Y*.214,.074,ivory,38,.061);
  for(int i=0;i<6;i++){
   V o=p+Y*.18,a=turn(i*2.41)*(.09+.03*sin(i))+Y*(.215+.083*sin(i*2));
   pipe(o,o+a,.0023,0x42572b);
   for(int b=1;b<=6;b++){
    float h=.29+b*.114;
    V c=o+a*h;
    V u=turn(i*2.41+b*2.79),w=u.cross(Y);
    grid([&](float f,float g){
     return c+u*(.077*f)+Y*(.033*f+.014*sin(f*PI))+w*((g-.5)*.054*sin(PI*f));},(i+b)%2?0x416e42:0x719348,12,4);
   }
  }
 }
}
void reading(){
 auto f=pose({-2.46,0,.525},1.17,0);
 seat({},.512,melon,true);pillow({-.064,.645,-.139},-.55,linen,true);
 F=f;
 V p(-2.89,0,-.365);
 cylinder(p,.17,.047,charcoal);
 pipe(p,p+Y*1.74,.012,copper);
 pipe(p+Y*1.73,p+Y*1.73+X*.335,.012,copper);
 V h=p+Y*1.486+X*.328;
 for(int i=0;i<136;i++){
  auto spot=[&](int n,int v){return h+turn(n*TAU/136)*(.269-.116*v+.011*(n%2))+Y*(.303*v);};
  quad(spot(i,0),spot(i+1,0),spot(i+1,1),spot(i,1),M(V(1.68,1.08,.56)*(i%2?.79:1),LIGHT));
 }
 ring(h,X,Z,.271,.005,copper,90);
 V t(-2.032,.01,1.28);
 cylinder(t,.198,.464,ashWood,.09);
 cylinder(t+Y*.46,.264,.039,M(0x92563a,home::bind(home::Board)));
 home::mug(t+Y*.499,.78,0,0xb65732);
}
void table(){
 auto f=pose({-.69,.018,.836},.21,0);
 for(int s:{-1,1}){
  cylinder({s*.34,0,0},.159,.358,ashWood);
  for(int i=0;i<40;i++){
   V p=turn(i*TAU/40)*.159+X*(s*.34);
   cylinder(p,.009,.358,ashWood.scale(.92));
  }
 }
 home::top(Y*.358);
 home::arrangement(Y*.407);
 F=f;
}
// Blanket climbs from the floor over the armrest and folds toward the seat.
void comforts(){
 home::blanket({1.176,0,-1.29});
 V p(1.773,.002,-1.205);
 cylinder(p,.313,.142,walnut);
 cushion(p+Y*.235,{.357,.21,.334},M(0xd89e53,LINEN));
 for(float y:{.179f,.194f,.259f,.274f}){
  auto f=place(p+Y*y,X*1.065,Y,Z);
  for(int i=0;i<100;i++){
   float a=i*TAU/100,b=(i+1)*TAU/100;
   auto rib=[&](float a){float c=cos(a),s=sin(a);return V(c,0,s)*(.336/pow(pow(abs(c),6.45)+pow(abs(s),6.45),1/6.45));};
   pipe(rib(a),rib(b),.006,ivory,7);
  }F=f;
 }
}
// Objects to pick up in later episodes.
void personal(bool dressed){
 auto f=pose({2.394,1.234,-1.855},-.1,0);
 V center(0,.144,0);
 pipe(center-Z*.047,center+Z*.035,.135,ashWood,64);
 pipe(center+Z*.035,center+Z*.039,.119,porcelain,64);
 for(int i=0;i<12;i++){
  V v(cos(i*PI/6),sin(i*PI/6),0);
  pipe(center+v*.102+Z*.04,center+v*.112+Z*.04,.003,charcoal);
 }
 for(float a:{.46f,2.59f})pipe(center+Z*.042,center+Z*.042+V(cos(a),sin(a),0)*(a>2?.066:.091),.004,charcoal);
 oval(center+Z*.046,.009,copper);
 for(int s:{-1,1})pipe({s*.078,.058,0},{s*.098,0,0},.009,walnut);
 F=f;
 auto g=pose({2.345,1.914,-1.833},-.17,0);
 landscape({0,.166,0},.355,1);F=g;
}

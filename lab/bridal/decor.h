void trunk(V at,float s,float tilt){
 V a=disk(tilt),b=a.cross(Y);
 auto old=place(at,a*s,Y*s,b*s);
 M hide(0x9a4322,LINEN),strap(0x562217,LINEN);
 box({0,.143,0},{.741,.274,.442},hide);
 for(float k:{-.36f,.36f})for(float j:{-.212f,.212f}){
  pipe({k,.012,j},{k,.265,j},.021,strap,24);
  for(float y:{.009f,.269f})oval({k,y,j},{.023,.012,.023},gilt,16);
 }
 for(float y:{.027f,.185f,.255f}){
  box({0,y,0},{.752,.016,.45},strap);
  box({0,y,0},{.755,.003,.454},gilt);
 }
 for(float k:{-.241f,.241f}){
  box({k,.146,0},{.047,.28,.463},strap);
  trim({k,.171,.236},.051,.068,.006,gilt);
  for(int i=0;i<11;i++)oval({k,.024+.023*i,.235},{.0025,.0025,.0025},gilt,8);
 }
 for(float k:{-.084f,.084f})pipe({k,.171,.215},{k,.171,.283},.012,gilt,12);
 pipe({-.09,.171,.278},{.09,.171,.278},.017,strap,24);
 F=old;
}
void leafBranch(V base,float a,float len,float height){
 V u=disk(a),v=u.cross(Y);
 auto pt=[&](float t){return base+u*(len*t)+Y*(height*t*(1.68-.68*t));};
 for(int i=0;i<31;i++){
  float f=i/31.f;
  pipe(pt(f),pt(f+.032),.004*(1-.8*f),0x56571d,6);
  if(i<8)continue;
  float k=sin((f-.25)*PI*1.33)*R(.75,1.13);
  for(float side:{-1.f,1.f}){
   V p=pt(f),q=p+(u*.13+v*(.22*side))*k+Y*R(-.06,.075);
   V r=q+u*.076+v*(.092*side)-Y*R(.06,.14);
   M l=M(0x598033,LEAF).scale(R(.39,1.1));
   quad(p,q-u*.023,r,q+u*.023,l);
  }
 }
}
void furnishing(){
 trunk({-1.3,.004,-.82},1.19,.13);trunk({-1.33,.347,-.86},.89,-.17);
 // Tall palm in glazed planter, one source of broken morning shadows
 pipe({-2.43,.002,-.79},{-2.43,.52,-.79},.187,{0x294b46,METAL},54,.269);
 ring({-2.43,.515,-.79},X,Z,.26,.012,gilt);
 for(int j=0;j<24;j++)leafBranch({-2.43,.5,-.79},j*2.4,R(.34,1.16),R(.65,1.63));
 // pleated floor lamp
 const V L(2.32,0,-1.46);
 pipe(L,L+Y*.055,.193,brass,48);pipe(L,L+Y*1.64,.014,gilt,24);
 for(int j=0;j<6;j++)oval(L+Y*(1.22+.035*j),.029,brass,18);
 for(int i=0;i<144;i++){
  auto p=[&](int i,int h){return L+disk(i*TAU/144)*(.315-.127*h+.015*(i%2))+Y*(1.39+h*.41);};
  quad(p(i,0),p(i+1,0),p(i+1,1),p(i,1),M(V(.89,.56,.24)*(i%2?.77:1),LIGHT));
 }
 for(int j:{0,1})ring(L+Y*(1.39+j*.41),X,Z,.32-.127*j,.009,gilt,90);
 // The round mirror sees a second window in the facing wall
 for(int i=0;i<9;i++){
  float x=.1+i*.4;
  for(int j=0;j<5;j++){
   V q(x,1.f+j*.394,4.93);
   box(q,{.354,.345,.032},M(V(.96f,.83f,.59f)*(.24f+.15f*j),LIGHT));
   trim(q-Z*.025,.36,.35,.023,walnut);
  }
 }
 // An actual curtain and console across the room, visible in reflections.
 auto old=place({1.62,0,2.98},-X,Y,-Z);
 drape(-.52,1);drape(1.12,-1);F=old;
 box({2.24,.48,4.61},{2.3,.96,.30},walnut);
 box({2.24,.978,4.61},{2.35,.057,.33},cream);
 flowers({2.23,1.007,4.53},1.49);
 for(int j=0;j<10;j++){
  float x=1.55+.22*j;
  pipe({x,3.42,4.34},{x,2.34+sin(j*.44)*.38,4.34},.01,gilt);
 }
 // Perfume bottles with brass atomizers
 for(int i=0;i<3;i++){
  V p(1.235+i*.1,.846,-1.446+.062*(i%2));
  float h=.076+i*.024;
  pipe(p,p+Y*h,.036,i==1?M(0xa76222,METAL):M(0xf5d7af),16);
  pipe(p+Y*h,p+Y*(h+.03),.014,brass,24);
  ring(p+Y*(h-.003),X,Z,.033,.007,gilt);
 }
 // silk wedding knot
 V a(.215,2.04,-1.88);
 pipe(a,a+Y*1.44,.002,ruby);
 for(int i=0;i<6;i++){
  V u=X*cosf(i*TAU/6)+Y*sinf(i*TAU/6);
  ring(a+u*.068,X,Y,.048,.008,ruby);
 }
 for(int i=-9;i<=9;i++)pipe(a-Y*.182+X*(i*.0019),a-Y*(.39+.009*R())+X*(i*.0028),.0019,ruby);
 pipe(a,a-Y*.19,.006,ruby);oval(a-Y*.16,{.021,.031,.021},gilt,18);
 // Flower petals scattered around floor, edge curling off wood
 for(int i=0;i<105;i++){
  V p(R(-2,2),.002,R(-.75,1.43));
  V u=disk(R(0,TAU)),v=u.cross(Y);
  for(int j=-4;j<4;j++){
   auto pt=[&](int j,int s){return p+u*(.006*j)+v*(.018*s*sqrtf(sat(1-j*j*.0625)))+Y*(.00048*j*j);};
   quad(pt(j,-1),pt(j,1),pt(j+1,1),pt(j+1,-1),i%4?ruby:ivory);
  }
 }
}

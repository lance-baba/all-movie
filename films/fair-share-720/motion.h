const M knit(0x264755,WOOL),band(0x162a38,WOOL),lagoon(0x237f77,KPAINT),ink(0x162b2f),papaya(0xeb8540,KPAINT),shell(0xffefcf,KPAINT);
const V origin(-.15,.934,-.81);
float stepAt(int a,int b){return smooth(sat((frame-a)*1.f/(b-a)));}
void fruit(V p,float r,int n){
 auto old=pose(p,n*2.4,0);
 auto pt=[&](float a,float b){float c=cosf(b);
 return disk(a)*(r*c*(.96+.28*sinf(b))*(1+.022*cosf(5*a)+.012*sinf(3*a)))+Y*(r*(1.12+1.12*sinf(b)-.125*expf(-c*c*14)*sat(sinf(b))));};
 M red(n%3?0xd71b16:0xf23722,KPAINT);
 grid([&](float u,float v){return pt(TAU*u,(v-.5)*PI);},red,76,48);
 for(int j=0;j<7;j++){
  float b=-.96+j*.328;int ct=round(18*cos(b));
  for(int i=0;i<ct;i++){
   float a=TAU*(i+(j%2)*.5)/ct;
   auto f=pose(pt(a,b),PI*.5-a,-b);
   oval({0,0,.00002},{.00045,.00082,.00032},M(0xffdb8d),9);F=f;
  }
 }
 for(int i=0;i<7;i++){
  V d=disk(i*TAU/7);
  grid([&](float a,float b){return d*(r*.68*b)+d.cross(Y)*(r*.155*(a*2-1)*sin(b*PI))+Y*(r*(2.091+.133*sin(PI*b)-.167*b*b+.052*sin(i*7)*b));},M(i%2?0x467b24:0x78ab36,LEAF),5,10);
 }
 pipe(Y*(r*2.08),Y*(r*2.35)+X*.002,.0015,M(0x517325),9,.00082);
 F=old;
}
void dish(V q,bool blue,bool finish=true){
 auto f=place(q);
 M color=blue?lagoon:papaya;
 home::lathe({{0,.001},{.06,.001},{.065,0},{.067,0},{.068,.004},{.078,.006},{.086,.012},{.096,.029},{.096,.032},{.093,.033},{.091,.031},{.084,.018},{.077,.011},{.069,.008},{0,.008}},color,112);
 pipe(Y*.0079,Y*.0083,.0691,shell,104);
 ring(Y*.032,X,Z,.094,.0019,shell,90);
 int ct=blue?6:7;
 for(int i=0;i<ct;i++)fruit(disk(1.57+i*TAU/ct)*.056+Y*.0083,(blue?.0232:.02135)+.00069*cos(7*i+2),i);
 if(finish)fruit(Y*.0083,blue?.0285:.0213,8);
 F=f;
}
void number(int number){
 M lit(0xb6ffca,LIGHT);
 auto bar=[&](float x,float z,float w,float d){box({x,.0205,z+.134},{w,.0008,d},lit);};
 for(int i=0;i<3;i++){
  int digit=number/(i==0?100:i==1?10:1)%10;
  if(!number&&i<2)continue;
  int mask=vector<int>{63,6,91,79,102,109,125,7,127,111}[digit];
  float x=(i-1)*.023-.005;
  for(int j=0;j<7;j++)if(mask&(1<<j)){
   if(j%3==0)bar(x,j==6?0:j==0?-.014:.014,.0145,.0026);
   else bar(x+(j<3?.008:-.008),j==1||j==5?-.007:.007,.0028,.0126);
  }
 }
 bar(.039,.004,.008,.0014);bar(.039,.011,.008,.0014);bar(.039,.017,.008,.0014);
 bar(.035,.007,.0014,.008);bar(.043,.01,.0014,.014);
}
void padXY(V p,float w,float h,float d,float r,M m){auto old=place(p,X,-Z,Y);slab({},w,d,h,r,m);F=old;}
void weigh(){
 bool second=frame>=86;
 box(origin-Y*.034,{1.34,.068,.704},M(0xba8051,OAK));
 auto f=place(origin);
 padXY({0,.009,.032},.225,.018,.268,.016,lagoon);
 padXY({0,.018,.032},.223,.004,.267,.015,shell);
 pipe(Y*.019,Y*.028,.099,steel,100);
 pipe(Y*.028,Y*.029,.097,ivory,100);
 padXY({0,.0197,.134},.112,.001,.041,.006,ink);
 for(int s:{-1,1})pipe({s*.081,.019,.135},{s*.081,.022,.135},.012,lagoon,30);
 number(second?(frame<97?176:frame<99?198:200):(frame<6?0:frame<8?146:200));
 float drop=1-stepAt(0,6);
 if(!second){
  dish(Y*(.029+.036*drop),true);
  float retreat=stepAt(6,14),freeThumb=stepAt(5,8);
  for(int s:{-1,1}){
   auto grip=place({s*(.097+retreat*.179),.029+.036*drop+.062*retreat,0},X*s,Y,Z);
   oval({.033,.016,0},{.03,.023,.041},flesh,25);
   pipe({.037,.018,0},{.24,.092,.025},.029,knit,22,.055);
   for(int j=-1;j<=2;j++){
    V p(0,0,(j-.5)*.016);
    form({p+V(.029,.012,0),p+V(.007,.009,0),p+V(-.005,.009,0),p+V(-.009,.012,0)},{.009,.008,.007,.005},flesh,Z,1,16,20);}
   form({{.036,.017,-.02},{.019,.031,-.016},{.002,.042+.01*freeThumb,-.01},{-.006,.041+.013*freeThumb,-.008}},{.014,.012,.01,.007},flesh,Z,.84,16,22);
   oval({-.005,.041+.013*freeThumb,-.008},{.007,.008,.0084},flesh,24);
   oval({-.006,.048+.013*freeThumb,-.008},{.005,.0012,.0059},M(0xffd3b6,SKIN),20);
   F=grip;
  }
 }else{
  dish(Y*.029,false,false);
  float lift=1-stepAt(87,96),release=stepAt(96,100),up=stepAt(99,106);
  V p={.044*lift*lift,.0373+.087*lift,-.012*lift*lift};
  fruit(p,.0213,8);
  if(frame<107){
   auto g=place(p+V(.108*up,.147*up,0));
   V palm(.069,.102,-.021);
   pipe(palm,{.25,.18,-.04},.027,knit,36,.05);
   oval(palm,{.043,.027,.036},flesh,30);
   float o=.005*release+.017*up;
   form({palm,{.042,.068,.015},{.024,.048,.023+o},{.005,.033,.027+o}},{.023,.014,.011,.008},flesh,X,1,18,23);
   form({palm,{.023,.087,-.034},{-.003,.057,-.035-o},{-.005,.033,-.027-o}},{.014,.011,.009,.007},flesh,X,1,18,28);
   for(int k:{-1,1}){
    V pad(.005*k,.033,k*(.027+o));
    oval(pad,{.008,.010,.0078},flesh,26);
    oval(pad+Z*(.00715*k)+Y*.001,{.0059,.0061,.0012},M(0xffd4b9,SKIN),21);
   }
   for(int j=0;j<3;j++){
    V b(.04+.015*j,.079,-.043+.012*j);
    form({palm,b,b+V(-.006,-.018,.002),b+V(.007,-.025,.016)},{.014,.01,.008,.006},flesh,X,1,12,18);}
   F=g;
  }
 }
 F=f;
}

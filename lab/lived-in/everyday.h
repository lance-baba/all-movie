namespace life {
void lesson(){
 for(int i=0;i<3;i++)herb({-3.43,.8535,-2.52+i*1.18},.194+.039*(i%2),i==1?teal:leather);
 box({2.856,1.496,-3.124},{.985,.824,.096},oak);
 box({2.856,1.496,-3.066},{.934,.778,.032},cork);
 pinned({2.647,1.599,-3.046},.292,.409,.053,cream,0);
 pinned({3.057,1.571,-3.042},.3,.364,-.08,linen,1);
 pinned({2.849,1.296,-3.034},.29,.188,.111,lemon,2);
 for(int i=0;i<4;i++)pinned({-3.007+.304*(i%2),2.026-.411*(i/2),-3.076},.254,.314,.16*sin(i*5),i?paper:cream,i%3);
 for(int i=0;i<11;i++)pipe({-.018+i*.013,1.006,-2.26},{-.016+i*.013,1.238,-2.26},.0068,i%3?mint:gold,12);
 pipe({.048,1,-2.26},{.048,1.155,-2.26},.092,teal,28);
 mug({.518,1,-2.066},mint,1.37);
 herb({-.694,1,-2.148},.15,leather);
 notebook({1.018,.765,.617},-.092,1.06,true);
 marker({1.245,.766,.744},gold,-.133);
 soft({1.225,.777,.543},{.045,.024,.031},.006,0xe48978);
 flask({.735,.765,.509},mint,.89);
 notebook({-1.062,.765,1.91},-.14,1,false);
 marker({-.83,.766,2.019},red,-.23);
 flask({-1.244,.765,1.76},leather,.84);
 flask({1.234,.765,-.771},denim);
 kids::bag({1.83,.457,1.02},.84,coral);
 kids::bag({-1.837,.457,-.312},.89,denim);
}
void displayBook(V p,float yaw,M m,int style){
 Frame f=pose(p,yaw,-.12);
 box({0,.159,0},{.224,.318,.032},m);
 box({.004,.159,0},{.219,.308,.026},paper);
 poster({0,.172,.0162},.184,.236,style%2?M(0xe0e7d1):M(0xf2aa6b),style);
 for(int j=0;j<2;j++)panel({0,.036-j*.013,.017},X*(j?.08:.145),Y*.005,cream);
 for(int s:{-1,1}){
  pipe({s*.076,.012,-.005},{s*.076,.134,-.028},.004,brass);
  pipe({s*.076,.134,-.028},{s*.076,.013,-.12},.004,brass);
 }
 F=f;
}
void reading(){
 for(int s:{1,-1}){
  V p(1.765*s,.801,.03);
  for(int k:{-1,1})displayBook(p+V(.62*k,.001,-.028),-.13*k,k<0?mint:red,(s+2)*(k+2));
  if(s==1)herb(p+X*.327+Z*.12,.101,teal);
  else {
   notebook(p+V(.057,0,.08),-.086,1.27,false);
   V q=p+V(-.301,.084,.015);
   box(q,{.179,.168,.145},mint);
   for(int i=0;i<13;i++){
    Frame b=pose(q+V(.011*i-.064,.067,.004*i-.026),0,0,.018*(7-i));
    box({0,.042,0},{.042,.149,.002},M(covers[i%7]));
    pipe({0,.096,.002},{0,.096,.004},.008,paper,14);
    F=b;
   }
   tag(62,{-.014+q.x,.886,.119},.174,.081);
  }
 }
 // Reading seats and a low library cart, both outside the central bay.
 for(int i=0;i<3;i++){
  V p(-3.48+.62*(i==1),0,-.53+.679*i);
  M m=i==1?M(0xe29533,LINEN):denim;
  pipe(p,p+Y*.288,.244,m,44);
  oval(p+Y*.288,{.248,.049,.248},m,38);
  ring(p+Y*.269,X,Z,.244,.004,paper,40);
 }
 Frame f=pose({3.382,0,.518},-.557,0);
 for(int x:{1,-1})for(int z:{1,-1}){
  V q(x*.371,.058,z*.151);
  pipe(q-Z*.016,q+Z*.016,.058,rubber,20);
  pipe(q-Z*.018,q+Z*.018,.029,chrome,16);
  pipe(q,q+Y*.906,.02,teal,16);
 }
 for(int s:{1,-1})pipe({.371*s,.96,-.151},{.371*s,.96,.151},.021,teal,20);
 for(int i=0;i<2;i++){
  float h=.165+.364*i;
  box({0,h,0},{.802,.037,.391},mint);
  for(int s:{-1,1})box({.382*s,h+.102,0},{.035,.216,.338},teal);
  box({0,h+.126,-.16},{.793,.214,.033},teal);
  for(int j=0;j<9-i*4;j++){
   float t=.168+R(0,.073);
   box({-.32+.045*j,h+.0185+t*.5,.012},{.041,t,.219},M(covers[(i+j)%7]));
   panel({-.32+.045*j,h+.086,.1223},X*.034,Y*.018,ivory);
  }
  texts({.23,h+.0185,0},-.1,3+i*3);
 }
 soft({0,.845,-.15},{.685,.138,.033},.011,ink);
 tag(63,{0,.845,-.131},.452,.139);
 F=f;
}
void bicycle(){
 Frame f=pose({2.721,0,-.066},-.15,0);
 V a(-.512,.325,0),b(.512,.325,0),c(-.14,.331,0),d(-.254,.826,0),e(.276,.813,0),g(.335,.661,0);
 M color(0x199d95,METAL);
 for(V h:{a,b}){
  ring(h,X,Y,.301,.024,rubber,58);
  ring(h,X,Y,.28,.011,chrome,48);
  for(int k=0;k<24;k++)pipe(h+Z*(k%2?.027:-.027),h+V(cosf(k*PI/12),sinf(k*PI/12),0)*.28,.0018,chrome,5);
  pipe(h-Z*.063,h+Z*.063,.032,iron,16);
  for(int s:{1,-1})pipe(h+Z*(s*.054),h.x<0?d:g,.015,color,12);
 }
 pipe(d,c,.021,color,14);pipe(e,g,.021,color,14);
 pipe(c,g,.024,color,14);pipe(d,e,.019,color,14);
 pipe(a,c,.017,color,14);pipe(d,{-.285,.938,0},.015,chrome,12);
 oval({-.296,.95,0},{.114,.034,.078},leather,24);
 pipe(e,{.237,.979,0},.017,chrome,12);
 pipe({.237,.979,-.258},{.237,.979,.258},.014,chrome,14);
 for(int s:{-1,1})pipe({.237,.979,s*.177},{.211,.983,s*.271},.021,leather,14);
 ring(c+Z*.067,X,Y,.089,.013,iron,36);
 for(int s:{-1,1}){
  V p=c+V(.086*s,.118*s,.068*s);
  pipe(c+Z*(s*.068),p,.012,chrome,10);
  box(p+Z*(s*.05),{.077,.022,.101},rubber);
 }
 pipe(a+V(0,.023,.066),c+V(0,.088,.066),.004,iron);
 pipe(a+V(0,-.023,.066),c+V(0,-.088,.066),.004,iron);
 pipe(c,{-.296,.005,-.209},.013,iron);
 // Luggage rack and a red rear reflector.
 for(int s:{-1,1})pipe(a+Z*(s*.058),{-.65,.704,.085*s},.008,chrome);
 box({-.56,.703,0},{.426,.021,.19},iron);box({-.767,.714,0},{.027,.056,.073},red);
 F=f;
}
void commute(){
 bicycle();
 for(int k=0;k<2;k++){
  float x=2.587+k*.659;
  for(float dx:{-.165f,.165f})pipe({x+dx,0,-1.952},{x+dx,.837,-1.952},.028,chrome,14);
  pipe({x-.165,.837,-1.952},{x+.165,.837,-1.952},.028,chrome,14);
 }
 leaves({1.66,0,-.455},12,.624);leaves({-1.651,0,-.651},11,.627);
 // A rolled-up umbrella on the bench, the hooked end projects past the folds.
 Frame f=pose({1.456,.511,-.584},.114,0);
 pipe({-.41,0,0},{.339,0,0},.009,chrome);
 pipe({-.409,0,0},{-.37,0,0},.006,ink,10,.013);
 for(int i=0;i<9;i++){
  grid([&](float u,float v){
   float t=(v+i)*TAU/9+.32*u;
   return V(-.351+u*(.603+.023*sin(PI*v)),0,0)+(Y*cos(t)+Z*sin(t))*(.013+.03*u+.0045*sinf(v*PI));
  },i%2?lemon:coral,10,6);
 }
 pipe({.068,0,0},{.098,0,0},.041,coral,28);
 pipe({.27,0,0},{.377,0,0},.012,leather);
 for(int j=0;j<20;j++){
  auto end=[&](int k){float a=PI*k/20;return V(.377+.057*sin(a),.057-.057*cos(a),0);};
  pipe(end(j),end(j+1),.012,leather,10);
 }
 F=f;
 V p(1.819,1.722,-1.154);
 box(p,{.482,.671,.031},cream);poster(p+Z*.018,.426,.6,M(0xf4935c),2);
 // Protective rails and anchors below the route panel.
 for(int s:{-1,1})for(int j:{-1,1})pipe({-1.342+.691*s,1.549+.829*j,-.961},{-1.342+.691*s,1.549+.829*j,-.954},.01,chrome,16);
}
}

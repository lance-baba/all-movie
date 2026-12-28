namespace life {
void prints(V p,float yaw,bool winter,int n,float s=1){
 Frame f=pose(p,yaw,0);
 for(int i=0;i<n;i++){
  int side=(i%2?1:-1);
  Frame g=pose({s*(side*.093+.022*sinf(1.23*i)),.001,s*i*.406},side*.13,0);
  M shade=winter?M(0x9eb5c4,19):M(0xbd8249,18);
  M rim=winter?ice:sand;
  for(int j=0;j<2;j++){
   V a(0,0,s*(j?.028:-.094));
   oval(a,V(.054,.0025,j?.083:.039)*s,shade,24,.074);
   for(int k=0;k<10;k++){
    float t=R(0,TAU);V b=a+V(.051*cos(t),0,(j?.085:.041)*sin(t))*s;
    oval(b,V(.013,.006,.013)*s,rim,9,.24);
   }
   for(int k=0;k<(j?4:2);k++){
    float z=j?k*.031-.043:k*.029-.014;
    pipe(a+V(-.033,.003,z),a+V(.031,.003,z+.012),.002,rim,5);
   }
  }
  F=g;
 }
 F=f;
}
void hat(V p,float s){
 Frame f=place(p,X*s,Y*s,Z*s);
 M straw(0xd99846,LINEN);
 pipe({},Y*.012,.182,straw,48);
 oval(Y*.035,{.097,.092,.105},straw,42);
 pipe(Y*.017,Y*.045,.102,denim,40,.101);
 for(int i=0;i<12;i++)ring(Y*.012,X,Z,.104+.0062*i,.0016,birch,44);
 F=f;
}
void beach(){
 tote({-1.773,.016,.293},.288,denim,1.05);
 flask({-1.52,.016,.241},coral,.875);
 hat({-1.183,.016,.546},.98);
 // Sand moulds on a low packed mound. Roughened top edge, crenellations and a twig flag.
 Frame f=pose({1.231,.0,.304},-.236,0);
 M packed(0xd69753,18);
 oval(Y*.019,{.541,.058,.39},sand,42,.081);
 soft({0,.126,0},{.518,.154,.384},.037,packed);
 for(int k:{1,-1})for(int j:{1,-1}){
  V a(k*.218,.035,j*.167);
  float h=(k==1&&j==1)?.192:.292;
  pipe(a,a+Y*h,.141,packed,32,.097);
  for(int i=0;i<7;i++)pipe(a+Y*h+disk(i*TAU/7)*.069,a+Y*(h+.043)+disk(i*TAU/7)*.069,.026,sand,8,.022);
  oval(a+Y*.017,{.151,.044,.15},sand,22,.108);
 }
 pipe({0,.196,0},{0,.471,0},.148,sand,36,.102);
 pipe({.003,.452,.022},{.024,.748,.04},.006,walnut,10);
 tri({.024,.744,.04},{.203,.698,.021},{.016,.649,.033},coral);
 for(int i=-3;i<=3;i++)oval({.026*i,.097+.027*(3-abs(i)),.199},{.018,.014,.012},i%2?cream:oak,12);
 for(int i=0;i<46;i++){
  float a=i*TAU/46;oval({.508*cos(a),.002,.383*sin(a)},V(R(.015,.038),R(.009,.026),.03),packed,10,.138);
 }
 F=f;
 // Small beach sandals point back to the umbrella.
 for(int k:{-1,1}){
  V a(-.635+.072*k,0,.829+.044*k);Frame g=pose(a,.32+.14*k,0);
  oval(Y*.008,{.05,.011,.113},coral,28);
  for(int side:{-1,1})stroke3({.043*side,.01,.033},{side*.028,.067,-.016},{0,.013,-.064},.008,ivory,.007);
  F=g;
 }
 prints({.454,0,.654},.19,false,6,.688);
}
void walking(){
 prints({.434,0,-.577},.206,false,7);
 prints({-.497,0,.369},-.708,false,5,.83);
 // Weathered route sketch on the actual direction post.
 Frame g=pose({.929,0,-.516},-.12,0);
 box({0,.968,.083},{.686,.636,.046},walnut);
 box({0,.969,.111},{.623,.568,.018},paper);
 for(int i=0;i<8;i++){
  for(int j=0;j<30;j++){
   auto at=[&](float n){return V(-.30+.02*n,.746+.049*i+.022*sin(.4*n+.62*i)+.015*sin(.9*n),.121);};
   pipe(at(j),at(j+1),.002,cork,5);
  }
 }
 for(int i=0;i<24;i++){
  auto trail=[&](float n){return V(-.23+.018*n+.06*sin(n*.429),.775+.0146*n,.125);};
  pipe(trail(i),trail(i+1),.008,mint,8);
  if(i%8==0){V p=trail(i);pipe(p,p+Z*.006,.023,i==8?red:ink,20);}
 }
 tag(59,{0,1.191,.127},.51,.112,ink);
 for(int i:{-1,1})for(int j:{-1,1})pipe({.294*i,.968+.269*j,.121},{.294*i,.968+.269*j,.127},.009,iron);
 for(int j=0;j<2;j++)ring({0,.45+.084*j,0},X,Z,.056,.007,cream,28);
 F=g;
 // Pack-sized rolled sleeping pad secured with straps.
 Frame pad=pose({-.88,0,-.295},.43,0);
 pipe({-.263,.548,0},{.263,.548,0},.103,coral,38);
 for(int i:{1,-1}){
  for(int j=0;j<7;j++)ring({i*.264,.548,0},Y,Z,.015+.013*j,.003,ivory,36);
  ring({.112*i,.548,0},Y,Z,.103,.011,ink,32);
  pipe({.111*i,.545,.101},{.111*i,.341,.086},.012,ink);
  box({.111*i,.432,.1},{.033,.028,.015},brass);
 }
 F=pad;
 // Two hiking poles planted next to the rope fence.
 for(int s:{1,-1}){
  V foot(-1.694+.21*s,0,-.554),up(-1.482+.062*s,1.247,-.76);
  pipe(foot,up,.009,chrome,14);
  pipe(mix(foot,up,.23),mix(foot,up,.67),.011,red,14);
  pipe(mix(foot,up,.871),up,.023,leather,18);
  ring(up-Y*.083,X,Y,.063,.005,ink,20);
  pipe(foot,mix(foot,up,.068),.015,rubber,12);
 }
 for(int i=0;i<42;i++){
  int s=i%2?1:-1;
  oval({s*R(1.375,2.812),-.004,R(-.44,1.082)},V(.088,.045,.052)*R(.36,1.22),M(0xb67f52,ROCK),10,.2);
 }
}
void lodge(){
 prints({.159,0,-1.266},-.387,true,8,.77);
 prints({-.981,0,-1.343},-.192,true,7,1.03);
 Frame h=pose({2.08,.08,-6.92},-.21,0);
 // Wood rack under the right-hand window.
 for(int s:{1,-1})box({1.626+s*.664,.408,2.525},{.069,.974,.492},ebony);
 box({1.626,.031,2.525},{1.42,.147,.511},walnut);
 for(int row=0;row<4;row++)for(int k=0;k<(row%2?6:7);k++){
  V a(1.626+.171*(k-(row%2?2.5:3)),.186+.149*row,2.292);
  V b=a+Z*R(.463,.549);
  pipe(a,b,.083,walnut,15);
  pipe(b,b+Z*.003,.076,birch,14);
  for(int j=1;j<=3;j++)ring(b+V(.003,.001,.004),X,Y,.017*j,.002,oak,18);
 }
 soft({1.626,.794,2.539},{1.49,.128,.602},.057,ice);
 for(int s:{1,-1}){
  pipe({.698*s,2.181,2.19},{.698*s,2.181,2.459},.021,iron,16);
  V a(.698*s,1.992,2.42);
  box(a,{.148,.246,.139},M(V(2.45,1.191,.24),LIGHT));
  for(int k:{-1,1}){
   box(a+Y*(k*.139),{.192,.034,.174},iron);
   for(int j:{-1,1})box(a+V(k*.077,0,j*.073),{.012,.248,.012},iron);
  }
  pipe(a+Y*.141,a+Y*.211,.011,iron);
 }
 F=h;
 Frame f=pose({1.798,0,.448},-.648,0);
 // Low timber sled with steel runners and slack tow rope.
 for(int s:{-1,1}){
  float x=s*.194;
  pipe({x,.018,-.441},{x,.018,.356},.017,iron,14);
  stroke3({x,.018,.356},{x,.019,.598},{x,.228,.56},.017,iron,.017,24);
  for(int k=-1;k<=1;k++)beam({x,.026,k*.324},{x,.191,k*.324},.034,.035,red);
 }
 for(int j=-1;j<=1;j++)box({0,.19,j*.324},{.476,.038,.057},red);
 for(int i=-2;i<=2;i++){
  soft({i*.088,.222,.016},{.078,.026,.959},.009,birch);
  for(int k:{1,-1})pipe({i*.088,.234,.324*k},{i*.088,.237,.324*k},.005,iron,12);
 }
 pipe({-.194,.226,.56},{.194,.226,.56},.018,red,14);
 for(int s:{-1,1})stroke3({s*.173,.229,.56},{s*.175,.009,.696},{0,.009,.801},.009,leather,.009);
 stroke3({0,.009,.801},{-.062,.007,1.104},{-.259,.008,1.072},.009,leather,.009);
 for(int s:{1,-1}){
  Frame mitten=pose({s*.059,.235,.066+s*.032},s*.261,0);
  oval(Y*.023,{.051,.026,.087},coral,22);
  oval({-.046*s,.027,.008},{.024,.018,.041},coral,16);
  soft({0,.023,-.092},{.086,.041,.055},.015,linen);
  F=mitten;
 }
 F=f;
 for(int i=0;i<12;i++)oval({.53+.62*cos(i*PI/6),0,-.214+.471*sin(i*PI/6)},V(.083,.058,.078)*R(.3,1.12),ice,16,.124);
}
}

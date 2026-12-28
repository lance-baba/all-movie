namespace farm {
const M roof(0x444952,18),post(0x67321e,WOOD),wall(0xf5e3bb,PLASTER),brick(0xb8613f,18),slate(0xa09d8e,18);
void pavings(){
 box({0,-.068,0},{20,.112,20},mud);
 for(int j=-10;j<=9;j++)for(int i=-10;i<=10;i++){
  float x=(i+(j%2)*.5)*.794;
  soft({x,-.03,j*.568},{.786,.06,.561},.009,slate.scale(R(.78,1.28)),2);
 }
}
void roofTiles(V p,int n,int rows){
 Frame f=place(p);
 float w=n*.192;
 box({0,-.122,0},{w+.024,.182,.164},post);
 for(int j=0;j<rows;j++){
  Frame a=pose({0,.142*j,-.307*j},0,.44);
  box({0,0,0},{w,.062,.39},roof);
  for(int i=0;i<n;i++){
   V q((i-n*.5+.5)*.192,.043,0);
   pipe(q+Z*.186,q-Z*.197,.064,roof.scale(R(.71,1.41)),10,.056);
   if(!j)pipe(q+Z*.187,q+Z*.192,.038,ink,10);
  }
  F=a;
 }
 F=f;
}
void dwelling(){
 box({0,1.66,-3.85},{10.6,3.42,.218},wall);
 for(int j=0;j<6;j++)for(int i=-13;i<=13;i++){
  box({(i+(j%2)*.5)*.388,.066+.133*j,-3.74},{.377,.122,.103},brick.scale(R(.55,1.09)));
 }
 for(int s:{1,-1}){
  V a(s*2.65,1.74,-3.65);box(a,{2.32,1.733,.14},post);
  for(int j=-1;j<=1;j++){
   V b=a+X*(j*.732);
   panel(b+Z*.104,X*.693,Y*1.597,M(0x476562,FARGLASS));
   for(int k=-1;k<=1;k++)box(b+Z*.123+Y*(k*.399),{.715,.041,.045},post);
   box(b+Z*.121,{.04,1.593,.042},post);
  }
  box(a+V(0,-.914,.098),{2.52,.116,.424},slate);
 }
 box({0,1.29,-3.603},{1.88,2.79,.22},post);
 for(int s:{-1,1}){
  for(int i=0;i<7;i++)box({s*(.062+.118*i),1.41,-3.477},{.113,2.345,.067},M(0x894023,WOOD).scale(R(.81,1.16)));
  for(float y:{.417f,1.97f,2.408f})box({s*.418,y,-3.428},{.839,.09,.053},post);
  V k(s*.162,1.514,-3.431);pipe(k,k+Z*.054,.073,brass,26);
  ring(k+V(0,-.069,.083),X,Y,.073,.012,brass,28);
  for(float x:{1.096f,4.18f}){
   V p(s*x,0,-2.522);
   pipe(p,p+Y*2.924,.098,post,26);pipe(p,p+Y*.296,.155,slate,12,.125);
   beam(p+Y*2.31,p+Y*2.801-X*(s*.472),.128,.102,post);
  }
 }
 for(int i=0;i<2;i++)box({0,.057+i*.117,-3.215-i*.136},{2.109-i*.11,.116,.647-i*.28},slate);
 box({0,2.93,-2.53},{10.72,.212,.217},post);
 for(int i=-19;i<=19;i++)beam({i*.263,2.917,-2.076},{i*.263,3.53,-3.831},.118,.142,post);
 roofTiles({0,3.097,-2.09},56,9);
 for(int side:{-1,1}){
  V p(side*1.675,2.456,-2.426);
  pipe(p+Y*.19,p+Y*.441,.012,ink);
  oval(p,{.211,.224,.211},M(0xd4311a,LINEN),44);
  for(int i=0;i<16;i++){
   V d=disk(i*TAU/16);
   suv::trace([&](float t){return p+d*(.211*sin(PI*t))+Y*(.226*cos(PI*t));},.003,M(0xe19332),26,5);
  }
  for(int j:{1,-1})pipe(p+Y*(.199*j),p+Y*(.243*j),.102,brass,26);
  pipe(p-Y*.251,p-Y*.43,.018,ruby,16,.026);
 }
}
void peppers(V p){
 for(int k=0;k<2;k++){
  V top=p+X*(.228*k);
  pipe(top,top-Y*.817,.005,cane);
  for(int j=0;j<32;j++){
   V b=top-Y*(.065+.021*j),d=disk(2.4*j),t=b+d*R(.061,.122)-Y*R(.148,.214);
   pipe(b,b+d*.053-Y*.041,.008,herb,6);
   form({b+d*.024-Y*.022,b+d*.078-Y*.082,t},{.012,.026,.002},red.scale(R(.49,1.25)),X,.8,9,12);
  }
 }
}
void arbor(){
 for(float z:{-2.265f,.151f,2.41f})for(float x:{-3.752f,-1.972f}){
  pipe({x,0,z},{x,2.349,z},.052,post,12);
  if(x<-3)pipe({x-.187,0,z},{x-.035,2.379,z+.24},.033,walnut,12,.01);
  beam({x,2.34,z},{x+1.122,2.368,z},.065,.082,post);
 }
 for(int i=0;i<6;i++){
  float x=-3.93+i*.45;
  pipe({x,2.367,-2.38},{x,2.367,2.67},.028,cane);
  for(int j=0;j<13;j++){
   V b(x,2.384,-2.22+j*.371);
   for(int k=0;k<3;k++)leafBranch(b,j*2.37+k*1.86,R(.22,.47),R(-.091,.315));
   if(R()<.26){pipe(b-Y*.18,b+Y*.012,.006,herb);for(int k=0;k<38;k++){
    float w=.086*(1-k/51.f);oval(b-Y*(.111+.006*k)+disk(2.39*k)*w,.032,M(0x512b56).scale(R(.54,1.58)),10);}
   }
  }
 }
}
void garden(){
 for(int s:{1,-1}){
  box({s*4.938,.872,.133},{.219,1.747,7.927},wall);
  box({s*4.938,1.759,.133},{.381,.093,7.954},roof);
  for(int j=0;j<6;j++){
   for(int k=0;k<6;k++)leafBranch({s*4.366,.066,-2.841+j*1.16},k*1.04,.667,R(.87,1.733));
  }
  box({s*2.94,.116,-.377},{1.472,.229,3.934},mud);
  for(int j=0;j<10;j++)for(int t:{1,-1})box({s*2.94+t*.796,.135,-2.126+.39*j},{.152,.271,.38},brick.scale(R(.69,1.15)));
  for(int j=0;j<4;j++)for(int t:{-1,1})box({s*2.94-.575+.385*j,.135,-.377+t*1.956},{.378,.27,.15},brick);
  for(int j=0;j<7;j++)for(int t=-1;t<=1;t++){
   V root(s*2.94+t*.477+R(-.044,.044),.228,-1.987+.512*j+R(-.04,.04));
   if(s==1&&t==1){
    pipe(root,root+Y*1.12,.012,cane);
    for(int k=1;k<=4;k++){
     leafBranch(root+Y*(k*.142),k*2.45,.211,.345);
     V q=root+Y*(k*.178)+disk(k*1.275)*.129;
     pipe(root+Y*(k*.178+.1),q+Y*.049,.006,herb);
     tomato(q,.067);
    }
   }else greens(root,R(1.12,1.81),j*2.4+t);
  }
 }
 arbor();
 peppers({1.236,2.751,-2.406});peppers({-1.523,2.751,-2.411});
}
void furniture(){
 for(int s:{1,-1})for(int t:{1,-1}){
  box({s*.694,.35,t*.296+.381},{.097,.7,.097},post);
  box({s*.562,.329,t*.245+.381},{.062,.658,.062},walnut);
 }
 box({0,.617,.381},{1.517,.154,.623},walnut);
 for(int j=0;j<4;j++)soft({0,.714,.381+(j-1.5)*.204},{1.705,.042,.202},.005,M(0xbb7540,WOOD));
 for(int j:{-1,1}){
  V p(j*1.463,0,.337);
  for(int s:{-1,1})for(int t:{-1,1})beam(p+V(.161*s,0,.132*t),p+V(.102*s,.382,.087*t),.05,.047,walnut);
  soft(p+Y*.383,{.388,.041,.314},.014,birch);
 }
 V p(-.627,.735,.39);
 pipe(p,p+Y*.121,.054,ivory,40,.062);
 pipe(p+Y*.121,p+Y*.122,.058,walnut,40);
 ring(p+Y*.122,X,Z,.061,.004,ink,48);
 ring(p+V(-.063,.061,0),X,Y,.039,.007,ivory);
}
void yard(bool full){
 pavings();dwelling();garden();furniture();
 if(full){
  basket({-.128,.735,.432},-.126);
  granny::actor({-.432,0,-.269});
  kids::student(0,{.394,0,-.247},-.482,-.644);
 }
 pot({1.463,.4035,.337});
}
void drive(bool full){
 pavings();
 for(int s:{-1,1}){
  box({s*3.946,1,-1.172},{.238,2,11.743},wall);
  box({s*3.946,2,-1.172},{.442,.124,11.743},roof);
  for(int j=-4;j<5;j++)for(int k=0;k<6;k++)leafBranch({s*3.417,.03,j*1.247},k*1.06,R(.344,.759),R(.77,2.205));
 }
 Frame f=place({0,0,-2.749});dwelling();F=f;
 seed=7801;suv::shell();suv::cabin();suv::hatch(suv::up);
 basket({-.219,suv::floorY,.147},-.126);
 if(full)pot({.244,suv::floorY,.169});
}
}

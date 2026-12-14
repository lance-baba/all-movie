void rail(V a,V b,float h=1.02,float pitch=1.51){
 int n=ceil((b-a).len()/pitch);
 for(int i=0;i<=n;i++){
  V p=mix(a,b,float(i)/n);
  pipe(p,p+Y*h,.027,creamcoat,8);pipe(p,p+Y*.145,.048,ink);
 }
 for(float y:{.34f,.65f,1.f})pipe(a+Y*y*h,b+Y*y*h,y>.9?.034:.019,y>.9?ink:creamcoat,10);
}
void life(V p,float r=.349){
 ring(p,X,Y,r,.067,red,48);
 ring(p,X,Y,r+.1,.012,walnut,48);
 for(int k=0;k<4;k++){
  float u=.66+k*PI*.5;V n(cosf(u),sinf(u),0);
  V a=p+n*r;pipe(a-n.cross(Z)*.068,a+n.cross(Z)*.068,.071,creamcoat,16);
  pipe(a+n*.066,a+n*.113,.009,walnut);
 }
}
void rubber(V p,float r){
 ring(p,X,Y,r,.117,seal,40);
 ring(p+Z*.106,X,Y,r,.011,tread,40);
 for(int s:{1,-1})rope(p+V(.35*s,.82,-.09),p+V(.16*s,r,-.006),Y*(-.079),.024,walnut);
}
// Each rivet crosses a real plate. Test actual fastener seats against the
// mesh after the scene is committed, so a moved cabin cannot silently pass.
struct Fixing{V position,axis;};
vector<Fixing> rivetSeats;
void fasten(V face){
 rivetSeats.push_back({F.pt(face),F.vec(Z)});
 pipe(face-Z*.017,face+Z*.013,.013,ink,8);
}
void hull(){
 box({0,-1.23,-11.37},{10.634,2.39,22.682},green);
 box({0,-1.961,-11.371},{10.71,1.185,22.708},red);
 box({0,-.113,-11.381},{10.788,.22,22.758},ink);
 box({0,-.018,-10.98},{10.618,.036,21.95},tar);
 for(int k=-1;k<=1;k++)box({k*2.58,.001,-9},{.081,.0016,17.9},golden);
 for(int s:{1,-1}){
  V h(4.109*s,0,0);
  box(h+V(0,.68,-11.216),{2.338,1.36,22.42},creamcoat);
  box(h+V(0,.257,-11.216),{2.361,.517,22.448},green);
  box(h+V(0,1.363,-11.216),{2.414,.081,22.46},green);
  box(h+V(0,2.67,-8.639),{2.343,3.928,14.263},creamcoat);
  box(h+V(0,4.728,-9.341),{2.504,.304,15.884},green);
  rail(h+V(1.118*s,4.86,-1.42),h+V(1.118*s,4.86,-17.16));
  rail(h+V(-1.18,4.86,-1.42),h+V(1.18,4.86,-1.42));
  life(h+V(0,5.461,-1.332));
  life(h+V(0,2.526,-1.394));
  rubber(h+V(0,-.628,.164),.389);
  for(int k=0;k<11;k++){
   float z=-1.87-k*1.343;
   box({s*2.891,2.054,z},{.184,4.055,.119},green);
   for(int j=0;j<3;j++){
    V p(2.756*s,.587+j*.217,z);
    pipe(p,p-Z*1.367,.061,j?red:ink,10);
    ring(p,X,Y,.086,.012,alu,14);
   }
   if(k==1||k==7){
    Frame saved=place({s*2.734,2.403,z},Z*s,Y,-X*s);
    life({});F=saved;
   }
   if(k==0||k==3||k==6){
    box({s*2.811,2.4,z-.55},{.32,.62,.55},red);
    for(int j=-2;j<=2;j++)box({s*2.647,2.4+j*.061,z-.55},{.027,.025,.35},ink);
   }
   for(int j=0;j<4;j++){
    V p(5.281*s,1.583+j*.684,z);
    box(p,{.018,.017,1.344},ink);
   }
  }
  for(int j=0;j<7;j++){
   float y=.245+j*.389;
   V p(s*4.052,y,y<.517f?.008f:y<1.36f?-.006f:-1.5075f);
   for(int i=0;i<12;i++)fasten(p+X*(.169*i-.899));
  }
  for(int i=0;i<5;i++){
   V q=h+V((i-2)*.453,3.89,-1.486);
   box(q,{.432,.799,.096},ink);
   box(q+Z*.059,{.374,.679,.038},(i==0||i==2)?M(V(1.11,.51,.162),LIGHT):i==3?ink:M(V(.59,.21,.059),LIGHT));
   for(int j:{-1,1})box(q+V(0,.11*j,.081),{.383,.017,.012},ink);
  }
  for(int i=0;i<9;i++){
   V q=h+V(1.157*s,3.253,-2.396-i*1.479);
   box(q,{.097,1.362,1.165},green);
   box(q+X*s*.07,{.061,1.169,1.06},i==0||i==1||i==4||i==6||i==7?M(0x192938,MIRROR):M(V(1.03,.473,.184)*R(.42,2.1),LIGHT));
   box(q+X*s*.106,{.047,1.17,.053},ink);
   box(q+X*s*.115+Y*.218,{.027,.046,1.123},ink);
   pipe({5.315*s,.142,q.z+.69},{5.315*s,4.81,q.z+.69},.054,ink);
   if(i%2==0){
    Frame old=place({s*5.539,-.558,q.z},-Z*s,Y,X*s);
    rubber({},.44);F=old;
   }
   pipe({s*5.291,1.913,q.z},{s*5.362,1.913,q.z},.223,ink,22);
   pipe({s*5.362,1.913,q.z},{s*5.38,1.913,q.z},.171,i==1?warm:seal,22);
  }
  for(int i=0;i<3;i++)pipe({s*(3.081+i*.121),1.371,-1.421},{s*(3.081+i*.121),4.633,-1.421},.038,i?green:red);
  box({s*2.841,1.48,-1.213},{.151,3.02,.194},golden);
  for(int i=0;i<8;i++)box3({s*2.84,.191+.34*i,-1.109},X*.154+Y*.12,Y*.172,Z*.015,ink);
  pipe({s*2.846,3.11,-1.211},{s*2.846,4.4,-1.211},.079,alu);
  box({s*2.84,4.31,-1.244},{.441,.665,.38},green);
  rope({s*2.84,4.491,-1.055},{s*2.789,.063,1.125},-Z*.126,.032,iron);
  pipe({s*4.731,4.802,-1.761},{s*4.731,8.571,-1.761},.064,ink);
  V light(s*4.726,8.55,-1.761);
  oval(light,V(.11),s<0?alarmRed:M(V(.16,7.4,3.58),LIGHT),14);
  pipe(light-Y*.4,light-Y*.106,.156,green,16);
  for(int j=0;j<3;j++)rope(light-Y*(.34+.39*j),V(0,10-j*.743,-3),Y*(-.327-j*.087),.013,seal);
  pipe({s*4.19,4.864,-9.631},{s*4.19,8.633,-10.431},.622,red,36,.493);
  pipe({s*4.19,8.11,-10.328},{s*4.19,8.86,-10.492},.531,ink,36,.491);
  V hatch(s*4.812,2.396,-1.446);
  box(hatch,{.646,1.932,.156},green);
  box(hatch+Z*.092,{.521,1.789,.061},creamcoat);
  pipe(hatch+V(0,.425,.111),hatch+V(0,.425,.164),.177,ink,26);
  ring(hatch+V(0,.425,.164),X,Y,.165,.018,alu,28);
  for(float u:{-.674f,.071f,.764f})box(hatch+V(.242*s,u,.123),{.137,.051,.051},ink);
  for(int j:{-1,1})pipe(hatch+V(-.241*s,.082*j,.143),hatch+V(-.241*s,.082*j,.181),.017,iron);
  pipe(hatch+V(-.241*s,.082,.181),hatch+V(-.241*s,-.082,.181),.017,iron);
  // Painted external scuppers, rail stanchions and a capstan on the aft deck.
  V aft(s*4.28,1.398,-.659);
  pipe(aft,aft+Y*.319,.163,ink,28);
  pipe(aft+Y*.279,aft+Y*.332,.219,alu,32);
  for(int i=-1;i<=1;i++)ring(aft+Y*(.181+i*.033),X,Z,.17,.022,walnut,30);
  for(int k=0;k<4;k++){
   V q(s*5.311,4.883,-3.726-k*3.57);
   pipe(q,q+Y*1.307,.038,green);pipe(q+Y*1.307,q+Y*1.307+X*(s*.287),.034,green);
   fixture(q+Y*1.2+X*(s*.287),V(1.791,.724,.216),.129);
  }
  for(int j=0;j<3;j++){
   V v(s*5.301,1.349,-1.921-j*.116);
   pipe(v,v+Y*3.296,.047,j==0?red:green);
   for(int k=0;k<6;k++)ring(v+Y*(.233+.467*k),X,Z,.052,.011,ink,10);
  }
  fixture({s*3.74,4.386,-1.107},{5.4,2.39,.824});
 }
 for(int k=0;k<8;k++){
  for(int i=-1;i<=1;i+=2)pipe({i*(1.833+k*.077),4.119,-1.489},{i*(1.833+k*.077),4.119,-13.477},.044,k%2?red:ink,8);
 }
 box({0,4.793,-8.93},{7.89,.501,15.1},green);
 box({0,5.496,-4.612},{8.095,1.074,5.9},creamcoat);
 box({0,5.65,-1.581},{6.37,1.17,.178},ink);
 label(19,{0,5.659,-1.485},5.631,.852,M(V(.67,.586,.412)));
 for(int i:{-1,0,1}){
  V p(i*2.25,6.194,-1.031);
  pipe(p,p-Z*.718,.031,metal);
  fixture(p-Y*.049,V(.949,.652,.332),.139);
 }
 for(int s:{-1,1}){
  box({s*3.929,6.771,-4.051},{.236,1.661,4.152},green);
  for(int i=0;i<3;i++)box({s*4.062,6.844,-2.764-i*1.294},{.131,1.222,1.109},i?ink:M(V(.573,.281,.118),LIGHT));
 }
 for(int i=-5;i<=5;i++){
  V p(.704*i,6.826,-2.043);
  box3(p,X*.703,Y*1.424+Z*.234,Z*.134,green);
  box3(p+Z*.077,X*.596,Y*1.22+Z*.201,Z*.069,i==2||i==-4||i==5||i==-5||i==3?M(0x43565e,MIRROR):M(V(.59,.268,.092)*R(.45,2.25),LIGHT));
  V w=p+Z*.123;
  for(int j:{-1,1})box3(w+V(j*.294,0,0),X*.037,Y*1.301+Z*.216,Z*.056,ink);
  if(i==-3||i==1||i==4){
   for(int k=0;k<10;k++)box3(w+V(0,.593-.05*k,.113-.0085*k),X*.591,Y*.022+Z*.006,Z*.012,green);
  }
  if(i==0||i==-2){
   box(w+V(0,-.41,-.018),{.517,.163,.133},ink);
   pipe(w+V(-.073,-.379,0),w+V(-.073,-.024,.069),.015,ink);
  }
  pipe(p+V(-.225,-.65,.018),p+V(.156,.249,.171),.013,seal);
  pipe(p+V(.091,-.433,.065),p+V(.182,.416,.208),.016,seal);
 }
 box({0,7.659,-4.124},{8.623,.298,4.914},creamcoat);
 box({0,7.77,-4.124},{8.7,.119,4.947},green);
 rail({-4.08,7.818,-1.93},{4.08,7.818,-1.93},.685);
 pipe({0,7.738,-3},{0,11.723,-3},.137,creamcoat,18,.062);
 for(int i=0;i<3;i++){
  float y=8.45+i*1.049,x=2.61-.561*i;
  pipe({-x,y,-3},{x,y,-3},.047,creamcoat);
  for(int s:{-1,1}){
   pipe({s*x,y,-3},{s*x,y+.566,-3},.025,metal);
   pipe({s*x*.77,y,-3},{0,y-.512,-3},.029,metal);
  }
 }
 pipe({0,11.277,-3},{0,11.791,-3},.099,warm,16);
 for(int i=0;i<6;i++){
  box({0,4.302,-2.342-i*2.139},{6.03,.46,.178},creamcoat);
  box({0,4.07,-2.216-i*2.139},{1.651,.077,.217},coolWhite);
  if(i%2==0)lamp({0,3.91,-2.2-i*2.139},{1.7,3.4,4.1},-Y,-.11,.271);
 }
 box3({0,.062,.579},X*5.62,Y*.109,Z*1.19+Y*.123,ink);
 for(int i=-15;i<=15;i++)box3({i*.175,.124,.572},X*.041,Y*.034,Z*1.18+Y*.125,alu);
}
void shipyard(){
 rig[0]={{14.817,1.821,26.497},{-.1,4.949,-3.74},49.1,.035,1.001};
 rig[1]={{-6.26,2.04,16.233},{.13,3.536,-2.913},54,.018,1};
 hull();sea(-1.412);
 box({-41,-1.08,-23},{28,1.12,5.031},grainy);
 for(int i=0;i<25;i++){
  float x=R(-54,-29);
  box({x,-1.379,-23},{R(.39,1.163),R(.67,4.13),2.443},ink);
  V post(x,R(.61,2.72),-21.2);
  pipe({x,-.58,-21.2},post,.069,ink);
  oval(post,V(.063),i%3?warm:alarmRed,9);
 }
}

void wheel(V p,float r){
 pipe(p-Z*.39,p+Z*.035,.041,nickel,20);
 // Swept cast rim with a flattened grip and scalloped inside.
 auto rim=[&](float t,float u){
  V a=X*cos(t)+Y*sin(t);
  return p+a*(r+cosf(u)*.035f-.009f*powf(sat(-cosf(u)),3)*sin(19*t))+Z*(.029f*sinf(u));
 };
 for(int i=0;i<160;i++)for(int j=0;j<16;j++){
  float t=TAU*i/160,u=TAU*j/16;
  quad(rim(t,u),rim(t+TAU/160,u),rim(t+TAU/160,u+TAU/16),rim(t,u+TAU/16),oxide);
 }
 for(int i=0;i<5;i++){
  float b=i*TAU/5+.41;
  auto point=[&](float t){
   float a=b+.18f*sinf(t*PI);
   return p+(X*cos(a)+Y*sin(a))*(.047f+t*.338f)-Z*(.044f*(1-t));
  };
  for(int j=0;j<21;j++){
   float t=j/21.f;
   pipe(point(t),point(t+1/21.f),.022f+.013f*powf(2*t-1,2),oxide,14);
  }
 }
 for(int j=0;j<12;j++)pipe(p-Z*(.14+j*.017),p-Z*(.15+j*.017),.048,nickel,20);
 pipe(p-Z*.082,p+Z*.041,.077,oxide,32,.062);
 pipe(p+Z*.041,p+Z*.054,.054,rust,32);
 pipe(p+Z*.054,p+Z*.085,.039,nickel,6);
 pipe(p+Z*.085,p+Z*.087,.021,rust,24);
}
void dial(V p){
 pipe(p,p-Y*.46,.022,brass,20);
 for(float y:{.23f,.325f,.401f})pipe(p-Y*y,p-Y*(y+.046),.039,brass,6);
 pipe(p-Z*.083,p+Z*.024,.193,iron,72);
 pipe(p+Z*.024,p+Z*.03,.172,M(0xe6dcc0),72);
 ring(p+Z*.033,X,Y,.182,.011,nickel,84);
 ring(p+Z*.034,X,Y,.167,.006,coal,84);
 p=p+Z*.034;
 int digit[]={0,1,57,6,11,16,17,18,20};
 for(int i=0;i<=80;i++){
  float t=(1.25f-1.5f*i/80)*PI;
  V v=X*cosf(t)+Y*sinf(t);
  float w=i%5?.0019:.0038;
  beam(p+v*.154,p+v*(i%10==0?.125f:i%5?.145f:.137f),w,w,i<65?coal:oxide);
  if(i%10==0)label(digit[i/10],p+v*.103+Z*.003,i==0?.011:.029,.015,coal);
  if(i>=65)pipe(p+v*.158,p+V(cos(t-.0589),sin(t-.0589),0)*.158,.0037,oxide,6);
 }
 V n(-.59,.807,0),v=Z.cross(n);
 tri(p+v*.006+Z*.008,p-v*.006+Z*.008,p+n*.144+Z*.008,coal);
 pipe(p+Z*.008,p-n*.039+Z*.008,.008,coal,12);
 pipe(p,p+Z*.014,.016,coal,20);pipe(p+Z*.014,p+Z*.016,.009,brass,18);
 for(int side:{-1,1})pipe(p+X*(side*.048),p+X*(side*.048)+Z*.004,.004,nickel,10);
 label(24,p+V(0,-.065,.003),.074,.027,coal);
}
void machine(V p,int j){
 Frame f=place(p);
 box({0,.17,0},{1.88,.34,2.21},M(0x807464,OLD));
 for(float s:{-.57f,.57f})box({s,.391,0},{.23,.12,2.07},rust);
 pipe({0,.98,-1},{0,.98,.38},.563,jade,56);
 for(int i=0;i<34;i++){
  V n=disk(i*TAU/34);n={n.x,n.z,0};
  box3(V(0,.98,-.235)+n*.583,n*.087,n.cross(Z)*.018,Z*1.01,jade);}
 flange({0,.98,.321},Z,.657,jade);
 pipe({0,.98,.47},{0,.98,.886},.56,jade,44,.27);
 pipe({0,.98,.83},{0,.98,1.25},.26,jade,32);
 flange({0,.98,1.14},Z,.386,rust);
 if(j!=1)wheel({0,.98,1.374},.398);
 else pipe({0,.98,1.23},{0,.98,1.41},.063,rust,10);
 pipe({0,1.16,0},{0,5.68,0},.32,jade,48);
 for(float y:{1.68f,2.34f,4.4f,5.33f})flange({0,y,0},Y,.44,jade);
 for(float y:{2.65f,3.28f})pipe({0,y,0},{0,y+.071f,0},.324,ochre,48);
 box({0,2.984,.334},{.477,.364,.034},iron);
 label(j==0?19:j==1?25:29,{0,2.993,.354},.293,.226,stone);
 pipe({0,1.46,.12},{0,1.46,.733},.04,brass,16);
 dial({0,1.91,.674});
 cable({.48,1.03,.12},{1.35,.96,.07},{.49,.01,1.82},{1.38,.04,2},.032,coal);
 if(!j){
   // Isolation tag hung from the wheel and two winding cords.
   V u(.981,.194,0),v(-.194,.981,0);
   Frame s=place({-.245,.636,1.431},u,v,Z);
   box({},{.243,.321,.006},M(0xe6ca89,FABRIC));
   box({0,.046,.005},{.234,.083,.006},oxide);
   label(58,{0,.047,.009},.192,.049,cream);
   for(int l=0;l<5;l++)panel({0,-.029-l*.023,.004},X*.19,Y*.003,iron);
   pipe({0,.125,0},{0,.125,.011},.012,brass,14);
   for(int side:{-1,1})cable({0,.125,.011},{.128*side,.274,.054},{-.14,.377,-.078},{0,.125,-.012},.004,rust);
   F=s;
   pipe({-.066,1.59,.702},{.077,1.59,.702},.035,brass,8);
   cable({-.071,1.59,.702},{-.51,1.59,.811},{-.84,1.59,.107},{-.83,1.56,-.6},.013,brass);
   for(int k=0;k<8;k++){
    float x=.674-.192*k;
    box({x,.259,1.116},{.191,.136,.019},k%2?ochre:iron);
   }
  }
  for(float s:{-.83f,.83f}){
  pipe({s,0,-.6},{s,4.7,-.6},.069,rust,20);
  for(int k=0;k<4;k++)flange({s,.36f+k*1.3f,-.6},Y,.106,rust);}
 F=f;
}
void factory(){
 eye={-.38,1.29,5.68};target={-.72,1.9,-1.46};fov=83;shift=.03;
 exposure=1.01;sun=V(-1,.553,.216).unit();
 M wall(0x938f7e,OLD),wainscot(0x36605c,OLD);
 box({0,-.122,0},{12,.23,22},M(0x69675b,DECK));
 for(int i=-5;i<=4;i++)for(int k=-7;k<=6;k++)
 box({i*1.2f+.6f,-.043f,k*1.5f},{1.195,.084,1.493},M(0x686461,DECK));
 for(int s:{-1,1}){
  box({0,4,s*8.f},{12,8,.35},wall);
  box({0,1.35,s*7.81f},{12,2.71,.07},wainscot);}
 box({6,4,0},{.35,8,16},wall);
 box({-6,.78,0},{.35,1.56,16},wall);
 box({-6,7.42,0},{.35,1.25,16},wall);
 box({0,8,0},{12,.38,16},wall);
 for(int i=0;i<6;i++){
  float z=-7.7+i*3.09;
  for(int s:{-1,1}){
   box({s*5.822f,4,z},{.69,8,.475},wall);
   box({s*5.76f,1.34,z},{.827,2.68,.524},wainscot);
   beam({s*5.74f,5.7,z},{s*3.44f,7.28,z},.212,.28,rust);}
  for(float y:{6.88f,7.68f})box({0,y,z},{12,.131,.19},iron);
  for(int j=0;j<15;j++)beam({-6.f+j*.8f,j%2?6.88:7.68,z},{-5.2f+j*.8f,j%2?7.68:6.88,z},.092,.081,rust);
  if(i<5){
   for(int j=0;j<6;j++)box({-6,4.18,z+.58f*j+.11f},{.146,5.48,.052},iron);
   for(int j=0;j<10;j++)box({-6,1.58f+.58f*j,z+1.55f},{.15,.042,3.09},iron);
   box({-5.85,1.51,z+1.5},{.81,.166,3.1},wall);
   if(i==0)tree({-9,0,z},6.7,0x877443,false);
  }
 }
 for(int i=0;i<3;i++){
  machine({1.68f+i*.26f,0,.79f-i*3.55f},i);
  for(float y:{2.1f,4.8f,5.7f}){pipe({-5.9,y+i*.26,-7.34},{5.92,y+i*.26,-7.34},.113,rust,20);}
 }
 for(int j=0;j<7;j++){
  float x=1.75+j*.61;
  pipe({x,5.94,-8},{x,5.94,8},.255,j%2?rust:jade,28);
  for(int i=-3;i<4;i++)flange({x,5.94,2.f*i},Z,.289,rust);}
 for(int i=0;i<4;i++){
  float y=4.84+i*.26;
  pipe({-5.27,y,-8},{-5.27,y,8},.1,rust,20);}
 for(int i=0;i<8;i++){
  float z=R(-7,6);
  cable({-5.58,6.67,z},{-4,4.66f+R(),z+.26},{-2,4.74f+R(),z+.5},{4,6.37,z},R(.008,.022),coal);}
 for(float z:{-4.f,2.78f}){
  box({0,5.44,z},{10.7,.371,.359},ochre);
  for(int j=0;j<23;j++)box({-4.91f+j*.44f,5.44,z+.186},{.066,.34,.029},rust);}
 box({-1.27,4.21,-7.49},{4.1,.91,.26},M(0x1e3637,ENAMEL));
 label(21,{-1.27,4.21,-7.34},3.43,.548,stone);
 for(int j=0;j<3;j++){
  V p(-3.86+j*1.03,1.42,-6.84);
  box(p,{1,2.84,1.18},M(0x645e46,OLD));
  if(j==1){
   box(p+Z*.602,{.94,2.69,.018},coal);
   for(int m=0;m<4;m++){
    float y=.92f-.479f*m;
    box(p+V(0,y,.659),{.793,.19,.093},iron);
    for(int l=0;l<7;l++){
     V a=p+V((l-3)*.102,y,.729);
     box(a,{.087,.144,.066},stone);
     box(a+V(0,-.017,.049),{.058,.054,.024},coal);
     cable(a,a-Y*.25+Z*.206,p+V(.407,y-.056,.898),p+V(.414,y-.257,.668),.009,l%3?rust:brass);
    }
   }
   Frame back=place(p+V(.462,0,.61),V(-.41,0,-.912),Y,V(.912,0,-.41));
   box({-.455,0,0},{.91,2.71,.042},jade);
   box({-.47,.37,-.024},{.48,.698,.01},stone);
   for(int i=0;i<20;i++)box({-.46,.65-i*.03,-.031},{.4,.007,.002},coal);
   F=back;
   continue;
  }
  box(p+Z*.603,{.934,2.68,.037},jade);
  for(int k=0;k<11;k++)box(p+V(0,-.49-k*.05,.63),{.66,.02,.025},iron);
  for(float x:{-.27f,0.f,.27f})box(p+V(x,.76,.645),{.184,.166,.064},stone);
  label(22,p+V(0,.13,.642),.66,.15,cream);}
 for(int i=0;i<9;i++){
  V p(-4.89,0,6-i*1.59);
  pipe(p,p+Y*1.1,.04,ochre);if(i<8)for(float y:{.49f,1.1f})pipe(p+Y*y,p+Y*y-Z*1.59,.037,ochre);}
 // Drain edge, broken grates, extra switch cabinet trunking
 for(int j=0;j<12;j++){
  V p(-2.506,.001,-7.12+j*.967);
  box(p,{.331,.008,.96},coal);
  for(int k=0;k<23;k++)if(j!=8||k%4)box(p+Z*(k*.041-.455),{.329,.009,.019},rust);
 }
 for(int j=0;j<5;j++){
  V p(-3.99+.283*j,2.846,-6.871);
  pipe(p,p+Y*.52,.041,iron,16);
  cable(p+Y*.52,p+Y*1.48,p+V(.032,1.59,-.64),p+V(.032,2.87,-.52),.038,coal);
 }
 for(int k=0;k<6;k++){
  V a(-3.84,.016,k*.323-1.11);
  cable(a,a+V(1.21,.023,-.573),a+V(1.59,.004,.55),a+V(.164,.018,1.61),.017,coal);
 }
 for(int i=0;i<86;i++){
  V p(R(-4.1,-2.84),.008,R(-4.2,3.99));float rot=R(0,6.28);
  box3(p,disk(rot)*R(.088,.41),Y*R(.006,.033),disk(rot+1.57)*R(.03,.112),i%2?oak:rust);
 }
 for(int j=0;j<4;j++){
  V p(-5.22,1.62,j*2.75-5.6);
  for(int k=0;k<12;k++)spray(p+X*R(-.45,-.29)+Z*R(-.65,.61),R(.12,.4),0x77862f,25);
 }
 for(int i=0;i<860;i++){
  float x=R(-5.66,5.54),z=R(-7.5,6);
  if(x>-4&&x<.6&&R()<.8)continue;
  float r=R(.013,.112);
  oval({x,.002,z},{r,r*.38f,r*1.31f},R()<.4?rust:wall,6,.53);}
 for(int i=0;i<5;i++){
  cable({.9,.036+i*.019,2.07},{-4.f-i*.21,.037,2.59},{-1.1,.03,3.13f+i*.18},{.51,.034,6.16},.021,coal);}
 for(int j=0;j<2;j++){
  V a(-4.71f+j*.46f,.287,-7.77);
  pipe(a,a+Z*15,.195,rust,32);
  for(int i=0;i<7;i++)flange(a+Z*(2.24f*i),Z,.259,iron);}

 // A service hoist riding on the rear cross beam. Separate return and load chains.
 Frame saved=place({-3.95,5.43,-3.78});
 box({0,-.09,0},{.58,.29,.071},rust);
 for(int i:{-1,1}){
  pipe({i*.19f,0,-.05},{i*.19f,0,.062},.107,iron,24);
  pipe({i*.19f,0,.062},{i*.19f,0,.085},.045,nickel,6);
  beam({i*.182f,-.121,0},{i*.081f,-.41,.05},.074,.046,rust);
 }
 V h(0,-.54,.052);
 pipe(h-Z*.141,h+Z*.135,.242,ochre,44);
 pipe(h+Z*.135,h+Z*.144,.183,iron,40);
 pipe(h+Z*.144,h+Z*.15,.132,ochre,40);
 for(int j=0;j<6;j++){
  V a=h+X*(.192*cos(j*TAU/6))+Y*(.192*sin(j*TAU/6));
  pipe(a+Z*.136,a+Z*.16,.014,nickel,6);
 }
 for(int i:{-1,1}){
  for(int j=0;j<46;j++){
   V a=h+Y*(-.12f-j*.049f)+X*(i*(.158f-j*.0019f));
   V n=j%2?X:Z;
   V prev=a+n*.021;
   for(int b=1;b<=12;b++){
    V q=a+n*(.021*cos(b*TAU/12))+Y*(.037*sin(b*TAU/12));
    pipe(prev,q,.0065,iron,6);prev=q;
   }
  }
 }
 V a=h-Y*2.384;
 pipe(a-Z*.052,a+Z*.052,.113,ochre,24);
 pipe(a+Z*.052,a+Z*.078,.038,rust,6);
 pipe(a-Y*.064,a-Y*.186,.04,iron,14);
 cable(a-Y*.177,a+V(-.254,-.23,0),a+V(.059,-.512,0),a+V(.097,-.249,0),.032,rust);
 F=saved;
}

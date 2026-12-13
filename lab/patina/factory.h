void wheel(V p,float r){
 pipe(p-Z*.39,p+Z*.035,.041,nickel,20);
 ring(p,X,Y,r,.029,oxide,60);
 for(int i=0;i<5;i++){
  V v=X*cosf(i*TAU/5+.41)+Y*sinf(i*TAU/5+.41);
  pipe(p,p+v*r,.021,oxide,12);
 }
 pipe(p-Z*.047,p+Z*.055,.072,oxide,20);pipe(p+Z*.055,p+Z*.083,.034,nickel,6);
}
void dial(V p){
 pipe(p,p-Y*.46,.024,brass,16);
 pipe(p-Z*.083,p+Z*.025,.193,iron,44);
 pipe(p+Z*.025,p+Z*.03,.172,stone,48);
 ring(p+Z*.039,X,Y,.177,.013,nickel);
 p=p+Z*.034;
 for(int i=0;i<=40;i++){
  float t=(i/40.f*1.48f-.24f)*PI;
  V v=X*cosf(t)+Y*sinf(t);beam(p+v*.156,p+v*(i%5?.143:.123),.004,.004,coal);
 }
 pipe(p,p+V(-.085,.09,.003),.006,coal);pipe(p,p+Z*.01,.016,coal);
 for(int i=0;i<6;i++){
   float angle=PI*(1.22f-i*.29f);
   label(i%2?29:25,p+V(cos(angle)*.109,sin(angle)*.109,.001),.026,.014,iron);
 }
 label(24,p+V(0,-.07,.002),.099,.034,coal);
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
}

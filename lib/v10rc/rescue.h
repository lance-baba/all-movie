void rupture(V p,float width,float depth,float pitch,float bank){
 V x=V(cosf(bank),sinf(bank),0),y=Z.cross(x)*cosf(pitch)+Z*sinf(pitch);
 Frame old=place(p,x,y,x.cross(y));
 float h=.32;
 int n=ceil(width*57);
 V l,low;
 for(int i=0;i<=n;i++){
  float a=(i/(float)n-.5)*width;
  float b=.61*(fb(a*1.78,8)-.5)+.037*R(-1,1);
  V u(a,R(-.0007,.0005),b),v(a,-h+R(-.046,.046),b+R(-.072,.072));
  if(i){
   V prev=l;
   for(int j=1;j<=11;j++){
    float t=j/11.f;
    V r=mix(u,v,t)+Z*(R(-.033,.033)+.021*noise(u*42+Y*t));
    V s=mix(l,low,t)+Z*(R(-.023,.023));
    quad(prev,mix(u,v,t-1/11.f),r,s,core);
    prev=s;
   }
   quad(l,u,{a,0,-depth},{l.x,0,-depth},cement);
   quad(low,v,{a,-h,-depth},{l.x,-h,-depth},cement);
  }
  if(i==0||i==n)quad(u,v,{a,-h,-depth},{a,0,-depth},core);
  if(i%13==3){
   V start=u-Y*.16-Z*.14,end=start+V(R(-.24,.34),R(-.51,.46),R(.41,1.2));
   rebar(start,end,.015,false);
   if(i%3==0)rope(end,end+V(.11,-.34,.3),X*.07,.015,bar,6);
  }
  if(i%4==0)spall(u-Z*.08,R(.018,.071),core,8);
  l=u;low=v;
 }
 F=old;
}
void helmet(V p){
 Frame f=place(p,disk(-.21),Y,disk(-.21).cross(Y));
 M shell(0xeb4615,YELLOW),band(0xfbc850,YELLOW);
 V a[2][128];
 for(int j=0;j<=48;j++){
  float t=j/48.f;
  for(int k=0;k<128;k++){
   float u=k*TAU/128,r=powf(max(0.f,1-powf(t,2.55)),.48f);
   float ridge=remap(.94,.998,abs(sin(u)));
   a[j%2][k]=V(.151*cosf(u)*r,.181*t+.007*ridge*r*t*3+.014,.179*sinf(u)*r);
   if(j){
    int i=(k+127)%128;
    if(k)quad(a[j%2][i],a[j%2][k],a[1-j%2][k],a[1-j%2][i],j>10&&j<15?band:shell);
   }
  }
  if(j)quad(a[j%2][127],a[j%2][0],a[1-j%2][0],a[1-j%2][127],shell);
 }
 V prev,outer;
 for(int k=0;k<=128;k++){
  float u=k*TAU/128;
  V v(.149*cosf(u),.022,.178*sinf(u)),w=v*V(1.123,0,1.07+.27*powf(sat(sinf(u)),5));
  if(k){
   quad(prev,v,w,outer,shell);pipe(w,outer,.004,coal,6,.004,false);
  }
  prev=v;outer=w;
 }
 for(int s:{-1,1}){
  box({s*.151,.044,0},{.009,.04,.066},coal);
  for(int j=-2;j<=2;j++)oval({s*.131,.109,j*.017f},{.003,.005,.006},coal,10);
 }
 // Webbing, strap loops and front lamp fixed to the hard shell.
 for(int i=0;i<72;i++){
  float u=TAU*i/72,v=TAU*(i+1)/72;
  V a(cosf(u)*.145,.084,sinf(u)*.171),b(cosf(v)*.145,.084,sinf(v)*.171);
  quad(a-Y*.014,b-Y*.014,b+Y*.014,a+Y*.014,coal);
 }
 box({0,.093,.172},{.117,.074,.047},coal);
 for(int s:{-1,1})box({s*.038f,.092,.193},{.016,.058,.011},metal);
 pipe({0,.093,.175},{0,.093,.209},.037,iron,36);
 pipe({0,.093,.209},{0,.093,.216},.031,chrome,36);
 pipe({0,.093,.216},{0,.093,.217},.027,M(0x737f79,MIRROR),36);
 ring({0,.093,.218},X,Y,.019,.0017,metal);oval({0,.093,.219},{.009,.009,.002},M(0xdbc591,PAINT),16);
 for(int i:{-1,1})for(int j:{-1,1})pipe({.046f*i,.093f+.029f*j,.194},{.046f*i,.093f+.029f*j,.198},.003,chrome);
 rope({.151,.042,0},{.29,-.002,-.08},V(.083,-.02,.089),.008,coal);
 F=f;
}
void rescue(){
 stepSize=.31;sun=V(.095,.309,-1).unit();
 rig[0]={{-.47,1.003,2.079},{.15,.867,.48},69,.011,1.03};
 rig[1]={{.93,1.14,3.67},{.06,.91,-.3},63,.010,.94};
 box({0,-.16,-5},{70,.32,50},M(0x52473e,CEMENT));
 skyline(-11,-15,8,6,1.26);skyline(11,-13,6,5,-.94);
 skyline(-9,-25,7,4,.32);skyline(5,-33,9,5,.07);
 pole({-4,0,-7},9,.52);
 truck({1.56,0,-8.7},.65);
 towerLamp({-.84,0,-4.4},1.65);
 for(int j=0;j<5;j++){
  float a=R(-.65,-.21);
  rupture({-4.63f,.61f+j*1.07f,-j*.39f},6.72,6,.22,a);
 }
 for(int j=0;j<4;j++)rupture({6.47f,.99f+j*1.16f,-1.36f*j},5.48,6,.14,.38);
 for(int i=0;i<620;i++){
  float x=R(-5,5),z=R(-5,2.6),s=R(.04,.53);
  if(x< -1.15||x>2.02)spall({x,0,z},V(s,s*R(.32,1.12),s*1.33),R()<.32?brick:core,14);
 }
 skyline(14,-26,11,6,-.35);skyline(31,-12,10,6,-.86);
 for(int s:{-1,1})for(int i=0;i<210;i++){float x=R(4.8,7.2),z=R(-7,0);spall({x*s,0,z},{.62f,R(.24,.82),.91f},R()<.4?brick:core,16);}
 clasts(2.8,-5,3,1500,.25);
 rupture({.02,.532,1.54},2.94,2.88,0,0);
 box({.02,.104,.25},{2.73,.227,2.37},core);
 for(int i=0;i<1300;i++){
  float x=R(-1.34,1.33),z=R(-1.15,1.39);
  float size=.002+powf(R(),4)*(.023+remap(.37,1.3,abs(x))*.15);
  if(hypotf(x-.031,z-.67)>.24)spall({x,.534,z},V(size,size*R(.1,.62),size*1.3),R()<.24?brick:core, size>.04?18:6);
 }
 helmet({.031,.533,.67});
 lamp({-1.36,1.35,1.77},{2.18,1.72,1.22},{1,-.63,-1},.65,.135);
 for(int i=0;i<470;i++){V u(R(.73,1.48),.534,R(-1.07,1.36));spall(u,V(.13,R(.028,.103),.098)*R(.05,1.1),i%6?core:brick,20);}
 for(int i=0;i<18;i++){
   V a(R(-1.26,1.28),.534,R(-.8,1.31));
   for(int j=0;j<64;j++){
    V b=a+V(R(-.013,.03),0,R(-.036,-.005));
    if(b.x>1.4||b.z< -1.24)break;
    beam(a,b,R(.001,.004),.001,coal);a=b;
   }
 }
 for(int i=0;i<4;i++)rebar({-1.31,.57f+i*.035f,1.42},{-.62f+i*.095f,.54f,.87f-i*.089f},.012,true);
 rope({-1.48,.62,1.51},{-.35,.538,-1},X*.33,.015,coal,26);
 for(int j=0;j<1250;j++){float x=R(-1.37,1.35),z=R(-1.03,1.37);if(hypotf(x-.03,z-.67)<.22||noise(V(x,0,z)*6)<.44)continue;float r=R(.001,.013);spall({x,.534,z},V(r,r*.53,r*.71),R()<.24?brick:core,6);}
 rupture({-.2,3.04,1.12},5,3.3,.11,.24);
 for(int i=0;i<7;i++){
  V a(R(-2,2),2.93,1.02);
  rope(a,{a.x+.71f,R(1.48,2.5),R(-.5,.5)},V(.18,-.36,.13),.007,coal,18);
 }
}

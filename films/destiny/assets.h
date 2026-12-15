const M hull(0xc1c2b3,PAINT),gun(0x2a333c,METAL),amber(0xa04320,PAINT),lit(V(4,1.65,.39),LIGHT),ion(V(.3,3,8),LIGHT),bronze(0xb59860,METAL);
void engine(float a,bool litUp){
 auto bak=place(X*a);
 pipe(-Z*.9,Z*.78,.43,chrome,48);
 pipe(Z*.71,Z*1.47,.28,gun,44,.51);
 for(int i=0;i<31;i++){
  float z=i*.046;
  ring(Z*z,X,Y,z<.74?.439:.28+.3*(z-.71),.011,i%5==0?bronze:iron,22);
 }
 for(int i=0;i<11;i++){
  V p=X*cosf(i*.571)+Y*sinf(i*.571);
  pipe(p*.414-Z*.82,p*.44+Z*.58,.039,i%3?iron:brass,10);
 }
 pipe(Z*1.468,Z*1.48,.442,litUp?ion:gun,40);
}
void craft(bool both){
 pipe(-Z*2.5,Z*.49,.75,hull,36,.69);
 pipe(-Z*2.498,-Z*3.3,.749,chrome,36,.38);
 for(int k=0;k<24;k++){
  float z=-2.47+.124*k;
  ring(Z*z,X,Y,.75-.0026*k,k%6?.011:.045,k%6?iron:amber,32);
 }
 for(int j:{-1,1}){
  box(V(j*.88,0,-.41),{.7,.32,1.4},gun);
  for(int i=0;i<8;i++){
   box({.68f*j,.12f,-2.6f+i*.22f},{.132,.28,.16},i<3?ion:iron);
   box({j*1.14f,0,-1.07f+.185f*i},{.63,.47,.066},i%2?hull:chrome);
  }
  if(j<0||both)engine(j*1.44,true);
  pipe(Y*.51+X*(.52*j),Y*1.38+X*(1.44*j),.03,chrome);
  box({1.91f*j,1.36,-.48},{1.75,.044,1.58},gun);
  for(int k=0;k<8;k++)box({1.91f*j,1.4f,-1.21f+.2f*k},{1.75,.025,.015},chrome);
 }
 for(int i=0;i<12;i++){
  float x=R(-.46,.46);pipe({x,.53,-1},{x,R(1,1.87),-1.2},.012,chrome);
 }
}
void rock(bool scar){
 const int m=450;
 vector<V> prev(m+1),cur(m+1);
 for(int y=0;y<=m/2;y++){
  float a=y*TAU/m-PI/2;
  for(int x=0;x<=m;x++){
   V n=disk(x*TAU/m)*cosf(a)+Y*sinf(a);
   float r=fb(n.x*3+n.z*1.74,n.y*3.5+.76*n.z,7);
   float h=.71+.51*r+.044*fb(n.z*73,n.x*61,5);
   float z=(n-V(-.205,.22,.954)).len();
   if(scar)h+=.078*expf(-sq((z-.297)*23))-.19*smooth(sat((.31-z)*11));
   cur[x]=n*V(1.12,.814,.929)*h;
   if(x&&y){
    float g=R(.78,1.1)*(.33+.94*r);
    if(scar)g*=.57+.62*smooth(sat(z*3.7));
    quad(prev[x-1],prev[x],cur[x],cur[x-1],M(V(.44,.395,.35)*g,ROCK));
   }
  }
  prev.swap(cur);
 }
}
void freighter(){
 M rust(0x713728,WOOD);
 for(int s:{-1,1}){
  for(int i=0;i<13;i++){
   float w=2.56-.007*i;
   V a(-9.4+i*1.6,0,0);
   if(i>10)w-=(i-10)*.48;
   auto off=place(a);
   float taper=i>9?.48:0;
   for(int k=0;k<6;k++){
    float yy= k*.63-.34;
    V o(-.8,yy,s*w),v(1.605,0,-s*taper);
    panel(o+v*.5,v,Y*.644,k==0?rust:M(0x202c32,WOOD).scale(R(.75,1.25)));
   }
   pipe({-.8,3.2f,s*w},{-.8,4.1f,s*w},.037,iron);
   for(float e:{3.5f,3.94f})pipe({-.8,e,s*w},{.8,e,s*(w-taper)},.026,chrome);
   F=off;
  }
 }
 box({-.22,2.4,0},{20.15,1.63,4.65},M(0x303e41));
 box({10.53,2.02,0},{1.46,2.8,2.19},iron);
 box({-3,4,0},{7,2.1,4.21},M(0xb5956a));
 box({-2,5.64,0},{5.68,1.44,4.25},M(0xd9c6a2));
 for(int i=0;i<8;i++)box({-4.36f+i*.66f,5.72,2.153},{.54,.62,.08},i%3?lit:iron);
 box({-2,6.39,0},{6.6,.18,4.9},gun);
 pipe({-5,4,0},{-5,8.3,0},.67,rust);
 for(int s:{-1,1}){
  V top(s*6,11+(s<0?2:0),0);
  pipe(X*(s*6),top,.124,gun,14,.046);
  pipe(top-Y*1-X*2,top-Y*1+X*2,.066,iron);
  for(int j=-2;j<=2;j++)pipe(top-Y*1+X*j,{s*6+j*1.9f,3.36f,(j%2)*2.f},.014,iron,5);
  oval(top,.093,lit);
 }
 for(int j=0;j<3;j++)pipe({-6,12-j*.7f,0},{6,10-j*.7f,0},.019,gun,5);
 for(int i:{-1,1})pipe({2+i*.36f,.04,2.862},{2+i*.36f,4.21,2.664},.039,oak);
 for(int i=0;i<13;i++)box({2,.35f*i,2.862f-.016f*i},{.814,.069,.12},oak);
 for(int i=0;i<5;i++){
  V p(-.44+i*.82,3.3,1.61);
  pipe(p,p+Y*.67,.155,iron);pipe(p+Y*.66,p+Y*1.31,.244,i==1?amber:gun,14,.196);
  oval(p+Y*1.51,{.151,.183,.151},M(0x614733));
 }
}
void tower(V pos,float h,float w,bool main=false){
 Frame save=place(pos);
 int n=main?17:6;
 for(int i=0;i<n;i++){
  float a=TAU*i/n;
  V unit=disk(a);
  float hh=i?R(.45,.93)*h:h,rad=w*(i?.25:.64);
  V x=i?unit*w*.59:V(0);
  pipe(x,x+Y*hh,rad,iron,8,rad*.47);
  pipe(x+Y*hh,x+Y*(hh*1.19),rad*.48,chrome,10,.018);
  for(int k=0;k<(main?14:3);k++){
   float b=TAU*k/(main?14:3);
   V q=x+disk(b)*rad;
   pipe(q,x+Y*hh+disk(b)*(rad*.48),rad*.066,k%5?bronze:lit,5,.018);
  }
  for(int k=0;k<(main?55:15);k++){
   float v=R(.13,.96);
   float r=rad*(1.02-.53*v);
   pipe(x+Y*(hh*v),x+Y*(hh*v+.09),r,R()<.79?chrome:lit,8);
  }
 }
 F=save;
}
void beast(float s,V base,float yaw){
 auto store=place(base,disk(yaw)*s,Y*s,disk(yaw+PI*.5)*s);
 M hide(0x586051,BARK),belly(0x908365,BARK);
 V last;
 for(int i=0;i<=42;i++){
  float f=i/42.f;
  V p(5*(1-f)+1.2*sin(5*f),-3+13*f,0);
  float r=2.06-1.44*f+.51*powf(f,10);
  if(i)pipe(last,p,r+.035,hide,32,r);
  pipe(p+X*(r*.87),p+X*(r*(1.21+.26*sin(f*7))),.162,hide,8,.006);
  if(i%3==0)for(int j:{-1,1})pipe(p+Z*(r*j*.78),p+Z*(r*j*1.035)+X*.32,.124,belly,8,.01);
  last=p;
 }
 Frame head=place(last);
 oval({-.63,.44,0},{2.16,1.23,1.245},hide,52);
 oval({-2.53,.082,0},{1.872,.719,.962},hide,48);
 oval({-2.3,-.438,0},{1.965,.452,.88},belly,50);
 for(int j:{-1,1}){
  float z=j;
  oval({-1.48,.69,1.046f*z},{.83,.574,.287},M(0x282e27,BARK),42);
  oval({-1.58,.68,1.21f*z},{.455,.372,.231},M(0x14100e),38);
  oval({-1.64,.69,1.395f*z},{.255,.262,.072},M(0x996340,PAINT),40);
  oval({-1.68,.69,1.465f*z},{.056,.228,.026},M(0x100b09),26);
  oval({-1.748,.778,1.485f*z},.019,lit,18);
  oval({-1.28,1.086,1.15f*z},{.831,.259,.283},hide,48);
  for(int k=0;k<38;k++){
    float a=k*TAU/38;
    float xx=cosf(a),yy=sinf(a);
    V p(-1.62+.404*xx,.68+.258*yy,1.284*z);
    oval(p,{.119,.091,.103},hide.scale(.61+.32*R()),16);
    for(int b=1;b<5;b++){
     V q=p+V(xx*.091*b,yy*.076*b,-z*(.045*b+.014*b*b));
     oval(q,{.07f,.073f,.063f},hide.scale(R(.71,1.42)),14);
    }
  }
  for(int k=0;k<48;k++){
    float xx=R(-3.38,-1.79),ang=R(.22,1.36);
    V p(xx,.082+.697*sin(ang),z*.944*cos(ang));
    oval(p,V(.085*R(.67,1.3)),hide.scale(R(.78,1.32)),14);
  }
  oval({-3.88,.342,.572f*z},{.177,.086,.051},gun,28);
  for(int k=0;k<22;k++){
   float x=-4.16f+k*.142;
   V a(x,-.18+.027*sin(k*.31),z*(.909-.105*sq(x+2.36)));
   pipe(a,a+X*.148,.037,gun);
   oval(a+Y*.172,{.072,.084,.028},hide,12);
  }
  for(int k=0;k<17;k++){
   V p(-.82+.103*k,1.34+.17*sin(k*.2),z*(.54+.17*sin(k*.35)));
   pipe(p,p+V(.32,.49+.16*sin(k*2),z*.21),.14,hide,12,.003);
  }
 }
 F=head;F=store;
}

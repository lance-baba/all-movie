// Body coordinates: hips at 0, subject looking toward -Z. Metres.
struct Pose { V hip;float pitch,bank,yaw,spread,bend,time; };
const M shell(0xed4219,FABRIC),sidecloth(0xad280e,FABRIC),hem(0x651e16,FABRIC),ink(0x19191b,FABRIC),
 pants(0x30333c,FABRIC),leather(0x503328,FABRIC),hair(0x241a19,FABRIC),hand(0xbd7756,FABRIC),
 canvas(0x42413a,FABRIC),trim(0x9f7954,FABRIC),lemon(0xffaa31,FABRIC);
void loft(V a,V b,float ra,float rb,M m,float aspect=1,float seam=.04,int n=20,int steps=14){
 V D=b-a,d=D.unit(),u=d.cross(abs(d.z)<.8?Z:Y).unit(),v=d.cross(u);
 V row[2][40];
 for(int j=0;j<=steps;j++){
  float t=float(j)/steps;V p=a+D*t;
  for(int i=0;i<n;i++){
   float f=TAU*i/n;float ripple=.54f*sinf(f*3+2*t)+.6f*cosf(20*t+3*sinf(f*2))+.46f*cosf(29*t+f*5);
   float r=mix(ra,rb,t)*(1+seam*ripple+.085f*sinf(t*PI))*(j==0||j==steps?.87f:1);
   row[j%2][i]=p+(u*cosf(f)+v*(aspect*sinf(f)))*r;
  }
  for(int i=0;i<n;i++){
   int k=(i+1)%n;auto &l=row[j%2];auto &h=row[(j+1)%2];
   if(j)quad(l[i],l[k],h[k],h[i],m);
   if(j==0||j==steps)tri(p,l[i],l[k],m);
  }
 }
}
void torso(){
 // Windbreaker cut, from hem to collar, with a recessed waist and gathered shoulders.
 float levels[][4]={{-.068,.171,.13,.018},{-.057,.188,.143,.017},{-.02,.194,.16,.006},{.055,.181,.139,.0},{.103,.169,.129,0},{.18,.168,.134,0},{.27,.183,.142,-.008},{.36,.209,.147,-.013},{.425,.211,.131,-.008},{.463,.185,.114,-.01},{.503,.113,.097,0},{.548,.108,.102,0}};
 V ringv[2][48];
 for(int j=0;j<=44;j++){
  int k=min(j/4,10);float t=j*.25f-k;
  auto dim=[&](int l){return mix(levels[k][l],levels[k+1][l],t);};
  for(int i=0;i<48;i++){
   float a=TAU*i/48;float puff=.005*sinf(a*7+.19*j)+.003*cosf(j*1.56+sinf(a*5)*3)+.003*sinf(a*4+.66*j);
   ringv[j%2][i]=V((dim(1)+puff)*cosf(a),dim(0)+.006*sinf(a*3+.34*j),(dim(2)+puff)*sinf(a)+dim(3));
  }
  if(j)for(int i=0;i<48;i++){
   auto &l=ringv[j%2];auto &h=ringv[(j+1)%2];int k=(i+1)%48;
   quad(l[i],l[k],h[k],h[i],j<3?hem:j<27&&(i<3||i>44||abs(i-24)<3)?sidecloth:shell);
  }
 }
 oval({0,.453,.106},{.168,.093,.104},sidecloth,32,.025);
 oval({0,.458,.115},{.154,.079,.099},shell,30,.043);
 // Compact climbing pack, lid, webbing, elastic cord and attachment points.
 oval({0,.206,.153},{.157,.238,.101},ink,32,.024);
 oval({0,.203,.181},{.151,.227,.097},canvas,30,.029);
 oval({0,.307,.19},{.151,.086,.084},ink,28,.018);
 for(int i:{-1,1}){
  float s=i;
  loft({s*.112f,.365,.17},{s*.152f,.485,-.028},.022,.03,ink,.64);
  loft({s*.152f,.481,-.022},{s*.17f,.217,-.076},.028,.022,ink,.6);
  loft({s*.15f,.094,.177},{s*.173f,.11,-.043},.022,.016,ink,.65);
  pipe({s*.084f,.082,.253},{s*.089f,.357,.294},.0075,ink);
  box({s*.087f,.286,.294},{.028,.035,.016},trim);
  for(int j=0;j<3;j++) pipe({s*.093f,.085f+j*.046f,.258},{-s*.093f,.131f+j*.046f,.275},.0025,ink,5);
 }
 box({0,.33,.302},{.045,.023,.005},trim);
}
void walker(Pose q){
 seed=7193;float p=q.pitch,b=q.bank,w=q.yaw,spread=q.spread,t=q.time;
 V xr(cosf(w),0,sinf(w)),zr(-sinf(w),0,cosf(w)),a=Y*cosf(p)-zr*sinf(p),z=Y*sinf(p)+zr*cosf(p);
 Frame prev=place(q.hip,xr*cosf(b)+z*sinf(b),a,z*cosf(b)-xr*sinf(b));
 oval({0,-.05,0},{.173,.135,.114},pants,30);torso();
 float lean=spread*.112f;
 pipe({0,.466,0},{0,.638,lean-.015f},.074,hand,18);
 Frame head=place(V(0,-.013f*spread,lean));
 oval({0,.669,-.03},{.095,.132,.112},hand,32);
 oval({0,.704,.006},{.112,.122,.119},hair,36,.036);
 oval({0,.647,.061},{.089,.09,.064},hair,28,.037);
 for(int i=0;i<185;i++){
  float f=R(0,TAU),h=R(-.36,1.52);
  V p0=V(.106*cosf(f)*cosf(h),.707+.115*sinf(h),.109*sinf(f)*cosf(h));
  V p1=p0+V(R(-.024,.032),R(-.035,.023),R(.017,.052));
  pipe(p0,p1,R(.004,.012),hair.scale(R(.7,1.78)),5,.001,false);
 }
 F=head;
 for(int i:{-1,1}){
  float s=i, lag=s*sinf(t*2+.64);
  V sh(.192*s,.386,0),el=sh+V(s*(.18+.75*spread),-.85f+.88f*spread+.10f*lag,.13+q.bend*s*.23).unit()*.307;
  V wrist=el+V(s*(.29+.58*spread),-.68+.82*spread+.16*lag,-.33+spread*.82).unit()*.273;
  oval(sh,{.092,.097,.096},shell,20,.035);
  loft(sh,el,.087,.063,shell,1,.082);oval(el,{.067,.068,.066},sidecloth,18);
  loft(el,wrist,.066,.042,shell,1,.09);
  V d=(wrist-el).unit();
  loft(wrist-d*.025,wrist+d*.011,.044,.04,hem);
  loft(wrist+d*.01,wrist+d*.088,.033,.038,hand,.65);
  V split=d.cross(Z).unit();
  for(int j=0;j<4;j++){
   V x=wrist+d*.077+split*((j-1.5f)*.017);
   pipe(x,x+d*(.065-.008*abs(j-1.52))+split*((j-1.5f)*.011)-Z*.019,.009,hand,7,.006);
  }
  pipe(wrist+d*.028,wrist+d*.088-Y*.044,.012,hand,8,.009);
  V hp(.086*s,-.065,0);
  V knee=hp+V(s*(.073+.054*spread),-1,-.085f-.14f*s-.18f*q.bend).unit()*.429;
  V ankle=knee+V(s*(.042+.044*lag),-1,.09+.25f*q.bend+.12f*s).unit()*.418;
  loft(hp,knee,.093,.064,pants,1.1,.062);oval(knee,{.066,.071,.071},ink,18);
  loft(knee,ankle,.065,.048,pants,1.1,.071);
  loft(knee+(ankle-knee)*.65,ankle,.058,.046,ink,1,.089);
  float foot=.2+spread*.96+.10*lag;
  Frame boot=place(ankle,X,V(0,cosf(foot),-sinf(foot)),V(0,sinf(foot),cosf(foot)));
  oval({0,-.045,-.06},{.061,.061,.134},leather,24,.02);
  oval({0,-.084,-.059},{.066,.028,.143},ink,24);
  loft({0,-.055,0},{0,.064,.015},.063,.056,leather,1.13);
  for(int j=0;j<8;j++)box({0,-.106f,-.163f+j*.029f},{.093f,.009f,.017f},ink);
  pipe({0,.023,.063},{0,.064,.073},.009,trim);F=boot;
 }
 // Ribbon follows the flow past the left shoulder, never through the pack.
 V before0,before1;
 for(int j=0;j<=56;j++){
  float u=j/56.f;
  V q=V(-.066-.179*sin(u*3.1)-.198*u+.075*u*sin(10*u-5*t),.535-u*(.55+.58*spread)+.047*u*sin(17*u-6*t),.118+.345*u+.05*u*cos(17*u-6*t));
  V l=q+V(.052*cos(5*u),-.03,.04*sin(7*u));
  if(j)quad(before0,before1,l,q,lemon);
  before0=q;before1=l;
 }
 F=prev;
}

const M cement(0x968f85,CEMENT),core(0x897e6c,CORE),bar(0x874628,ROD),metal(0x7a8181,STEEL),tile(0xd6d2bc,PLASTER),coal(0x22262a,ASH);
void rope(V a,V b,V sag,float r,M mat,int n=16){
 V q=a;
 for(int j=1;j<=n;j++){
  float t=float(j)/n;V p=mix(a,b,t)+sag*(4*t*(1-t));
  pipe(q,p,r,mat,6,r,false);q=p;
 }
}
void rebar(V p,V q,float r,bool ribs=false){
 V u=(q-p).unit(),a=ortho(u),b=a.cross(u);float len=(q-p).len();
 pipe(p,q,r,bar,10);
 if(!ribs)return;
 for(float t=r;t<len-r;t+=r*1.31){
  V last;
  for(int i=0;i<=9;i++){
   float z=i*TAU/9;
   V pt=p+u*(t+r*.48f*sinf(z))+(a*cosf(z)+b*sinf(z))*r;
   if(i)pipe(last,pt,.134*r,M(0x965737,ROD),4,r*.15,false);
   last=pt;
  }
 }
}
const M paint(0xb8281d,ASH),white(0xece6d7,ASH),reflector(0xf7c442,ASH),shutter(0x777c79,ASH);
// Walls use recessed frames, exposed reveals and spalled masonry at open ends.
M brick(0x995c44,CORE),bone(0xc9c3ae,PLASTER),painted(0x506164,STEEL),orange(0xca4920,CAR);
void skyline(float x,float z,int floors,int bays,float angle){
 V r=disk(angle),f=r.cross(Y);
 Frame old=place({x,0,z},r,Y,f);
 M paint=R()<.5?bone:cement;
 float w=bays*3.2;
 box({0,1.49f*floors,-4},{w,2.98f*floors,8},paint);
 for(int j=0;j<floors;j++){
  float y=j*2.98f;
  box({0,y,.083},{w+.17,.19,.32},cement);
  for(int i=0;i<bays;i++){
   V p({(i+.5f)*3.2f-w/2,y+1.59f,.061f});
   box(p,{1.99,1.53,.13},coal.scale(R(.16,1.1)));
   for(int s:{-1,1})
    if(R()>.32)panel(p+Z*.08+X*(.46*s),X*.86,Y*1.45,M(0x36434b,FARGLASS));
   if(i%3==0){
    box(p-Y*.91+Z*.42,{3,.155,.91},cement);
    box(p-Y*.43+Z*.85,{3,.87,.114},paint);
   }
  }
  for(int s:{-1,1})for(int k=0;k<2;k++)box({s*(w*.5f+.024f),y+1.7f,-2.f-3*k},{.05,1.38,1.25},coal);
 }
 box({0,floors*2.98f,-3.9},{w+.18,.42,8.4},paint);
 for(int i=0;i<4;i++)box({R(-w*.41,w*.41),floors*2.98f+.38f,-1.9f},{R(.55,2.44),R(.76,2.65),2.43},paint);
 F=old;
}
void pole(V p,float height,float lean){
 V q=p+V(lean,height,0);
 pipe(p,q,.146,cement,18,.092);
 for(int s=0;s<2;s++){
  auto b=q-Y*(s*.63+.19);
  beam(b-X*1.27,b+X*1.27,.074,.08,iron);
  for(int i:{-3,-2,0,2,3}){
   for(int j=0;j<4;j++)pipe(b+X*(.38*i)+Y*(j*.05),b+X*(.38*i)+Y*(j*.05+.046),.062,painted,7,.036);
   rope(b+X*(.38*i)+Y*.18,b+V(4.45+i*.26,1.7-s*.13,-28),-Y*R(2.3,5),.013,coal,22);
  }
 }
}
struct Lamp{V p,color,axis;float angle,size;};
vector<Lamp> lamps;
void lamp(V p,V color,V axis,float cutoff,float size){
 lamps.push_back({F.pt(p),color,F.vec(axis).unit(),cutoff,size});
}
void wheel(V hub,int s){
 Frame old=place(hub);
 pipe(-X*.17,X*.17,.50,coal,36);
 for(int j=0;j<43;j++){
  float a=TAU*j/43;
  V u(0,sin(a),cos(a));
  box3(u*.499,X*.326,u*.018,u.cross(X)*.049,coal);
 }
 pipe(X*(s*.166),X*(s*.195),.315,metal,32);
 ring(X*(s*.198),Z,Y,.278,.015,metal,32);
 for(int j=0;j<10;j++){
  float t=TAU*j/10;V h=V(s*.195,.212*cos(t),.212*sin(t));
  pipe(h,h+X*(.01*s),.034,coal,9);
  pipe(h*.65+X*(s*.07),h*.65+X*(s*.09),.018,iron,6);
 }
 pipe(X*(s*.184),X*(s*.264),.122,iron,14);
 F=old;
}
void truck(V position,float angle){
 Frame old=place(position,disk(angle),Y,disk(angle).cross(Y));
 box({0,.59,-2.46},{1.84,.38,5.34},coal);
 for(int s:{-1,1}){
  for(float z:{-.89f,-4.66f})wheel({s*1.031f,.511f,z},s);
  box({s*1.18f,1.06f,-.89f},{.129,.119,1.52},coal);
 }
 box({0,2.006,-1.81},{2.444,2.09,3.62},paint);
 box({0,3.076,-1.81},{2.47,.079,3.68},metal);
 box({0,1.411,-4.73},{2.39,1.13,2.02},paint);
 box({0,2.44,-4.73},{2.31,.94,1.97},M(0x172227,METAL));
 box({0,2.944,-4.73},{2.36,.111,2.04},paint);
 for(int s:{-1,1}){
  float x=s*1.22f;
  for(int i=0;i<3;i++){
   float z=-.634-i*1.174;
   box({x,1.91,z},{.04,1.51,1.07},shutter);
   for(int j=0;j<21;j++)box({x+s*.028f,1.22f+.07f*j,z},{.011,.014,1.065},iron);
   box({x+s*.038f,1.37,z},{.033,.036,.31},chrome);
   box({x+s*.038f,1.17,z},{.029,.045,1.07},chrome);
   box({x+s*.038f,2.43,z},{.016,.101,1.07},reflector);
  }
  for(int j=0;j<4;j++)box({x+s*.013f,1.94f,-.052f-1.174f*j},{.083,1.786,.064},metal);
  for(float z:{-3.79f,-4.61f,-5.68f})box({s*1.166f,2.439,z},{.084,.96,.087},paint);
  box({s*1.205f,1.797,-4.7},{.03,.112,1.97},white);
  box({s*1.35f,2.29,-5.57},{.164,.42,.105},iron);
  beam({s*1.13f,2.62,-5.47},{s*1.38f,2.45,-5.58},.035,.024,metal);
  box({s*1.056f,1.91,.012},{.274,1.87,.083},paint);
  for(float y:{1.07f,2.74f})box({s*1.02f,y,.065},{.308,.065,.02},reflector);
  for(int j=0;j<3;j++){
   float y=1.18+.103*j;
   box({s*1.063f,y,.071},{.194,.091,.056},iron);
   box({s*1.063f,y,.103},{.174,.065,.02},M(j==1?V(1.63,.21,.016):V(9,.078,.016),LIGHT));
  }
  lamp({s*1.063f,1.24,.14},{1.94,.046,.008},Z,-.42,.11);
  box({s*1.02f,3.142,-.158},{.38,.17,.343},iron);
  box({s*1.02f,3.251,-.158},{.354,.143,.33},M(V(36,.13,.024),LIGHT));
  for(int j=0;j<5;j++)box({s*1.02f-.133f+j*.063f,3.255,.011},{.033,.101,.019},M(V(64,.8,.37),LIGHT));
  lamp({s*1.02f,3.281,.065},{5.31,.12,.044},Z,-.65,.17);
  box({s*1.13f,3.216,-1.98},{.068,.109,3.4},metal);
  for(int j=0;j<4;j++)box({s*1.13f,3.15,-.46f-.98f*j},{.05,.22,.043},metal);
 }
 box({0,1.802,.019},{1.832,1.617,.069},shutter);
 for(int i=0;i<24;i++)box({0,1.071f+i*.065f,.06},{1.83,.012,.019},iron);
 box({0,2.372,.078},{1.76,.366,.04},paint);
 label(19,{.14,2.37,.108},1.155,.219,white);
 label(23,{.14,2.05,.092},1.11,.124,white);
 box({0,1.137,.102},{1.82,.097,.093},metal);
 box({0,1.223,.14},{.55,.058,.054},coal);
 for(int s:{-1,1}){
  box({s*.918f,1.83,.07},{.06,1.716,.092},metal);
  box({s*.949f,.801,.032},{.49,.344,.255},paint);
  for(int i=0;i<3;i++)box3({s*(.773f+i*.155f),.813,.164},X*.08,Y*.272-X*(s*.113),Z*.017,reflector);
 }
 box({0,.607,.057},{2.47,.132,.354},iron);
 box({0,.685,.106},{2.36,.044,.31},shutter);
 box({0,.84,.029},{.606,.21,.049},coal);
 label(21,{0,.856,.06},.23,.113,white);
 for(float x:{-.865f,-.576f}){
  pipe({x,.63,.245},{x,3.31,.245},.023,metal);
  for(float y:{.81f,2.91f})beam({x,y,.24},{x,y,-.016},.041,.041,iron);
 }
 for(int i=0;i<10;i++)pipe({-.867f,.74f+i*.27f,.246},{-.572f,.74f+i*.27f,.246},.023,metal);
 F=old;
}
void towerLamp(V p,float h){
 Frame old=place(p);
 for(int i=0;i<3;i++){
  V foot=disk(i*TAU/3)*.93;
  pipe(foot,Y*.93,.033,iron);pipe(foot*.71+Y*.27,Y*.36,.014,metal);
  pipe(foot,foot+Y*.09,.073,coal);
 }
 pipe(Y*.36,Y*(h*.64),.047,metal);pipe(Y*(h*.64),Y*h,.032,iron);
 for(float a:{.4f,.93f,h*.64f,h-.09f})pipe(Y*a,Y*(a+.088),.069,orange);
 beam(Y*h-X*.575,Y*h+X*.575,.046,.062,metal);
 for(int j:{-1,1}){
  V q(j*.325,h+.25,0);
  box(q,{.547,.376,.158},coal);
  box(q+Z*.08,{.475,.323,.012},metal);
  for(int k=-3;k<=3;k++)for(int l=-2;l<=2;l++)
   box(q+V(k*.065f,l*.057f,.096f),{.052,.046,.018},M(V(18,27,34),LIGHT));
  for(int s:{-1,1})beam(q+X*(s*.286),q+X*(s*.286)-Y*.26,.029,.03,iron);
  rope(q-Z*.12,Y*(h-.63),-Y*.19-Z*.19,.01,coal);
 }
 lamp({0,h+.25f,.20},{19,32,46},{.29,-.46,1},.28,.29);
 F=old;
}
// Fractured aggregate: displace a closed rounded superellipsoid with multiple
// fracture planes. Snap the lowest sampled vertex onto the supporting height.
void spall(V foot,V size,M mat,int n){
 V off=ball()*31;float yaw=R(0,TAU),lean=R(-.56,.56),ex=R(.45,.87);
 V xx=disk(yaw),zz=xx.cross(Y),yy=Y*cosf(lean)+zz*sinf(lean);
 zz=xx.cross(yy);
 auto power=[&](float x){return copysignf(powf(abs(x),ex),x);};
 V planes[4]={ball(),ball(),ball(),ball()};
 vector<V> v;
 float low=1e6;
 for(int j=0;j<=n/2;j++)for(int i=0;i<n;i++){
  float a=i*TAU/n,b=j*TAU/n-PI/2;
  V p=disk(a)*max(0.f,cosf(b))+Y*sinf(b);
  p=V(power(p.x),power(p.y),power(p.z));
  for(auto q:planes)p=p-q*max(0.f,p.dot(q)-.74f);
  float f=fbm(off+p*1.5,n>8?5:2);
  p=p*(.70+.54*f)*size;
  V r=xx*p.x+yy*p.y+zz*p.z;
  low=min(low,r.y);v.push_back(r);
 }
 for(auto &r:v)r=r+foot-Y*(low+size.y*.084f);
 for(int i=n;i<(int)v.size();i++){
  int k=i-i%n+(i+1)%n;
  quad(v[i-n],v[k-n],v[k],v[i],mat);
 }
}
void clasts(float width,float za,float zb,int count,float limit,float level=0){
 for(int i=0;i<count;i++){
  float x=R(-width,width),z=R(za,zb);
  float s=.002+limit*powf(R(),4)*(.19+.9*noise({x*2,0,z*2}));
  spall({x,level,z},V(s,s*R(.18,.72),s*R(.64,1.7)),(R()<.22?brick:core).scale(R(.28,1.43)),s>.094?18:s>.026?10:6);
 }
}
const M oxide(0x9a562d,ROD),blue(0x3f635e,CAST),ochre(0xd19237,ENAMEL10);
void flange(V p,V d,float r,M m){
 V u=ortho(d),v=d.cross(u);
 pipe(p-d*.038,p+d*.038,r*1.35,m,32);
 for(int i=0;i<10;i++){
  V q=p+(u*cosf(i*TAU/10)+v*sinf(i*TAU/10))*(r*1.18);
  pipe(q-d*.058,q+d*.056,r*.087,iron,6);
 }
}
void rails(V a,V b,M m){
 int n=ceil((b-a).len()/1.55f);
 for(int i=0;i<=n;i++){V p=mix(a,b,float(i)/n);pipe(p,p+Y*1.08,.029,m);}
 for(float h:{.54f,1.08f})pipe(a+Y*h,b+Y*h,.024,m);
 beam(a+Y*.09,b+Y*.09,.046,.128,m);
}
void vessel(V p,float r,float h,M m){
 Frame old=place(p);
 pipe(Y*.04,Y*(h-.22),r,m,72);
 oval(Y*(h-.22),V(r,.33,r),m,48);
 for(float y:{.06f,.39f,h*.56f,h-1,h-.22f})pipe(Y*y,Y*(y+.066),r+.025,oxide,64);
 for(int i=0;i<12;i++){
  V q=disk(i*TAU/12)*(r+.019);
  pipe(q+Y*.28,q+Y*(h-.26),.012,m);
 }
 pipe(Z*r*.76+Y*1.6,Z*(r+.23)+Y*1.6,.36,blue,32);
 flange(Z*(r+.21)+Y*1.6,Z,.36,m);
 pipe(Y*h,Y*(h+.5),.177,oxide,24);
 for(float x:{-.27f,.27f})pipe({x,.22,r+.27},{x,h+.81f,r+.27},.025,oxide);
 for(float y=.25;y<h+.81;y+=.345){
  pipe({-.27,y,r+.27},{.27,y,r+.27},.016,blue);
  if(int(y*3)%4==0)for(float x:{-.27f,.27f})beam({x,y,r-.11},{x,y,r+.27},.04,.045,oxide);
 }
 F=old;
}

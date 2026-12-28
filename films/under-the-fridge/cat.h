// Semi-longhair. Tapered guards pick up real back light along the silhouette.
const M snow(0xe6e3d9,FIBRE),creamFur(0xd9cdba,FIBRE),nose(0xc07370),rim(0x684641);
void guard(V p,V d,V b,float w,M m){
 V side=b.unit()*w;
 V mid=p+d*.53f+Y*(d.len()*.072f);
 quad(p-side,p+side,mid+side*.68f,mid-side*.68f,m);
 tri(mid-side*.68f,mid+side*.68f,p+d,m);
}
void coat(V center,V r,M tint,float thickness,int count,V flow,bool head=false){
 oval(center,r,tint,54);
 for(int i=0;i<count;i++){
  V a=ball().unit();
  V p=a*r;
  float factor=head?sat(1.7f-2.2f*a.z):1;
  V dir=flow;
  if(head)dir=V(a.x*1.32,a.y>.18?.65f:-.55f,-.84);
  V d=(dir+a*.68f+ball()*.31f).unit()*R(.57,1.28)*thickness*factor;
  V side=d.cross(ball());
  float shade=head?sat(1.12f-.73f*a.y):.97f+.08f*cosf(8*a.x+1.3f*a.z);
  guard(center+p-a*.001,d,side,R(.00038,.00104),tint.scale(R(.73,1.04)*shade));
 }
}
void ear(float s){
 // Curved shell, rolled rim and tufts inside the concha.
 auto pt=[&](float u,float v){
  float r=1-v,x=2*u-1;
  return V(s*(.044+.019*v+.029*x*r),.029+.054*v-.012*x*r,
     .012-.02*v+.021*x*x*r+.012*x*r+.007*sin(PI*v));
 };
 grid(pt,M(0xe5a29d,FIBRE),22,26);
 for(float u:{0.f,1.f}){
  form({pt(u,0),pt(u,.35),pt(u,.73),pt(u,.99)},{.008,.006,.003,.0014},pelt,Z,.9,13,17);
 }
 for(int i=0;i<220;i++){
  float u=R(),v=R();
  V p=pt(u,v);
  if(u<.25||u>.8||v<.26||v>.77){
   guard(p,V(s*(.5-u),.54,.36).unit()*R(.006,.021),X,.00056,snow.scale(R(.7,1.1)));
  }
 }
}
void felineEye(float s){
 V center(.026*s,.004,.0509);
 Frame save=pose(center,.28*s,.02,.18*s);
 float blink=1-.92*(B(1.12,.105)+B(5.6,.084)+B(18.1,.13)+B(38.5,.075)+B(43.6,.1));
 place({},X,Y*blink,Z);
 // Almond-shaped rims and an iris with a dark limbal ring.
 auto point=[](float u,float v,float expand){
  float x=2*u-1;
  float shape=powf(max(.0001f,1-x*x),.77f);
  return V(.0145*x*expand,(.0168*v-.0078)*shape*expand,
     .003+.005*(1-x*x)-.0025*powf(2*v-1,2)*shape);
 };
 grid([&](float a,float b){return point(a,b,1.15)-Z*.0006;},rim,32,8);
 grid([&](float a,float b){return point(a,b,1);},M(0x559f99),32,20);
 for(int j=0;j<84;j++){
  auto iris=[](int i,float r){float a=i*TAU/84;return V(r*.0086*cosf(a),.001+r*.0078*sinf(a),.0096-.0019*r*r);};
  M color=M(j<42?0x365953:0x92b19a).scale(R(.63,1.24));
  quad(iris(j,.34),iris(j+1,.34),iris(j+1,1),iris(j,1),color);
 }
 oval({0,.001,.0091},{.0044,.0072,.0018},0x191d1b,36);
 oval({-.002,.0038,.011},{.00142,.00137,.00045},M(0xfffcf0,LIGHT),16);
 oval({.002,.0027,.0108},.00057,M(0xffffff,LIGHT),12);
 F=save;
}
void catFace(){
 coat({0,0,0},{.069,.057,.055},pelt,.013,5200,{0,1,0},true);
 coat({0,-.031,.053},{.021,.012,.016},snow,.005,460,-Y);
 for(float s:{-1.f,1.f}){
  ear(s);
  felineEye(s);
  coat({s*.012,-.021,.058},{.018,.012,.015},snow,.0046,650,V(s,-.3,0));
  stroke3({0,-.026,.072},{.012*s,-.038,.071},{.024*s,-.028,.067},.00087,rim,.0003);
  for(int i=0;i<11;i++){
   V p(s*R(.014,.025),R(-.026,-.017),.071);
   oval(p-Z*.0015,.00063,0xb49986,8);
   stroke3(p,p+V(.056*s,R(-.019,.027),.018),p+V(s*R(.061,.098),R(-.046,.01),R(-.012,.035)),.00032,snow,.00008,11);
  }
  stroke3({.008*s,.022,.051},{.05*s,.035,.053},{.085*s,.065,.031},.00036,pelt);
 }
 oval({0,-.013,.055},{.009,.019,.014},pelt,34);
 form({{0,-.021,.071},{0,-.016,.072},{0,-.012,.071}},{.001,.008,.004},nose,X,.45,22,11);
 for(float s:{-1.f,1.f})oval({s*.0047,-.016,.075},{.0018,.0008,.0007},rim,14);
 pipe({0,-.016,.072},{0,-.026,.072},.00055,rim,9);
}
// A seated, curious cat. The reaching paw has a floor-space target.
void kitty(){
 unsigned save=seed;seed=108753;
 float swing=H(2.08,2.61)-S(2.98,3.81), late=H(39.61,41.19)-S(41.82,42.94);
 float retreat=S(4.01,7.12)-S(35.26,39.74);
 float step=B(5.46,.78)+B(37.38,1.05);
 V org(.183+.172*retreat,.001+.016*step,.317-.119*retreat);
 auto restore=pose(org,-1.41-.26*retreat,0);
 coat({0,.106,-.056},{.101,.106,.112},creamFur,.015,3800,{0,-.47,-1});
 coat({0,.183,-.008},{.091,.131,.092},pelt,.016,3200,{0,-1,-.4});
 coat({0,.236,.038},{.083,.103,.079},snow,.016,3200,{0,-1,.09});
 coat({0,.288,.052},{.061,.072,.066},pelt,.016,1500,{0,-1,.12});
 for(float s:{-1.f,1.f}){
  coat({s*.066,.081,-.037},{.053,.078,.086},pelt,.014,1500,{s*.4,-.55,-1});
  oval({s*.087,.021,.017},{.027,.021,.051},creamFur,30);
  V paw(s*.041,.022,.121+.007*s);
  if(s<0){
   paw=mix(paw,V(-.054,.023,.187),swing)+V(0,.034,0)*B(2.4,.18)+V(-.094,.002,.002)*H(2.52,2.89)*(1-S(2.97,3.8));
   paw=mix(paw,V(-.103,.024,.192),late)+V(0,.041,0)*B(40.77,.37);
  }
  paw.y+=.012*step*sinf(t*7)*s;
  vector<V> axis={{s*.056,.23,.034},{s*.058,.161,.048},{mix(s*.045f,paw.x,.75f),.08,paw.z*.78},paw-Z*.012};
  vector<float> w={.038,.03,.023,.02};
  form(axis,w,snow,X,1,24,20,.00055);
  coat(paw,{.025,.021,.036},snow,.004,670,{0,-.6,.7});
  for(int i=-1;i<=1;i++)oval(paw+V(i*.012,-.005,.023-.003*abs(i)),{.01,.014,.015},snow,22);
 }
 vector<V> arc={{.057,.06,-.101},{.11,.04,-.105},{.16,.034,-.054},{.176,.032,.045},{.172+.016*sin(t*3),.029,.133},{.127+.026*sin(t*3),.045+.014*sin(t*3),.187}};
 vector<float> r={.03,.029,.028,.027,.024,.014};
 form(arc,r,creamFur,Y,1,26,35);
 for(int i=0;i<3000;i++){
  float u=R();V dir=ball();
  guard(spline(arc,u)+dir*(spline(r,u)-.002),(dir+Z*.61)*.011,dir.cross(Z),.001,creamFur);
 }
 float bob=.094*B(2.62,.64)+.085*B(41,.82)+.058*S(4,6)-.058*S(37,39);
 float look=.74-.76*S(2.67,3.9)+.62*S(34,39)+.21*S(41.1,42.28)+.04*sin(3*t);
 auto h=pose({0,.339-bob+.004*sin(t*2.8),.08+bob*.4},look,.49+.22*swing-.29*S(41,42.38),.05+.18*B(43.23,.58));
 catFace(); F=h;F=restore;seed=save;
}

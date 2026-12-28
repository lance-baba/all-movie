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
 for(int i=0;i<550;i++){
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
 // Almond-shaped rims and an iris with a dark limbal ring.
 auto point=[](float u,float v,float expand){
  float x=2*u-1;
  float shape=powf(max(.0001f,1-x*x),.77f);
  return V(.0145*x*expand,(.0168*v-.0078)*shape*expand,
     .003+.005*(1-x*x)-.0025*powf(2*v-1,2)*shape);
 };
 grid([&](float a,float b){return point(a,b,1.15)-Z*.0006;},rim,32,8);
 grid([&](float a,float b){return point(a,b,1);},M(0x6c8a83),32,20);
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
 coat({0,0,0},{.069,.057,.055},pelt,.013,13400,{0,1,0},true);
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
bool floorCat=false;
void cat(){
 // The forearms run UNDER the rib cage and hindquarters.
 coat({.026,1.245,.244},{.177,.088,.085},pelt,.028,19200,{1,-.46,.23});
 coat({.128,1.247,.253},{.084,.09,.081},creamFur,.025,7150,{.5,-1,.65});
 coat({-.095,1.294,.243},{.081,.108,.078},snow,.023,11000,{.4,-1,.28});
 coat({-.122,1.34,.261},{.062,.065,.064},pelt,.019,4200,{.32,-1,.4});
 // Two front paws hang at different heights over the supporting sleeve.
 for(int k=0;k<2;k++){
  if(floorCat){
   float side=k?1:-1;
   V paw(-.132+.014*side,1.091,.254+side*.052);
   form({{-.108,1.288,.258+side*.041},{-.103,1.226,.25+side*.055},{-.126,1.16,.25+side*.051},paw},
         {.044,.033,.022,.018},pelt,X,1,24,20,.0009);
   coat(paw-X*.008,{.033,.022,.024},snow,.004,580,{-1,-.3,.1});
   for(int j=-1;j<=1;j++)oval(paw+V(-.027,-.004,.012*j),{.013,.012,.009},snow,16);
   continue;
  }
  float x=k?-.102:-.171,low=k?1.187:1.154;
  V shoulder(x,1.298,.291),ankle(x,low,.366);
  vector<V> path={shoulder,V(x-.003,1.26,.34),V(x+.003,1.211,.359),ankle};
  form(path,{.037,.031,.023,.019},pelt,X,1,28,23,.001);
  for(int j=0;j<1650;j++){
   float f=R();
   V a=disk(R(0,TAU));
   guard(spline(path,f)+a*(.033-.017*f),(-Y+a*.34+ball()*.11)*R(.011,.021),a.cross(Y),.0008,pelt.scale(R(.71,1.04)));
  }
  coat(ankle+Z*.007,{.023,.021,.024},snow,.006,680,{-1,-1,.2});
  for(int i=-1;i<=1;i++)oval(ankle+V(.011*i,-.009,.02),{.01,.014,.012},snow,24);
 }
 // The tail bends over the other wrist with a loose hook.
 vector<V> tail={{.173,1.259,.24},{.213,1.213,.275},{.202,1.125,.349},{.192,1.029,.345},{.14,.975,.313},{.094,.989,.29}};
 vector<float> tr={.026,.026,.025,.023,.019,.009};
 form(tail,tr,creamFur,Z,1,22,40);
 for(int i=0;i<11000;i++){
  float f=R(),a=R(0,TAU);
  V t=(spline(tail,f+.003)-spline(tail,f-.003)).unit();
  V u=t.cross(Z).unit(),v=t.cross(u),radial=u*cosf(a)+v*sinf(a);
  guard(spline(tail,f)+radial*(spline(tr,f)-.003),
    (t+radial*.8+ball()*.25)*R(.013,.029),radial.cross(t),.00113,creamFur.scale(R(.8,1.11)));
 }
 Frame old=pose({-.119,1.394,.264},1.13,-.665,.10);
 catFace(); F=old;
}

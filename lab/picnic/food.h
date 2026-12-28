namespace picnic {
const V bag={.612,top,-.391};
V boxAt(int s){return {.168*s,top,.024+.012*s};}
V lidAt(int s){return {.168*s,top,.271+.012*s};}
const V thermos={.291,top,-.205},napkin={-.014,top,-.211};
void roll(V p,int n){
 auto f=pose(p,n*.73,0);
 M laver(0x263524,29);
 pipe(Y*.0001,Y*.019,.025,laver,57);
 pipe(Y*.017,Y*.0196,.0233,M(0xfff7df,28),58);
 for(int i=0;i<54;i++){
  float a=i*2.399;V q=disk(a)*R(.0118,.021)+Y*.0196;
  oval(q,{.0014,.00088,.00246},M(i%3?0xf8f2d4:0xfffcef,28),7);
 }
 for(int i=0;i<4;i++){
  V d=disk(i*PI*.5)*.00655+Y*.019;
  suv::soft(d,{.0091,.004,.0092},.0019,M(i==0?0x7ea632:i==1?0xfaa43c:i==2?0xf57247:0xffdd59,28),2);
 }
 F=f;
}
void tomato(V p,int j){
 oval(p,{.014,.013,.0135},M(j%2?0xcb3016:0xe5330e,KPAINT),28,.015);
 for(int i=0;i<5;i++){
  V d=disk(i*2.513+j),e=Y.cross(d);
  tri(p+Y*.0139-e*.0016,p+Y*.0139+e*.0016,p+d*.007+Y*.0119,M(0x4e8325,LEAF));
 }
}
void sandwiches(){
 for(int j:{-1,1}){
  auto f=pose({-.036+.003*j,.046,.003*j},j<0?0:PI,0);
  auto layer=[](float y,float h,float q,M m){
   V a(-q,y,-q),b(q,y,-q),c(-q,y,q),d=Y*h;
   tri(a,b,c,m);tri(a+d,b+d,c+d,m);
   quad(a,b,b+d,a+d,m.scale(.63));quad(a,c,c+d,a+d,m.scale(.67));quad(b,c,c+d,b+d,m.scale(.91));
  };

  // Two complementary diagonal halves, crust, filling and a lightly toasted top.
  layer(.0,.0066,.047,M(0xe4a03e,28));
  layer(.0066,.004,.046,M(0x70a83a,28));
  layer(.0106,.0035,.046,M(0xc95b35,28));
  layer(.0141,.0022,.047,M(0xffaf23,28));
  layer(.0163,.007,.047,M(0xda9038,28));
  layer(.0233,.0004,.044,M(0xffcf7e,28));
  for(int k=0;k<31;k++){
   float x=R(-.036,.025),z=R(-.034,-x-.005);
   oval({x,.02369,z},{.002,.00048,.00091},M(0xa86e27,28),7);
  }
  F=f;
 }
}
void serve(int side){
 auto f=pose(boxAt(side),side*.084,0);
 if(side>0)sandwiches();else for(int i=0;i<2;i++)for(int j=0;j<2;j++)roll({-.068+.059*i,.046,-.028+.056*j},i+3*j+(side+1));
 for(int i=0;i<2;i++)for(int j=0;j<2;j++)tomato({.045+.031*i,.059,.01+.031*j},i+j+(side+1));
 for(int i=0;i<3;i++){
  V p(.059,.056,-.048+i*.015);
  suv::soft(p,{.051,.02,.014},.005,M(0xffb21d,28),5);
  for(int j=0;j<3;j++)pipe(p+V(-.017,.009,-.003+.003*j),p+V(.016,.009,-.003+.003*j),.00129,M(0xffdd63,28),7);
 }
 F=f;
}
void placeFood(int take){
 if(take==1||take==2)return;
 suv::tote(bag,-.158,take==3);
 if(take==3)return;
 kit::gingham(napkin,.027);
 for(int i=-1;i<=1;i++)home::mandarin(napkin+V(.092*i,.03768+.00226*sin(6*.092*i/.204-4*.019*sin(i*4.6)/.134),.019*sin(i*4.6)),.038,i+2);
 kit::flask(thermos,.23,true,{});
 for(int s:{-1,1}){
  kit::lunch(boxAt(s),s*.084,take==4,lidAt(s));
  serve(s);
 }
}
}

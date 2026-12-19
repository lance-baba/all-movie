// Same front panels and closure under the hug and under the roller.
float halfChest(float y){
 static vector<float> size={.186,.182,.168,.156,.164,.18,.199,.206,.22};
 return spline(size,(y-.812)/.646);
}
float shell(float x,float y){
 float s=abs(x)/halfChest(y);
 float t=sat((s-.63)/.37);
 float edge=1-sqrtf(max(0.f,1-t*t));
 float change=smooth(sat((y-1.219f)*6.1f)),hem=sat((1.108f-y)*3.3f);
 float crease=.006*hem*sinf(92*x+4*y)+.007*change*sinf(32*x+.3f*sinf(y*55));
 return .144f-.07f*(y-1.18f)*(y-1.18f)-(.123f-edge*.014f)*edge+
        .011*change+.013*hem+crease+.004*sat((s-.65)*4)*sin(92*y-38*abs(x));
}
V facePoint(float x,float y,float relief=.002){
 return {x,y,shell(x,y)+relief};
}
void garment(){
 // Dark worsted wool. The back tapers to a structured shoulder with an ivory collar.
 grid([](float u,float v){
  float x=2*u-1;
  float y=.812+.646*v;
  y+=.056*gauss(x*6)*powf(1-v,11);
  return facePoint(x*halfChest(y),y,0);
 },suit,128,105);
 grid([](float u,float v){
  float a=PI*u,y=.812+.646*v;
  float x=cosf(a)*halfChest(y);
  return V(x,y,shell(cosf(a)*halfChest(y),y)-sinf(a)*.135);
 },suit,56,38);
 grid([](float u,float v){
  float x=2*u-1,c=cosf(PI*.5*v);
  return mix(facePoint(x*.22,1.458,0),V(x*.072,1.54,.018),1-c)+Y*(sinf(v*PI)*.023);
 },suit,96,22);
 oval({0,1.448,.001},{.217,.085,.125},suit,56);
 pipe({0,1.46,.034},{0,1.602,.038},.054,M(0xae785e,SKIN),52,.049);
 pipe({0,1.484,.036},{0,1.526,.036},.081,ivory,64,.068);
 // Shirt front, covered placket, wing points and hand-stitched peak lapels.
 auto white=[](float y){return .067f*sat((y-1.223)/.258);};
 auto chest=[](float x,float y,float layer){
  V p=facePoint(x,y,layer);
  p.z-=.041*smooth(sat((y-1.445f)/.095f));return p;
 };
 grid([&](float u,float v){
  float y=1.223+(.276+.021*abs(2*u-1))*v;
  return chest(white(y)*(2*u-1),y,.004);
 },ivory,40,34);
 for(float y:{1.286f,1.349f,1.412f}){
  V q=chest(0,y,.01);
  pipe(q,q+Z*.002,.0045,iron,22);
  ring(q+Z*.002,X,Y,.0042,.00048,brass,18);
 }
 for(int side:{-1,1}){
  float s=side;
  vector<V> inn={{.002,1.219,0},{.029,1.326,0},{.062,1.434,0},{.079,1.491,0},{.076,1.525,0}};
  vector<V> out={{.004,1.219,0},{.084,1.324,0},{.15,1.418,0},{.124,1.442,0},{.076,1.525,0}};
  auto lap=[&](float u,float v){
    V q=mix(spline(inn,v),spline(out,v),u);
    return chest(s*q.x,q.y,.008+.008*sin(PI*u)*sin(PI*v));
  };
  grid(lap,lapel,24,56);
  for(int j=0;j<48;j++){
   float f=j/48.f;
   pipe(lap(1,f),lap(1,f+1/48.f),.0013,lapel,7);
   pipe(lap(.946,f)+Z*.0007,lap(.946,f+.011)+Z*.0007,.00032,0x6a6c73,5);
  }
  tri(lap(1,.58),lap(1,.49),chest(s*.174,1.446,.009),lapel);
  tri(chest(s*.075,1.513,.014),chest(s*.014,1.489,.017),chest(s*.061,1.434,.021),ivory);
  for(int k=0;k<35;k++){
   auto pocket=[&](int i,float h){
    float x=.068+.00265*i;
    return facePoint(x*s,.987-.073*x+h,.005);};
   quad(pocket(k,0),pocket(k+1,0),pocket(k+1,.046),pocket(k,.046),suit.scale(.92));
   pipe(pocket(k,.043),pocket(k+1,.043),.0015,lapel,6);
  }
  // Garnet silk bow. Pleats open away from the centre knot.
  grid([&](float u,float v){
   float h=2*v-1;
   return V(s*(.009+.05*u),1.48+h*(.012+.019*u)+.004*u,
            .178+.004*sin(PI*u)+.003*cos(PI*3*h)-.008*h*h-.008*u*u);
  },M(0x802232,SATIN),27,28);
 }
 oval({0,1.48,.179},{.015,.016,.01},M(0x7c1b29,SATIN),42);
 for(int k=0;k<2;k++){
  V p=facePoint(.008,1.113-k*.121,.004);
  pipe(p,p+Z*.005,.010,iron,56);ring(p+Z*.005,X,Y,.0088,.00062,brass,48);
  for(int i:{-1,1})pipe(p+V(.002*i,-.002,.005),p+V(.002*i,.002,.005),.00068,suit,6);
 }
 for(int i=0;i<32;i++){
  float y=.872+i*.0078;
  pipe(facePoint(-.007,y),facePoint(-.007,y+.0078),.0011,lapel,6);
 }
 // A single boutonniere and small wax flowers in front of the left lapel.
 Frame save=place({.121,1.406,.172},X,Z,-Y);
 for(int i=-3;i<=3;i++){
  V tip(.014*i,.001,.078+.026*cos(1.77*i));
  V a(0,0,-.068);
  pipe(a,tip,.0015,0x516445,8);
  V mid=mix(a,tip,.76)+Y*.006;
  quad(mix(a,tip,.49),mid-X*.011,tip,mid+X*.011,M(0x475938).scale(R(.69,1.29)));
  for(int j=0;j<4;j++){
   V q=mix(a,tip,.56)+V(R(-.023,.032),R(.009,.025),R(-.016,.03));
   pipe(a,q,.0008,0x4a6532,6);
   oval(q,R(.002,.0047),ivory,12);
  }
 }
 rose(Y*.022,.54,M(0x8d1e32,LINEN));
 for(int k=0;k<9;k++)ring({0,0,-.064+.003*k},X,Y,.009,.0016,brass,26);
 F=save;
}
void trousers(){
 for(int sign:{-1,1}){
  float s=sign;
  V t(.119*s,0,s*.061);
  V x=V(.98,0,-.20*s),z=x.cross(Y);
  Frame prev=place(t,x,Y,z);
  // Tapered welt, heel, vamp, seam and laces.
  for(int layer=0;layer<=1;layer++){
   grid([&](float u,float v){
    float a=TAU*u,front=.5+.5*cosf(a);
    float r=.058+.007*gauss((front-.77)*4);
    float h=.021+layer*.009;
    if(!layer)return V(sinf(a)*r,.002+.02*v,.07+.147*cosf(a));
    float lift=.042+.052*gauss((front-.24)*3.2);
    return V(sinf(a)*r*sqrtf(1-v*v),.022+lift*v,.07+.147*cosf(a)*sqrtf(1-v*v));
   },layer?M(0x302328,METAL):M(0x211e20),64,24);
  }
  for(int i=0;i<5;i++){
   float h=.111-i*.005;
   pipe({-.031,h,.035+i*.009},{.031,h-.002,.041+i*.009},.0018,0x2a201e,8);
  }
  F=prev;
  grid([&](float u,float v){
   V o=mix(t,V(s*.082,0,.004),v);
   float a=u*TAU,y=.075+.89*v+.013*sinf(a)*powf(1-v,16);
   float wave=.008f*(gauss((v-.087)*10)+.54*gauss((v-.5)*9))*sinf(v*104+3*sinf(a+8*v));
   float w=.063+.026*v*v+wave+.0017*cosf(6*a+v*6);
   return o+V(sinf(a)*w,y,(w+.007+.024*v)*cosf(a)+.026*sinf(PI*v)+.003*gauss(sinf(a)*17));
  },suit,60,80);
 }
}

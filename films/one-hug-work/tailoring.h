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
 for(float s : {-1.f,1.f})
  form({V(.112*s,1.451,.02),V(.162*s,1.429,.021),V(.20*s,1.395,.008)},
       {.050,.063,.054},suit,Z,1.04,24,18);
 oval({0,1.448,.001},{.217,.085,.125},suit,56);
 pipe({0,1.46,.034},{0,1.602,.038},.054,M(0xae785e,SKIN),52,.049);
 pipe({0,1.484,.036},{0,1.526,.036},.081,ivory,64,.068);
 // White business shirt with a single open button.
 grid([](float u,float v){
  float x=2*u-1;
  return V((.008+.038*v)*x,1.479+.06*v,.161-.061*v-.013*x*x);
 },M(0xc88a64,SKIN),32,16);
 auto white=[](float y){return .067f*sat((y-1.223)/.258);};
 auto chest=[](float x,float y,float layer){
  V p=facePoint(x,y,layer);
  p.z-=.041*smooth(sat((y-1.445f)/.095f));return p;
 };
 grid([&](float u,float v){
  float y=1.223+(.268+.027*abs(2*u-1))*v;
  return chest(white(y)*(2*u-1),y,.004);
 },M(0xf7fbff,LINEN),40,34);
 for(float y:{1.286f,1.349f,1.412f}){
  V q=chest(0,y,.01);
  pipe(q,q+Z*.002,.0045,ivory,22);
  ring(q+Z*.002,X,Y,.0042,.00048,0xbac7c9,18);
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

  for(int k=0;k<35;k++){
   auto pocket=[&](int i,float h){
    float x=.068+.00265*i;
    return facePoint(x*s,.987-.073*x+h,.005);};
   quad(pocket(k,0),pocket(k+1,0),pocket(k+1,.046),pocket(k,.046),suit.scale(.92));
   pipe(pocket(k,.043),pocket(k+1,.043),.0015,lapel,6);
  }
  // Folded cotton collar, slim stitched edge and a narrow, open placket.
  V peak=chest(s*.05,1.436,.026);
  V inner=chest(s*.005,1.48,.026);
  V neck=chest(s*.047,1.525,.025);
  V fold=chest(s*.076,1.505,.025);
  M cotton(0xf6faf9,LINEN);
  quad(inner,peak,fold,neck,cotton);
  pipe(inner,peak,.0011,0xd6dadf,8);
  pipe(peak,fold,.0009,0xe5e8ea,8);
 }
 for(int i=0;i<26;i++){
  float y=1.24+i*.009;
  pipe(chest(.004,y,.008),chest(.004,y+.009,.008),.00068,0xc4ced2,6);
 }
 for(int k=0;k<2;k++){
  V p=facePoint(.008,1.113-k*.121,.004);
  pipe(p,p+Z*.005,.010,iron,56);ring(p+Z*.005,X,Y,.0088,.00062,brass,48);
  for(int i:{-1,1})pipe(p+V(.002*i,-.002,.005),p+V(.002*i,.002,.005),.00068,suit,6);
 }
 for(int i=0;i<32;i++){
  float y=.872+i*.0078;
  pipe(facePoint(-.007,y),facePoint(-.007,y+.0078),.0011,lapel,6);
 }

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

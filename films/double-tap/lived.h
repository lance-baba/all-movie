void sinkLife(){
 // Pump bottle, folded sponge and drain board on the window return.
 V p(.552,.909,.33);
 cylinder(p,.041,.129,M(0x256557,METAL));
 cylinder(p+Y*.129,.041,.024,jade,.023);
 cylinder(p+Y*.153,.023,.022,ironK);cylinder(p+Y*.175,.009,.029,steel);
 pipe(p+Y*.202,p+V(-.053,.202,.018),.008,ironK);
 cylinder(p+Y*.037,.0413,.058,porcelain);
 box({.506,.916,.555},{.212,.012,.116},porcelain);
 cushion({.522,.943,.558},{.068,.018,.039},sunflower);
 cushion({.522,.963,.558},{.068,.005,.039},jade);
 V o(-.658,.916,.445);
 box(o,{.398,.016,.314},M(0xabbab7));
 for(int i=-4;i<=4;i++){
  V r=o+X*(i*.04);
  for(int s:{-1,1})pipe(r+Z*(s*.114),r+Z*(s*.114)+Y*.104,.003,steel);
  pipe(r+Y*.104-Z*.114,r+Y*.104+Z*.114,.003,steel);
 }
 for(int i=-4;i<2;i++){
  V m=o+X*(i*.04+.02)+Y*.121;
  oval(m,{.013,.112,.112},i==-2?jade:porcelain,40);
  ring(m,Y,Z,.11,.002,gilt,80);
 }
}
void towel(){
 auto cloth=[](float u,float v){
  float wave=sin(u*32+v)+.28*sin(u*63-v);
  float z=-1.541+min(.252f,v*.67f);
  float h=.92+.005*wave;
  if(v>.376){float q=(v-.376)*1.57;
   z=-1.289+.014*wave*min(1.f,q*6)+.016*sin(q*PI);
   h=.918-.322*q+.005*wave+.014*u;
  }
  return V(.94+.277*u,h,z);
 };
 grid(cloth,M(0xb9532f,LINEN),112,112);
 for(float v:{.892f,.912f,.944f})grid([&](float a,float b){return cloth(a,v+b*.01)+Z*.001;},ivory,112,4);
}
void rail(){
 V p(-1.17,1.452,-1.884);
 pipe(p-X*.402,p+X*.402,.009,gilt,40);
 for(int i:{-1,1})pipe(p+X*(i*.367),p+X*(i*.367)-Z*.089,.012,gilt);
 for(int i=-2;i<=1;i++){
  V q=p+X*(i*.15);
  ring(q-Y*.021,Y,Z,.027,.003,steel,40);
  pipe(q-Y*.047,q-Y*.229,.012,kOak,18);
  oval(q-Y*.272,{.041,.067,.019},i%2?kOak:ironK,36);
  pipe(q-Y*.166,q-Y*.179,.013,gilt);
 }
}

void pencil(Basis b){
 auto k=b.sub(O,0,pi/2);
 cyl(k,0,3.48,.133,STRIPE,.005,6);
 cyl(k,-.41,-.18,.144,BLUSH,.02);
 cyl(k,-.21,.08,.15,CHROME,.008);
 for(int i=0;i<3;i++)cyl(k,-.16+i*.082,-.147+i*.082,.153,CARBON,.004);
 lathe(k,{{3.48,.134},{3.91,.041}},PAPER,6);lathe(k,{{3.91,.041},{4.07,.003}},RUBBER,8);
}
void tape(Basis b){
 lathe(b,{{.003,.73},{0,1},{.03,1.03},{.57,1.03},{.6,1},{.6,.73},{.003,.73}},PALE);
 lathe(b,{{.01,.67},{.591,.67},{.602,.73},{.002,.73},{.001,.67}},WALNUT);
}
void rule(Basis b){
 box(b,{0,0,.047},{10.32,.788,.094},STRIPE,.024);
 for(int i=0;i<=80;i++){
  float h=i%8==0?.483f:i%4==0?.326f:.176f;
  box(b,{-4.88f+i*.122f,-.358f+h*.5f,.097f},{.027,h,.009},INK,.002f);
 }
}
void bench(float t){
 Basis b;
 box(b,{0,-14,-.918},{410,420,.61},TEAL,.1);
 board(b,t,true);
 actors(t);
 float z=-.612;
 divs=20;
 rule(b.sub({-6.49f,8.29f,z},.178));
 pencil(b.sub({2.96f,7.96f,z+.14f},.36));
 tape(b.sub({8.91f,4.68f,z}));
 pencil(b.sub({-7.73f,.27f,z+.14f},-.86));
 if(t>=13&&t<17){
  // Two assembly tables separated by a narrow wooden rail
  box(b,{0,-4.5f,-.535f},{36,.23,.15},WALNUT,.044);
  box(b,{0,-4.5f,-.49f},{36,.062,.087},GOLD,.015);
  small=true;divs=12;
  for(int j=0;j<8;j++)for(int i=-1;i<=1;i++){
   if(t<13.25+j*.185)continue;
   board(b.sub({i*9.93f,-8.21f-j*5.21f,0}),0,false);
  }
  for(int i:{-1,1}){
   box(b,{i*15.66f,-22.0f,-.528f},{.4f,60.f,.164},WALNUT,.026);
   for(int j=0;j<51;j++)box(b,{i*15.65f,-j*1.f,-.421f},{.24,.049,.013},TAN,.001);
  }
  divs=48;small=false;
 }
 divs=48;
}

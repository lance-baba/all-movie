const V deskLight(-4.887,1.549,-.582);
// Furnish the ticket booth at working height. The window faces east.
void ticketDesk(){
 M mahogany(0x5b3021,WOODZ),rim(0x967246,OXIDE),bottle(0x153a2c,ENAMEL);
 box({-4.884,.912,0},{.687,.136,2.183},mahogany);
 for(float z:{-.913f,.913f})box({-4.913,.451,z},{.493,.874,.08},darkpost);
 for(int i=0;i<4;i++){
  V p(-4.779,.98+i*.0485,.656);
  unsigned keep=seed;seed=173661+i*278;
  V u=disk(R(-.122,.122));
  Frame s=place(p,u,Y,u.cross(Y));
  M leather(i==2?0x805745:0x303c34,CLAY);
  box({.007,.024,0},{.291,.04,.382},M(0xc1ae7e,CLAY));
  for(float y:{.002f,.046f})box({0,y,0},{.312,.004,.39},leather);
  pipe({-.148,.024,-.194},{-.148,.024,.194},.024,leather,14);
  for(float z:{-.147f,.15f})for(float dz:{-.009f,.009f})pipe({-.148,.024,z+dz},{-.148,.024,z+dz+.004},.025,rim,14);
  for(int k=0;k<22;k++)box({-.139,.005+R(.0,.035),0},{.001,.00039,.381},M(0x82715c,CLAY));
  F=s;seed=keep;
 }
 // Enamel mug, rolled steel lip and an open loop handle.
 V a(-4.94,.98,-.316);
 M enamel(0xd5d3bd,ENAMEL), blue(0x284556,PAINTED);
 pipe(a,a+Y*.115,.055,enamel,48,.057,false);
 pipe(a+Y*.094,a+Y*.097,.055,M(0x502e13,ENAMEL),48);
 ring(a+Y*.115,X,Z,.057,.0038,blue,48);
 V end;
 for(int i=0;i<=26;i++){
  float t=PI*i/26;
  V q=a+V(-.013,.061+.044*cosf(t),-.051-.047*sinf(t));
  if(i)pipe(end,q,.005,enamel,8,.005,false);end=q;
 }
 for(int i=0;i<8;i++){
  V p(-4.86,.9805f+.0011f*i,.045);
  Frame old=place(p,disk(i*.061),Y,disk(i*.061+PI/2));
  box({0,0,0},{.127,.001,.227},M(0xd4bc8b,CLAY));
  for(int j=-5;j<=5;j++)panel({j*.009,.00056,0},X*.0008,Z*.195,M(0x6e4634,PLAIN));
  panel({0,.00057,-.027},X*.12,Z*.003,M(0x8d382c,PLAIN));
  F=old;
 }
 // Oak ticket sorter and brass label holders.
 V org(-4.549,.98,-.841);
 box(org+Y*.239,{.281,.458,.46},mahogany);
 for(int j=0;j<6;j++)for(int k=0;k<3;k++){
  V p=org+V(-.15,.047+.073*j,.137*(k-1));
  box(p,{.035,.066,.13},cedar.scale(.723f+.143f*cosf(k+j)));
  box(p-X*.02,{.005,.032,.067},rim);
  box(p-X*.024,{.005,.024,.052},M(0xcabc91,CLAY));
  pipe(p-X*.025,p-X*.038,.009,rim,10);
 }
 // Pivoting brass arm, hemispherical shade and warm bulb.
 V head=deskLight+Y*.059,base(-4.979,.98,-.902);
 pipe(base,base+Y*.027,.105,black,38,.079);
 pipe(base,base+Y*.523,.016,rim,14);
 pipe(base+Y*.516,head+Y*.093,.013,rim,14);
 oval(base+Y*.515,.029,rim,14);
 pipe(head,head+Y*.115,.028,rim,16);
 for(int i=0;i<13;i++){
  auto r=[](int k){return .024f+.128f*sinf(k*PI/26);};
  auto y=[](int k){return .141f*cosf(k*PI/26)-.072f;};
  pipe(head+Y*y(i),head+Y*y(i+1),r(i),bottle,48,r(i+1),false);
 }
 ring(head-Y*.072,X,Z,.152,.005,rim,54);
 oval(deskLight-Y*.023,{.078f,.034f,.062f},M(0xffc271,WICK),22);
}

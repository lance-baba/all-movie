namespace yard {
void parking(){
 panel({0,-.04,0},X*100,Z*100,M(0x86a749,GROUND));
 panel({0,0,1.64},X*34,Z*11.92,M(0x717073,ASPHALT));
 M white(0xfaf2da,PAINT),black(0x272929),yellow(0xe3a739,PAINT);
 for(int j=-6;j<=6;j++){
  float x=j*2.65;
  panel({x,.001,-4.15},X*2.54,Z*.105,white);
  panel({x,.001,1.105},X*2.54,Z*.094,white);
  panel({x+1.325,.001,-1.52},X*.10,Z*5.35,white);
  if((j%3)==0)panel({x,.001,4.73},X*1.4,Z*.08,white);
  for(float dx:{-.776f,.776f}){
   V p(x+dx,0,-3.31);
   block(p+Y*.08,.56,.08,.143,black,.028);
   for(int q:{-1,1}){
    panel(p+X*(.152*q)+Z*.022+Y*.081,X*.076,Z*.046,yellow);
    panel(p+X*(.152*q)+Z*.058+Y*.067,X*.076,(Z-Y)*.0285,yellow);
    pipe(p+X*(.218*q)+Y*.08,p+X*(.218*q)+Y*.083,.012,iron,8);
   }
  }
 }
 for(int s:{-1,1}){
  for(int j=-31;j<=31;j++) {
   float x=.548*j;
   block({x,.109,s<0?-4.36:7.55},.545,.18,.16,granite.scale(R(.82,1.12)),.009);
   for(int k=0;k<4;k++)block({x,.10,(s<0?-4.44:7.63)+s*(.14+.28*k)},.545,.14,.277,granite.scale(R(.8,1.24)));
   block({x,.206,s<0?-5.6:8.798},.545,.25,.13,sandstone);
  }
  panel({0,.154,s<0?-7.73:10.97},X*35,Z*4.18,M(0x829343,GROUND));
 }
 auto f=place({0,0,-6.36});architecture();F=f;
 seed=15321;
 oldTree({-4.82,.15,-6.8});
 oldTree({4.35,.15,9.9});
 for(int j=-8;j<=8;j++){
  for(int s:{-1,1}){
   float x=j*2.31+R(-.49,.49);
   if(abs(x+(s<0?4.82f:-4.35f))>1.43)tree({x,.13,s<0?R(-9.1,-6.25):R(9.4,11.9)},R(4.61,8.23),j%3?0x588645:0x809345,false);
   tree({s*(9.45+R(.1,3.2)),-.02,1.61*j},R(4.53,7.15),0x70933f,false);
  }
 }
 for(int j=-42;j<=42;j++)for(int s:{-1,1}){
  float x=j*.367f;
  shrub({x,.143,s<0?R(-6.52,-6.14):R(9.22,9.55)},R(.687,1.04),j%3?0x456e36:0x6e8f39);
  for(int k=0;k<3;k++)daisy({x+R(-.16,.16),.151,s<0?-5.79:8.97},R(.23,.44),j%2);
 }
 for(int j=0;j<130;j++){
  float z=R(-4.26,2.13),x=R(-6.,6.);
  if(abs(x)<1.09&&z<.81)continue;
  V p(x,.0021,z),u=disk(R(0,TAU))*R(.04,.083),v=u.cross(Y)*.24;
  M m(j%3?0xbb8431:0x926029);
  for(int s:{-1,1})quad(p,p+u*.39+v*s+Y*.006,p+u+Y*.002,p+u*.45+Y*.003,m);
 }
}
}

namespace farm {
const M clay(0xad4c28,18),mud(0x493224,18),cane(0xc78c47,18),herb(0x42802c,LEAF);
void tomato(V p,float r){
 Frame a=place(p,X*r,Y*r,Z*r);
 grid([](float u,float v){
  float t=u*TAU,k=(v-.5)*PI;
  return disk(t)*(cos(k)*(1+.032*cos(6*t)))+Y*(sin(k)*(.927-.14*powf(v,12)));},M(0xe83419,18).scale(R(.78,1.21)),38,19);
 for(int i=0;i<6;i++){
  V d=disk(i*PI/3),n=Y.cross(d);
  quad(Y*.827,Y*.924+d*.205+n*.091,Y*.821+d*.527,Y*.924+d*.205-n*.091,herb);
 }
 pipe(Y*.755,{.079,1.032,.052},.068,herb,10,.048);
 F=a;
}
void greens(V p,float size,float yaw){
 Frame f=pose(p,yaw,0);
 place({},X*size,Y*size,Z*size);
 oval(Y*.075,{.053,.082,.054},0xe4e6ab,24);
 for(int j=0;j<14;j++){
  V d=disk(j*2.4),n=Y.cross(d);
  float h=R(.152,.213),len=.053+.004*j;
  auto leaf=[&](float u,float t){
   float b=u*2-1,w=sin(PI*t);
   return Y*(h*t+.011*t*sin(8*b+j))+d*(.014+len*t*t+.017*w*abs(b))+n*(b*(.009+.046*w));};
  grid(leaf,M(j%2?0x709d2c:0x408039,LEAF).scale(R(.74,1.14)),12,14);
  stroke3(leaf(.5,0),leaf(.5,.456)-d*.021,leaf(.5,.92),.009,0xd9e99e,.0007);
 }
 F=f;
}
void basket(V p,float yaw){
 Frame a=pose(p,yaw,0);seed=116;
 auto r=[](float t,float y,float bias=0){return V((.184+.226*y+bias)*cos(t),y,(.141+.189*y+bias)*sin(t));};
 pipe({},Y*.017,.136,cane,52);
 for(int j=0;j<64;j++){
  float angle=TAU*j/64;pipe(r(angle,.002),r(angle,.181),.0047,cane.scale(.71),7);
  tri({},r(angle,0),r(angle+TAU/64,0),cane);
 }
 for(int j=0;j<16;j++){
  grid([&](float u,float v){float t=u*TAU;return r(t,.001+.0109*j+.0106*v,.0048*cosf(32*t+PI*j));},cane.scale(R(.73,1.25)),320,1);
 }
 for(float h:{.007f,.174f,.183f})suv::trace([&](float t){return r(t*TAU,h);},.007,cane,88);
 for(int s:{-1,1})for(float extra:{.0f,.009f,.018f})
  suv::trace([&](float t){return V(s*(.217+.031*sin(PI*t)+extra*.5),.178+(.065+extra)*sin(PI*t),.081*cos(PI*t));},.0056,cane.scale(.76),44);
 for(int i=-1;i<=1;i++)for(int j:{-1,1})tomato({i*.112,.071,.056*j},.055);
 for(int i=-1;i<=1;i++)tomato({i*.109,.158,.082},.054);
 for(int i=-1;i<=1;i++)greens({i*.112,.116,-.051},i==1?.83:.91,i*.73);
 F=a;
}
void pot(V p){
 Frame a=place(p);seed=459;
 pipe({},Y*.147,.109,clay,52,.142);
 pipe(Y*.139,Y*.171,.15,clay,66);
 ring(Y*.152,X,Z,.149,.003,cane,76);
 pipe(Y*.171,Y*.175,.137,mud,64);
 for(int j=0;j<160;j++){
  V b=disk(R(0,TAU))*R(.008,.131);
  oval(b+Y*.174,V(.006,.003,.005),mud.scale(R(.47,2)),6);
 }
 for(int i=0;i<18;i++){
  V b=disk(i*2.39996)*(.024*sqrt(i))+Y*.171;
  float h=R(.06,.095);
  pipe(b,b+Y*h,.007,0xe5ebae,10,.0052);
  for(int j=0;j<4;j++){
   float l=R(.127,.291);
   V d=disk(R(0,TAU)),top=b+d*R(.033,.115)+Y*(h+l);
   stroke3(b+Y*(h*.73),b+Y*(h+l*.91),top,.0056,M(j%2?0x417421:0x679629,LEAF).scale(R(.56,1.26)),.0008,14);
  }
 }
 F=a;
}
}

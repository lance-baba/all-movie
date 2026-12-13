void view(int which){
 eye={-2.21,.724,10.374};target={.29,2.21,-4.927};fov=93;shift=.035;
 if(which==1){eye={3.644,1.362,8.34};target={-1.87,3.78,-5.86};fov=86;shift=.013;}
 if(which==2){eye={-.81,.43,.94};target={1.92,1.113,-4.74};fov=67;shift=.006;}

}
void litter(V a,float w){
 float r=R(.03,.108)*w;V x=disk(R(0,TAU)),z=x.cross(Y);
 M m=M(mix(rgb(0x762503),rgb(0xf6af20),R()),herb).scale(R(.31,.83));
 pipe(a-x*r*.17,a-x*r*.65,.00074,M(0x693619),4);
 blade(a-x*r*.17,x*r*1.175,z*r*1.12,m,2);
}
void terrace(){
 box({0,-.45,-1},{65,.55,74},M(0x30291b,ROCK));
 panel({0,.018,0},X*25,Z*26,M(0x22332a,WATER));
 // Fractured flagstones subside toward the path taken by the runoff.
 for(int z=-7;z<=12;z++){
  float depth=z*.864f;
  float x=-9.8;
  while(x<9.85){
   float width=R(.68,1.81);
   float u=x+width/2;x+=width;
   float dist=abs(u-.49f*sinf(depth*1.13)+.55f);
   float y=.038f+R(-.023,.028)+.052f*sinf(depth*1.18f+u)-.112f*remap(2.4,.85,dist);
   if(abs(u)>3.9)y+=R(0,.12);
   if(y<-.019&&R()<.68)continue;
   auto old=place({u,y,depth});
   block({0,-.111,0},{width-.023f,.22,.834},M(0x726655,paving).scale(R(.51,1.28)),R(.019,.061));
   if(y>.032)for(int i=0,n=int(R(0,12));i<n;i++)litter({R(-.42,.42)*width,.011,R(-.38,.38)},R(.37,.88));
   F=old;
  }
 }
 for(int i=0;i<6;i++){
  float y=.161f+i*.154f;
  float x=-5.42;
  while(x<5.42){
   float w=R(.85,1.87);
   block({x+w*.5f,y-.116f,-5.71f-i*.536f},{w-.014f,.22f,.556f},limestone(),.026);
   for(int j=0;j<8;j++)litter({x+R(.07,.91)*w,y+.008,-5.71f-i*.536f+R(-.22,.22)},.744);
   x+=w;
  }
 }
 box({0,.369,-10.6},{10.85,1.1,3.93},M(0x877b66,paving));
 for(int k=0;k<1820;k++){
  float z=R(-5.5,10.31),x=R(-7,7);
  if(abs(x)<1.81&&R()<.93)continue;
  if(abs(x)<3&&R()<.68)continue;
  float r=R(.03,.31)*R(.084,1.15);
  oval({x,R(.012,.078),z},{r,.73f*r,r*.76f},limestone(.69),12,.21);
 }
 for(int j=0;j<88;j++){
  int s=j%2?1:-1;
  V p(R(3.46,6.68)*s,R(.06,.27),R(-5.6,7.36));
  V x=disk(R(0,TAU)),z=x.cross(Y);
  Frame q=place(p,x,(Y+z*R(-.67,.67)).unit(),z);
  block({},{R(.236,.933),R(.195,.621),R(.274,.667)},limestone(),.073);
  F=q;
 }
 // River bed is covered by cobbles at different depths.
 for(int i=0;i<4720;i++){
  float r=R(.022,.179);
  V p(R(-3.15,3.15),R(-.196,-.102),R(-5,11));
  oval(p,{r,.457f*r,r*.746f},M(mix(rgb(0x29241d),rgb(0x725438),R()),paving),8,.13);
 }
 for(int t=0;t<68;t++){
  float z=R(-5.05,11.2);
  V a(R(-2.175,1.746),.0202,z);
  for(int i=0,n=int(R(2,29));i<n;i++)litter(a+V(R(-.45,.45),0,R(-.22,.22)),R(.34,.83));
 }
}
void setup(){
 view(0);sun=V(-.885,.849,-.826).unit();exposure=.946;
 ruins();seed=19114;terrace();
 seed=202912;maple({3.532,.114,-1.19});
 seed=88734;wood();
 for(int i=0;i<365;i++){
  V p(R(-23,23),R(-1,.13),R(-42,-21));
  oval(p,{R(1.01,3.27),R(.43,1.54),R(1.03,2.69)},M(0x3c5023,velvet),12,.119);
  leaves(p+Y*2,2.5,203,false);
 }
 for(int i=0;i<32;i++){
  V p(R(-24,22),-.32,R(-47,-29));
  V q=p+Y*R(6.18,18)+X*R(-2,2);
  pipe(p,q,R(.24,.58),trunk,11,.09);
  unsigned prev=seed;
  forkTip(q,Y*3.4f+ball()*.912,.09f,5);
  seed=prev;
  for(int j=0;j<12;j++){
   V e=q+ball()*R(1.5,4.3);V start=q-Y*R(1,4);
   pipe(start,e,.057,trunk,5,.016);
   unsigned branch=seed;
   forkTip(e,(e-start).unit()*.87+Y*.63,.017,3);
   seed=branch;
   leaves(e,2,315,false);
  }
 }
 // Break up the outer silhouette with a third layer beyond the aisles.
 for(int sign:{-1,1})for(int i=0;i<33;i++){
  V p(R(19,35)*sign,-.21,R(-39,7));
  V q=p+Y*R(7.18,17)+Z*R(-1.88,1.7);
  pipe(p,q,R(.24,.62),trunk,9,.097);
  unsigned prev=seed;
  forkTip(q,Y*3.4f+ball()*.912,.096f,5);
  seed=prev;
  for(int j=0;j<9;j++){
   V from=q-Y*R(1,8);
   V e=from+ball()*R(1.71,3.6)+Y*2.3;pipe(from,e,.087,trunk,6,.016);
   leaves(e,2.314,171,false);
  }
  for(int j=0;j<6;j++)leaves(p+ball()*1.4+Y*1.82,2.67,317,false);
 }
 seed=2107;
 for(int i=0;i<32;i++){
  int s=i%2?1:-1;
  float z=R(-10.98,6);
  if((s<0&&z>-2.34&&z<3.32)||(s>0&&z>2.72))continue;
  for(int j=0;j<7;j++)ivy({s*R(4.68,4.78),8.57,z+R(-.38,.38)},R(1.1,5.19));
 }
 for(int i=0;i<64;i++)
  ivy({(i%2?1:-1)*R(3.58,5.51),R(9.2,11.8),-11.015},R(.64,6.51));
 for(int i=0;i<9;i++){
  float x=(i%2?1:-1)*R(2.33,4.53);
  for(int j=0;j<10;j++)ivy({x+R(-.46,.46),5.21,-11.49},R(.38,3.51));
 }
 for(int i=0;i<148;i++){
  V a(R(2.64,7.78)*(i%2?1:-1),.054,R(-5.52,7.61));
  fern(a,R(.353,1.12));
 }
 for(int i=0;i<2261;i++){
  float x=R(-9.6,9.4),z=R(-6,7.84);
  if(abs(x)<2.3)continue;
  grass({x,.031,z},R(.08,.431));
 }

 // Rooted creepers crawl across the parapets and turn down at eroded sills.
 for(int j=0;j<54;j++){
  int sign=j%2?1:-1;
  V p(sign*R(5.62,9.61),5.911,-11.638);
  for(int k=0;k<4;k++)ivy(p+X*R(-.2,.21),R(.45,3.76));
 }
 for(int j=0;j<39;j++){
  float z=R(-11.1,7.2);
  V p((j%2?-1:1)*9.565f,6.47,z);
  for(int k=0;k<4;k++)ivy(p+Z*R(-.21,.21),R(.41,3.21));
 }

 seed=1797;
 // Broad low vegetation interrupts the lower walls, distinct from step moss.
 for(int j=0;j<339;j++){
  float x=R(3.94,9.92)*(j%2?1:-1);
  V p(x,R(.17,.53),R(-11.99,7.4));
  float h=R(.33,.828);
  if(p.z>4.78&&abs(x)<5.7)continue;
  for(int k=0;k<9;k++){
   V u=disk(k*2.39f);
   V a=p-Y*.534f,b=p+u*h*R(.38,.822)+Y*h*R(.33,1.01);
   pipe(a,b,.007,trunk,5,.003);
   for(int j=0;j<19;j++){
    V d=disk(j*2.39f)*R(.066,.199);
    V stem=a+(b-a)*R(.4,1.01);
    petal(stem,d+Y*R(-.064,.122),d.cross(Y)*R(.22,.51),M(0x536725,LEAF).scale(R(.426,1.08)));
   }
  }
 }
 // Loose leaf rafts come to rest near the margins.
 for(int j=0;j<17;j++){
  V p(R(-1.53,1.68),.02,R(4.3,8.85));
  for(int n=0;n<18;n++)litter(p+X*R(-.27,.28)+Z*R(-.16,.16),R(.46,.93));
 }

 // The broken end of the aisle has one surviving capstone.
 for(int i=0;i<18;i++){
  float z=R(2.87,3.413);
  ivy({-4.48,4.659,z},R(.62,3.019));
 }
 for(int i=0;i<29;i++){
  float x=R(-4.75,-3.64);
  ivy({x,11.69,-10.964},R(1.11,6.25));
 }

 seed=5191;
 // A lower band of the forest carries fine branches, not just silhouettes.
 for(int i=0;i<69;i++){
  V p(R(-19,19),-.37,R(-35,-19));
  V a=p+Y*R(1.3,4.76)+ball()*.4f;
  pipe(p,a,.085,trunk,7,.042);
  for(int j=0;j<5;j++){
   V v=disk(j*2.4f+i)*R(.41,1.2)+Y*R(.34,1.64);
   forkTip(a,v,.035,3);
   leaves(a+v*1.36,1.42,276,false);
  }
 }
}

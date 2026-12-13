void view(int which){
 eye={-2.21,.724,10.374};target={.29,2.21,-4.927};fov=93;shift=.035;
 if(which==1){eye={3.644,1.362,8.34};target={-1.87,3.78,-5.86};fov=86;shift=.013;}
 if(which==2){eye={-.81,.43,.94};target={1.92,1.113,-4.74};fov=67;shift=.006;}

}
void setup(){
 view(0);sun=V(-.885,.849,-.826).unit();exposure=.946;
 ruins();seed=19114;
 box({0,-.45,-1},{65,.55,74},M(0x30291b,ROCK));
 panel({0,.018,0},X*25,Z*26,M(0x22332a,WATER));
 box({0,.369,-10.6},{10.85,1.1,3.93},M(0x877b66,paving));
 land();collar();settle();scree();shoreField();
 seed=896;flora();
 seed=2538;jetsam();verge();
 seed=937; cushions();climber(2.09f);climber(3.07f);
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

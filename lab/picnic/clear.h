// Scene measurements in metres. Static probes only, not a character simulation.
int inspect(int take){
 using namespace picnic;
 commit();
 int errs=0,count=0;
 printf("state %d\n",take);
 auto clear=[&](V a,V b){
  float l=(b-a).len();
  if(blocked(a,(b-a).unit(),l)){
   if(errs<6)printf("occluded %.4f %.4f %.4f\n",a.x,a.y,a.z);
   errs++;
  }
  count++;
 };
 auto contact=[&](V a,float expect){
  RTCRayHit h{};h.ray=ray(a,-Y,.12);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&h);
  if(h.hit.geomID==RTC_INVALID_GEOMETRY_ID||abs(a.y-h.ray.tfar-expect)>.00046f){printf("miss at %.4f %.4f %.4f, distance %.6f\n",a.x,a.y,a.z,h.ray.tfar);errs++;}
 };
 if(take!=1){
  // Across the mat, above the seams, with a 62 cm by 68 cm seat on each side.
  for(int side:{-1,1})for(int j=0;j<=12;j++)for(int k=0;k<=13;k++){
   V p((.402+j*.0517)*side,.038,-.109+.0523*k);
   clear(p,p+Y*1.09);
  }
  printf("two sitting zones %d vertical probes\n",count);
  count=0;
  for(int side:{-1,1})for(int j=0;j<=6;j++)for(int k=0;k<=8;k++){
   V from(.559*side,.247+.018*k,.047+.025*j);
   V to=boxAt(side)+V(.039*side,.097+.009*k,(j-3)*.012);
   clear(from,to);
  }
  printf("paired approaches above boxes %d lines\n",count);
 }
 if(take==2){
  int pts=0;
  for(int j=-8;j<=8;j++)for(int k=-6;k<=6;k++){
   contact({.104*j,.063,.1*k},top);pts++;
  }
  printf("flat mat %d points\n",pts);
 }
 if(take==3||take==4||take==0){
  for(int s:{-1,1})for(int t:{-1,1}){
   V a=bag+V(.169*s,.002,.09*t);contact(a,top);
   clear(a,a+Y*.009);
  }
  printf("bag base 4 points\n");
 }
 if(take==0||take==4){
  for(int s:{-1,1}){
   for(int a:{-1,1})for(int b:{-1,1}){
    V p=boxAt(s)+V(.058*a,.002,.026*b);contact(p,top);clear(p,p+Y*.006);
    if(take==0){
     p=lidAt(s)+V(.059*a,.002,.025*b);contact(p,top);clear(p,p+Y*.005);
    }
   }
  }
  // Stay above the tracer near plane (0.6 mm). Read the cup base from two heights.
  contact(thermos+Y*.002,top);contact(thermos+Y*.003,top);
  // Visible food must fit below the underside of the shut lid.
  int rays=0;
  for(int s:{-1,1})for(int i=-5;i<=5;i++)for(int k=-3;k<=3;k++){
   V p=boxAt(s)+V(i*.015,.073,k*.016);
   clear(p-X*.006,p+X*.006);
   rays++;
  }
  printf("under lids at height .073 %d lines\n",rays);
 }
 printf("errors %d\n",errs);
 return errs?1:0;
}

// Finite geometric probes for the set used by the gallery.
int inspect(int take){
 using namespace suv;
 commit();int errs=0;
 auto distance=[&](V p,V d,float mx){
  RTCRayHit h{};h.ray=ray(p,d,mx);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&h);
  return h.hit.geomID==RTC_INVALID_GEOMETRY_ID?mx:h.ray.tfar;};
 printf("state %d\n",take);
 for(float x:{-.797f,.797f})for(float z:{-.119f,-2.901f}){
  V p(x,-.022,z);float y=distance(p,Y,.24)-.022;
  float side=distance({x+.165f,.021,z},-Y,.1);
  // nearest hit from below is the coincident road. Probe the rubber 10 mm above the contact.
  float tyre=distance({x,.010f,z+.204f},-Z,.35f);
  printf("wheel %.3f %.3f road %.5f tyre depth %.5f\n",x,z,y,tyre);
  if(abs(y)>.0002||tyre>=.186||abs(side-.021)>.002)errs++;
 }
 int cnt=0;
 for(float z:{1.49f,1.87f,2.17f})for(int j=0;j<=35;j++){
  if(blocked({-.94f,.044f+.051f*j,z},X,1.88f))errs++;cnt++;}
 printf("rear aisle %d lines\n",cnt);
 float mn=5,mx=0,rz=0;
 for(int j=0;j<=160;j++){
  float angle=up*j/160.f;
  float d=(lifted({.587,1.478,.309},angle)-V(.647,.966,.552)).len();
  mn=min(mn,d);mx=max(mx,d);
  rz=max(rz,lifted({0,.686,.718},angle).z);
 }
 printf("strut %.4f..%.4f  rear tip max z %.4f\n",mn,mx,rz);
 if(mn<.412||mx-mn>.393||rz>1.46)errs++;
 if(take==3){
  cnt=0;
  for(int j=-4;j<=4;j++)for(int k=0;k<7;k++){
   float x=j*.115,z=-.304+.106*k;
   if(abs(.7-distance({x,.7,z},-Y,.081)-floorY)>.0005)errs++;
   cnt++;
  }
  printf("floor %d points\n",cnt);cnt=0;
  for(int j=-5;j<=5;j++)for(int k=0;k<12;k++){
   if(blocked({.1*j,.718+.053*k,1.47},-Z,1.70))errs++;cnt++;}
  printf("loading path %d lines\n",cnt);
 }
 if(take==0||take==4||take==5){
  V p=take==4?V(-.219,0,.253):V(.243,0,.245);
  for(int i:{-1,1})for(int j:{-1,1}){
   V a=p+V(.185*i,.676,.114*j);
   if(abs(distance(a,-Y,.021)-.002)>.00025)errs++;
   if(distance(a,Y,.021)>.019)errs++;
  }
  printf("bag bottom 4 probes\n");
 }
 printf("errors %d\n",errs);
 return errs?1:0;
}

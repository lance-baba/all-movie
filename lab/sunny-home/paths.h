// A horizontal clearance screen, not a skeletal animation or navigation mesh.
bool freeLine(V o,V e){
 float length=(e-o).len();
 RTCRayHit h{};h.ray=ray(o,(e-o).unit(),length,3);h.hit.geomID=RTC_INVALID_GEOMETRY_ID;
 rtcIntersect1(world,&h);
 return h.hit.geomID==RTC_INVALID_GEOMETRY_ID;
}
bool walk(const char* name,vector<V> route){
 int n=0,hit=0;V first;
 for(int k=1;k<route.size();k++){
  V a=route[k-1],b=route[k];
  int steps=ceil((b-a).len()/.04f);
  for(int i=0;i<=steps;i++){
   V p=mix(a,b,float(i)/steps);
   for(float y:{.08f,.32f,.49f,.726f,.93f,1.29f,1.548f,1.78f}){
    V q=p+Y*y;
    for(int j=0;j<16;j++){
     if(!freeLine(q,q+turn(j*TAU/16)*.294)){
       if(!hit)first=q;
       hit++;
     }n++;
    }
   }
  }
 }
 printf("%s rays %d hits %d location %.3f %.3f %.3f\n",name,n,hit,first.x,first.y,first.z);
 return !hit;
}
int checkWalk(){
 commit();
 V hall(.465,0,-1.02),start(.463,0,3.772);
 bool ok=walk("door-lounge",{start,hall,{1.641,0,-1.29},{2.684,0,-1.613}});
 ok&=walk("dinner-stove",{hall,{-1.54,0,-.922},{-1.54,0,-1.613},{-2.916,0,-1.675},{-2.916,0,-4.87}});
 ok&=walk("laundry",{hall,{-1.487,0,-.44},{-1.401,0,.713},{-3.579,0,.713},{-3.62,0,1.842},{-4.431,0,2.525}});
 ok&=walk("bedroom",{start,{.465,0,.309},{2.475,0,.308},{2.557,0,1.392},{3.736,0,1.481}});
 ok&=walk("vanity",{start,{.495,0,2.355},{-1.817,0,2.355}});
 bool clear=freeLine({-2.89,1.59,-4.735},{-3.19,1.13,-.37});
 printf("kitchen-table %d\n",int(clear));ok&=clear;
 clear=freeLine({2.83,1.6,-1.632},{-2.261,1.161,-.71});
 printf("lounge-table %d\n",int(clear));ok&=clear;
 return ok?0:2;
}

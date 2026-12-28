// Verify the current meshes. These finite samples don't certify motion.
int inspect(int take){
 commit();int failures=0;
 auto height=[&](V p,float dist,int kind){
  RTCRayHit r{};r.ray=ray(p,-Y,dist);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&r);
  if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID||sets[r.hit.geomID].mat[r.hit.primID].k!=kind)failures++;
  return p.y-r.ray.tfar;
 };
 for(int k:{-1,1})for(int j:{-1,1}){
  float top=height({k*.772,.071,j*.204},.09,CAST);
  float path=height({k*.825,.071,j*.204},.09,BLOCK);
  printf("foot %d %d  gap %.6f m\n",k,j,top-.018f-path);
  if(abs(top-.018f-path)>.0003)failures++;
 }
 for(int j=-2;j<=2;j++) for(float x:{-.65f,-.42f,-.17f,.72f}){
  float y=height({x,.451,.096*j},.023,TEAK);
  if(abs(y-.44f)>.0002)failures++;
 }
 int walked=0,seated=0;
 auto space=[&](V a,V b,int &count){
  count++;V v=b-a;
  if(blocked(a,v.unit(),v.len()))failures++;
 };
 for(float y:{.04f,.21f,.61f,1.15f,1.84f})for(int j=0;j<=24;j++){
  V p(-3.9,y,1.32+.05*j);space(p,p+X*7.8,walked);
 }
 if(take==1){
  for(float x:{-.412f,.412f})for(float h=.448;h<=1.34;h+=.025)
   for(float z=-.175;z<.164;z+=.022)space({x-.24,h,z},{x+.24,h,z},seated);
  for(float x:{-.412f,.412f})for(float y=.038;y<.546;y+=.025)
   for(float z=.248;z<.668;z+=.022)space({x-.24,y,z},{x+.24,y,z},seated);
 }
 printf("take %d, seat samples 20, walking rays %d, empty-seat rays %d, failures %d\n",take,walked,seated,failures);
 return failures?2:0;
}

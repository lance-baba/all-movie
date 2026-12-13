// Measure only samples visible at t-1, t and t+1 in this static, rigid set.
// Thin detail and moving specular images are intentionally not inferred.
int matches(){
 FILE *file=fopen("matches.bin","wb");if(!file)return 1;
 auto hit=[](const Rig& c,int x,int y){
  V v=(c.f+(c.a*((x+.5f)/H-1)+c.b*(.5f+shift-(y+.5f)/H))*c.h).unit();
  RTCRayHit r{};r.ray=ray(c.o,v);r.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&r);
  if(r.hit.geomID==RTC_INVALID_GEOMETRY_ID)return V();
  int k=sets[r.hit.geomID].mat[r.hit.primID].k;
  if(k==GLASS||k==WATER||k==MIRROR||k==FARGLASS||k>=TYPE)return V();
  return c.o+v*r.ray.tfar;
 };
 for(int t:{8,19,30,41,52}){
  Rig center=camera(t);
  for(int y=3;y<H-3;y+=5)for(int x=3;x<W-3;x+=5){
   V p=hit(center,x,y);
   if(!p.dot(p))continue;
   float coords[7]={float(t),float(x),float(y)};
   bool valid=true;
   for(int i=0;i<2;i++){
    Rig c=camera(t+2*i-1);
    V v=p-c.o;float z=c.f.dot(v);
    float u=H-.5f+c.a.dot(v)*H/(z*c.h),w=H*(.5f+shift)-.5f-c.b.dot(v)*H/(z*c.h);
    if(u<0||u>=W-1||w<0||w>=H-1){valid=false;break;}
    coords[3+2*i]=u;coords[4+2*i]=w;
    for(int j=0;j<4;j++){
     V a=hit(c,int(u)+j%2,int(w)+j/2);
     if(!a.dot(a)||abs(c.f.dot(a-p))>.004f+.008f*z){valid=false;break;}
    }
    if(!valid)break;
   }
   if(valid&&fwrite(coords,sizeof(float),7,file)!=7)return 2;
  }
 }
 fclose(file);return 0;
}

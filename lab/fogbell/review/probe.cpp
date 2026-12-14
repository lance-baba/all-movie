// Only geometry and clocks. No image sampling, materials or film outputs.
#include "set.inc"
#include "geometry.h"
#include "camera.cpp"
int main(){
 setUp();loadBakedFaces();commit();
 int id,a,b;
 while(scanf("%d%d%d",&id,&a,&b)==3){
  for(int t=a;t<=b;t++){
   auto sample=atFrame(t,a,b,id);
   auto c=sample.cam;
   float nearest=9999.f;
   for(int x=-16;x<=16;x++)for(int y=-8;y<=8;y++){
    V r=(c.f+(c.r*x+c.b*y)*(c.h/16)).unit();
    Hit h;if(h.find(c.origin,r,500))nearest=min(nearest,h.t);
   }
   for(int az=0;az<32;az++)for(int el=-7;el<=7;el++){
    V r=(disk(az*TAU/32)+Y*tanf(PI*el/14.1f)).unit();
    Hit h;if(h.find(c.origin,r,2.0))nearest=min(nearest,h.t);
   }
   printf("%d %d %.6f %.5f %.6f %.6f %.6f %.6f %.6f %.6f\n",t,id,sample.seconds,nearest,rain,seaFog,solarShare,blink[0],blink[1],flash);
  }
 }
 return 0;
}

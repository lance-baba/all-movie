// Outdoor adaptation of lib/v10rc/camera.h @ c769425.
// Same stratified pupil, surface samples in linear light. No temporal history.
#include "guide.h"
void capture(int W,int S,const char*file,int cam){
 bool phone=cam==4||cam==5||cam==6||cam==9||cam==12;
 int H=phone?W*16/9:W/2;
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float scale=tanf(fov*PI/360),aperture=(flags&64)?0:cam==3?.0065:cam==5?.0042:cam==4?.002:cam==6?.003:cam==13?.0037:.0023;
 vector<unsigned char> pixels(W*H*3);
 vector<Lighting> points(W*H);
 #pragma omp parallel for schedule(dynamic,2)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V c;
  for(int k=0;k<S;k++)for(int h=0;h<S;h++){
   seed=((1+i+j*W)*3173197103u)^((k*S+h+1)*2647529111u);R();R();
   float u=2*((i+(k+R())/S)/W)-1,v=(H-2*(j+(h+R())/S))/W+shift;
   V d=(f+(a*u+b*v)*scale).unit(),start=eye;
   if(aperture>0){
    unsigned keep=seed;
    float angle=TAU*((h+R())/S+k*.618034);
    float radius=sqrtf((k+R())/S)*aperture;
    V offset=(a*cosf(angle)+b*sinf(angle))*radius;
    start=start+offset;d=(d*((target-eye).len()/d.dot(f))-offset).unit();seed=keep;
   }
   points[j*W+i].add(start,d);
   V s=shade(start,d);
   c=c+V(min(s.x,12.f),min(s.y,12.f),min(s.z,12.f));
  }
  points[j*W+i].raw=c;
 }
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V c=gather(points,i,j,W,H);
  float x=(i+.5f)*2/W-1,y=.5f-(j+.5f)/H;
  c=c*V(1.045,1,.962)*(exposure*(1-.104*(x*x+y*y))/(S*S));
  // Compress the sunlit highlights in linear light. Keep the hue.
  float peak=max(c.x,max(c.y,c.z));
  if(peak>.42f)c=c*((.42f+(peak-.42f)/(1+.61f*(peak-.42f)))/peak);
  c=c*1.064f;
  int q=(j*W+i)*3;
  for(float v:{c.x,c.y,c.z})pixels[q++]=clamp(int(255*powf(sat(film(v)),.4545f)+.5f),0,255);
 }
 FILE*out=fopen(file,"wb");if(!out)exit(7);
 fprintf(out,"P6\n%d %d\n255\n",W,H);fwrite(pixels.data(),1,pixels.size(),out);fclose(out);
}

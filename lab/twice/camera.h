void camera(int side){
 if(setID==1){
  eye={.82f+side*.83f,1.32f+side*.46f,2.55};target={.209,.475,.089};fov=40;aperture=.024;exposure=.71;
 }else streetCamera(side);
}
#include "optics.h"
void expose(int W,int S,const char* file){
 int H=W/2;if(W%8||S<1)exit(6);
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float scale=tanf(fov*PI/360);
 vector<unsigned char> pixels(W*H*3);
 vector<V> linear(W*H);

 #pragma omp parallel for schedule(dynamic,2)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V c;
  float t=0;
  for(int k=0;k<S;k++)for(int h=0;h<S;h++){
   seed=((1+i+j*W)*3173197103u)^((k*S+h+1)*2647529111u);R();R();
   float u=(2*((i+(k+R())/S)/W)-1),v=.5f-(j+(h+R())/S)/H+shift;
   V d=(f+(a*u+b*v)*scale).unit();
   V start=eye;
   if(aperture>0&&!(flags&64)){
    unsigned keep=seed;
    float angle=TAU*((h+R())/S+k*.618034);
    float radius=sqrtf((k+R())/S)*aperture;
    V offset=(a*cosf(angle)+b*sinf(angle))*radius;
    start=start+offset;
    d=(d*((target-eye).len()/d.dot(f))-offset).unit();
    seed=keep;
   }
   float l;c=c+clampV(incoming(start,d,l),0,16);
   t+=min(30.f,l);
  }
  c=c/(S*S);
  float x=(2*(i+.5f)/W-1),y=.5f-(j+.5f)/H+shift;
  if(!cloudy()&&!(flags&16)){
   seed=(1+i+j*W)*11715491u;
   c=c+dust((f+(a*x+b*y)*scale).unit(),t/(S*S));
  }
  linear[j*W+i]=c*(exposure*(1-.256f*(x*x+2*y*y)));
 }
 scatter(linear,W,H);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V c=linear[j*W+i];
  float l=lum(c);
  c=mix(V(l),c,.888f);
  c=V(film(c.x),film(c.y),film(c.z));
  c=mix(V(lum(c)),c,1.04f);
  seed=(1+i+j*W)*2816233471u;float grain=(R()+R()-1)*2;
  int k=(j*W+i)*3;
  for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(255*powf(sat(v),.4545f)+grain+.5f),0,255);
 }
 auto out=fopen(file,"wb");if(!out)exit(7);
 fprintf(out,"P6\n%d %d\n255\n",W,H);fwrite(pixels.data(),1,pixels.size(),out);fclose(out);
}

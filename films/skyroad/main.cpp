#include "core.h"
#include "life.h"
#include "runner.h"
#include "details.h"
#include "home.h"
#include "realm.h"
#ifdef FOREST_FOCUS
#include "forest-focus.h"
#endif
void draw(int W,int S){
 int H=W/2;
#ifdef FOREST_FOCUS
 vector<V> farColor(W*H);
 vector<float> coverage(W*H);
#endif
 vector<V> pix(W*H),bloom(W*H/16),tmp(bloom.size());
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 V c;
 for(int k=0;k<S;k++){
 float h=(k+.5)/S-.5,g=((i+j)&1)?-h:h;
 if(S==4){h=.25*((k&1)*2-1);g=.25*((k/2)*2-1);}
 float u=(2*(i+h+.5f)-W)/W,v=(H-2*(j+g+.5f))/W;
 V rayD=(dirV+(rightV*u+upV*v)*fov).unit();
 V a=raycolor(eye,rayD);a=V(min(a.x,15.f),min(a.y,15.f),min(a.z,15.f));c=c+a;
#ifdef FOREST_FOCUS
 if(distant){farColor[j*W+i]=farColor[j*W+i]+a/S;coverage[j*W+i]+=1.f/S;}
#endif
 }
 pix[j*W+i]=c/S;
 }
#ifdef FOREST_FOCUS
 distantFocus(W,H,pix,farColor,coverage);
#endif
 int w=W/4,h=H/4;
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 V c=pix[j*W+i];int p=j/4*w+i/4;
 bloom[p]=bloom[p]+c*(sat((max({c.x,c.y,c.z})-.84f)*.78f)/16);}
 for(int n:{2,5,11}){
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 V c;for(int k=-n;k<=n;k++)c=c+bloom[j*w+clamp(i+k,0,w-1)];
 tmp[j*w+i]=c/(2*n+1);}
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
 V c;for(int k=-n;k<=n;k++)c=c+tmp[clamp(j+k,0,h-1)*w+i];
 bloom[j*w+i]=bloom[j*w+i]*.42+c*(.58/(2*n+1));}}
 vector<unsigned char> buf(W*H*3);
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
 float x=(2.f*i-W)/W,y=(2.f*j-H)/H;
 int ix=j*W+i,a=min(w-2,i/4),b=min(h-2,j/4);
 V l=mix(mix(bloom[b*w+a],bloom[b*w+a+1],(i%4)*.25f),mix(bloom[b*w+w+a],bloom[b*w+w+a+1],(i%4)*.25f),(j%4)*.25f);
 V c=(pix[ix]+l*(scene==1?.62:.31))*exposure*(1-.317*x*x-.162*y*y);
 c=V(film(c.x),film(c.y),film(c.z));float gray=c.dot({.24,.67,.09});c=mix(V(gray),c,.895f);
 int pos=ix*3;
 for(float a:{c.x,c.y,c.z})buf[pos++]=int(255*sqrtf(sat(a))+.49f);}
 fwrite(buf.data(),1,buf.size(),stdout);
}
int main(int argc,char**argv){
 scene=atoi(argv[1]);int W=atoi(argv[2]),S=atoi(argv[3]),stride=atoi(argv[4]);
 seed=5439;double start=omp_get_wtime();
 if(scene==0)home();else buildRealm();
 commit();dev=rtcNewDevice("threads=2");
 for(int i=argc>5?atoi(argv[5]):0;i<(argc>6?atoi(argv[6]):durations[scene]*24);i+=stride){
 if(actors){rtcReleaseScene(actors);actors=nullptr;}
 swap(sets[0],sets[2]);sets[0].tri.clear();sets[0].mat.clear();
 T=i/24.f;seed=716;flash=0;
 if(scene==0)first(T);else fly();
 swap(sets[0],sets[2]);motion();draw(W,S);
 if(!(i%24))fprintf(stderr,"%d %.2fs\n",i,omp_get_wtime()-start);}
 return 0;
}

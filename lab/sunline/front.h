#include "sunpath.h"
// Ray-marched marine stratocumulus. Coordinates in km, radiance in linear RGB.
// One advected field serves skylight, solar occlusion, shafts and reflections.
namespace front {
float erosion[128*128*128];
bool ready=false;
V down,crosswind;
float seconds,opening,tempest,breakup,humid;
void initialize(){
 if(ready)return;
 down=V(sun.x,0,sun.z).unit();crosswind=down.cross(Y);
 #pragma omp parallel for schedule(static)
 for(int z=0;z<128;z++)for(int y=0;y<128;y++)for(int x=0;x<128;x++){
  V p=V(x,y,z)/16.f;
  float h=0;
  for(int j=0;j<4;j++){
   int m=(8<<j)-1;int ix=p.x,iy=p.y,iz=p.z;
   auto row=[&](int a,int b){
    float *q=fieldNoise+(((b&m)*128+(a&m))*128);
    return mix(q[ix&m],q[(ix+1)&m],smooth(p.x-ix));
   };
   float n=mix(mix(row(iy,iz),row(iy+1,iz),smooth(p.y-iy)),mix(row(iy,iz+1),row(iy+1,iz+1),smooth(p.y-iy)),smooth(p.z-iz));
   h+=(1-abs(2*n-1))*(j==0?.492f:j==1?.281f:j==2?.152f:.075f);
   p=p*2.f;
  }
  erosion[x+128*(y+128*z)]=h;
 }
 ready=true;
}
float details(V p){
 int a=floor(p.x),b=floor(p.y),c=floor(p.z);float u=p.x-a,v=p.y-b,w=p.z-c;
 auto row=[&](int j,int k){
  float *q=erosion+(((k&127)*128+(j&127))*128);
  return mix(q[a&127],q[(a+1)&127],u);
 };
 return mix(mix(row(b,c),row(b+1,c),v),mix(row(b,c+1),row(b+1,c+1),v),w);
}
// Heat and shear split the front as the squall passes. Advection is continuous
// and independent of the camera. Small turbulent lobes eat into larger masses.
float density(V world,bool fine=true,bool indirect=false){
 float h=world.y;
 if(h<.094f||h>1.29f)return 0;
 V p=world+V(seconds*.016,-.00081*seconds,-.0086*seconds);
 float a=world.dot(crosswind)+.024f*(seconds-25);
 float l=world.dot(down);
 V q=p*V(1.56,2.67,1.79)+V(3.52,17.22,31.61);
 float body=noise(q);
 float mid=noise(V(q.x*2.44+q.z*1.07,q.y*1.98,q.z*2.44-q.x*1.07));
 float detail=noise(p*V(8.76,12.74,8.26)+V(15,17.83,5.3));
 float curl=noise(p*26.5f+V(2.7f,-1.91f,1.34f)*detail);
 float base=.238f+.096f*body-.048f*tempest+.221f*(mid-.5f)+.144f*(detail-.5f);
 float top=.57f+.462f*body+.23f*tempest;
 float shape=remap(base-.092f,base+.109f,h)*remap(top,top-.398f,h);
 float shelf=.047f*noise(q*2.42f)+.029f*curl;
 float low=remap(.092,.172,h)*remap(.376,.19,h+shelf);
 float cover=.496f*body+.312f*mid+.192f*detail;
 float slot=a+.081f*(mid-.5f)+.124f*(detail-.5f);
 float gap=remap(.277f,.021f,abs(slot)+.034f*abs(l-2.03f));
 // Sheared fragments along the lee edge of the shelf.
 if(h<.493f&&l>.59f&&humid>.001f){
  float r=noise(p*V(18.2,10.51,19.22)+V(14,61,8));
  float fork=remap(.24f,.72f,r*.695f+.31f*noise(p*53.f));
  gap*=1-.68f*humid*remap(.59f,.89f,l)*remap(.493f,.324f,h)*fork*remap(.082f,.165f,abs(slot));
 }
 float bank=cover+.331f*shape-.737f+.113f*tempest;
 bank=max(bank,.284f*mid+.173f*body+.302f*detail+.364f*low-.897f+.055f*tempest);
 bank-=opening*(.322f*gap+.028f)+breakup*(.084f+.084f*remap(-.42f,-1.48f,a));
 bank+=.118f*(curl-.5f);
 // A torn lower deck with compact openings in the plane normal to the sun.
 // Its transverse structure drifts with the front. Do not shear openings
 // along the direction of propagation.
 if(humid>.002f){
  float u=world.dot(crosswind)+.009f*(seconds-21.45f);
  float v=world.dot(crosswind.cross(sun));
  auto gapAt=[&](float x,float y,float size){
   float d2=sq((u-x)/size)+sq((v-y)/size);
   return remap(2.38f,.32f,d2+.36f*(curl-.5f)+.45f*(detail-.5f));
  };
  float cut=max(gapAt(-.122f,-.047f,.0094f),gapAt(-.114f,-.019f,.0034f));
  cut=max(cut,gapAt(-.078f,-.097f,.0043f));
  cut=max(cut,gapAt(-.056f,-.128f,.003f));
  cut=max(cut,gapAt(-.109f,-.003f,.0024f));
  cut=max(cut,.825f*gapAt(-.102f,-.053f,.0042f));
  cut=max(cut,.688f*gapAt(-.092f,-.082f,.006f));
  float edge=remap(.013,-.038,a)*remap(-.409,-.31,a);
  float sheet=remap(.54,.71,l)*remap(1.22,.96,l)*remap(.101,.162,h)*remap(.329,.237,h);
  bank+=humid*edge*(.383f*sheet-.695f*cut);
  bank+=humid*.427f*sheet*remap(.011,-.043,v+.049f*(mid-.5f))*remap(-.134,-.05,a)*(1-cut);
 }
 if(bank<-.086f||max(shape,low)<.002f)return 0;
 float chips=details(p*109.f);
 bank+=.241f*(chips-.654f);
 if(fine&&bank>-.082f&&bank<.38f)
  bank+=.152f*(details(p*477.f+V(chips*6))-.65f)+.062f*(noise(p*184.f)-.5f);
 return max(shape,.85f*low)*remap(-.01f,.173f,bank);
}
float solarDepth(V p){
 float t=.013f,tau=0,ds=.026f;
 for(int i=0;i<8;i++){
  tau+=density(p+sun*t,false,true)*ds;
  if(tau>.219f)break;
  t+=ds*1.32f;ds*=1.72f;
 }
 return tau;
}
// Cache transmittance on the plane perpendicular to sunlight. The same
// shadow moves over the waves, wet deck, upper gallery and atmospheric mist.
constexpr int NS=309;
float mask[NS*NS];
V elevation;
void lightMap(){
 elevation=crosswind.cross(sun).unit();
 #pragma omp parallel for schedule(dynamic,2)
 for(int j=0;j<NS;j++)for(int i=0;i<NS;i++){
  V origin=(crosswind*(i-NS/2)+elevation*(j-NS/2))*.0048f;
  float start=(.097f-origin.y)/sun.y;
  float tau=0;
  for(int k=0;k<91&&tau<.42f;k++)
   tau+=density(origin+sun*(start+k*.057f))*.057f;
  mask[i+j*NS]=expf(-tau*22.f);
 }
 if(humid>0){
  float tmp[NS*NS];
  for(int pass=0;pass<2;pass++){
   int stride=pass?NS:1;
   for(int y=2;y<NS-2;y++)for(int x=2;x<NS-2;x++){
    int j=y*NS+x;
    tmp[j]=.647f*mask[j]+.1615f*(mask[j-stride]+mask[j+stride])+.015f*(mask[j-2*stride]+mask[j+2*stride]);
   }
   for(int y=2;y<NS-2;y++)for(int x=2;x<NS-2;x++)mask[y*NS+x]=mix(mask[y*NS+x],tmp[y*NS+x],remap(0,.28f,humid));
  }
 }

}
float lightAt(V p){
 if(flags&1024)return 1;
 float x=clamp(NS/2+p.dot(crosswind)/4.8f,0.f,NS-1.001f);
 float y=clamp(NS/2+p.dot(elevation)/4.8f,0.f,NS-1.001f);
 int i=x,j=y;auto s=mask+j*NS+i;
 return mix(mix(s[0],s[1],x-i),mix(s[NS],s[NS+1],x-i),y-j);
}
V horizon(V d){
 float mu=sat(d.dot(sun)),h=sat(d.y);
 float stormEdge=powf(mu,15);
 V blue=mix(V(.084,.153,.195),V(.017,.034,.059),remap(.04,.351,h));
 blue=blue+V(.103,.136,.153)*(stormEdge*(1-remap(.02,.222,h)));
 V clear=mix(V(.347,.491,.602),V(.009,.118,.337),remap(.034,.397,h));
 clear=clear+V(.99,.539,.182)*(.184f*powf(mu,8)+.378f*powf(mu,49)+.69f*powf(mu,395));
 return mix(blue,clear,opening)+V(.072,.129,.179)*flash;
}
V cloud(V d,V origin,int count,float offset=.5f){
 float h=max(.001f,d.y),mu=sat(sun.dot(d));
 V bg=horizon(d);
 if(h<.012||flags&512)return bg;
 float first=(.094f-origin.y)/h,last=min(7.2f,(1.29f-origin.y)/h);
 if(first>=last)return bg;
 float step=(last-first)/count;
 V accum;float trans=1;
 float halo=.31f+.91f*powf(mu,7)+1.63f*powf(mu,56)+2.4f*powf(mu,443);
 float silver=powf(mu,14);
 V warm=V(1.21,.639,.242)*halo*(.013f+.986f*opening);
 V skylight=mix(V(.126,.212,.282),V(.173,.274,.413),opening);
 for(int i=0;i<count;i++){
  // Denser sampling close to the observer keeps the broken lower face sharp.
  float u=(i+offset)/count;
  float dist=first+(last-first)*u*(.475f+.525f*u);
  float ds=step*(.475f+1.05f*u);
  V p=origin+d*dist;
  float rho=density(p);
  if(rho<.001f)continue;
  float tau=solarDepth(p),lit=expf(-tau*23.71f);
  float fringe=.714f*lit+.29f*expf(-tau*5.474f);
  float shelf=humid*remap(.384,.179,p.y)*remap(-.002,-.072,p.dot(crosswind))*remap(.979,.998,mu);
  fringe=mix(fringe,.063f+fringe*.19f,shelf*.86f);
  float y=remap(.171f,.726f,p.y);
  float open=1-sat(density(p+Y*.119f,false)*.58f+density(p+Y*.308f,false)*.32f);
  V ambient=skylight*(.037f+.61f*open+.544f*y+.055f*(1-rho));
  V direct=warm*(fringe*(.45f+.55f*sqrtf(rho)));
  direct=direct+V(.269,.387,.465)*(fringe*tempest*(.75f+.84f*silver));
  V local=ambient+direct+V(.598,.719,1.0)*flash*(.082f+.31f*open+1.57f*powf(sat(d.dot(V(.49,.391,-.782).unit())),27)*(.22f+.68f*open+.26f*lit));
  float f=1-expf(-rho*ds*28.62f);
  accum=accum+local*(trans*f);
  trans*=1-f;
  if(trans<.006f)break;
 }
 float veil=remap(.014,.067,h);
 return mix(bg,accum+bg*trans,veil);
}
}
namespace front {
// Build a view-dependent radiance cache once per exposure, never from a
// previous picture. Secondary rays outside this cone use the same cloud field.
V forward,right,vertical,eyeKm;
float scale;
int width,height;
vector<V> skyLut;
void prepare(int W,V o,V f,V r,V b,float tanHalf){
 initialize();
 seconds=(flags&16)?4.2f:tmFilm;
 opening=remap(15.19f,23.76f,seconds);
 tempest=1-remap(12.63f,22.36f,seconds);
 breakup=remap(20.51f,26.7f,seconds);
 humid=remap(17.44f,20.82f,seconds)*remap(26.62f,22.83f,seconds);
 lightMap();
 width=W;height=W/2;
 forward=f;right=r;vertical=b;scale=tanHalf/height;eyeKm=o*.001f;
 skyLut.resize(width*height);
 #pragma omp parallel for schedule(dynamic,2)
 for(int y=0;y<height;y++)for(int x=0;x<width;x++){
  V d=(f+(r*(x+.5f-width*.5f)+b*(height*.5f-y-.5f))*scale).unit();
  float offset=fmodf(52.982f*fmodf(.06711056f*x+.00583715f*y,1.f),1.f);
  skyLut[x+width*y]=cloud(d,eyeKm,width>1100?220:112,offset);
 }
 fprintf(stderr,"transmission at tower %.3f at beacon %.3f at sea %.3f\n",lightAt({0,4,0}),lightAt(head),lightAt({32,0,-29}));
}
V lookup(V d){
 float z=forward.dot(d);
 if(z>0){
  float x=width*.5f-.5f+d.dot(right)/(z*scale),y=height*.5f-.5f-d.dot(vertical)/(z*scale);
  if(x>=-.5f&&x<width-.5f&&y>=-.5f&&y<height-.5f){
   x=clamp(x,0.f,width-1.001f);y=clamp(y,0.f,height-1.001f);
   int i=x,j=y;auto p=skyLut.data()+i+width*j;
   return mix(mix(p[0],p[1],x-i),mix(p[width],p[width+1],x-i),y-j);
  }
 }
 return cloud(d,eyeKm,23);
}
V wetAir(V d){
 float x=d.dot(crosswind),z=d.dot(down);
 V p(x*4.21f-d.y*1.72f+seconds*.092f,d.y*1.64f,z*3.35f);
 p.x+=.367f*(fbm(p*2.8f,4)-.5f);
 float band=fbm(p+V(17.26,11.9,3.1),5);
 float curtain=remap(.361,.713,band+.064f*noise(p*V(5,.69,2)));
 float stripes=fbm(p*V(5.61,1.22,2.1),4);
 float fog=sat(.43f*curtain+.39f*stripes+.21f*fbm(p*11,4));
 V c=horizon(d);
 V veil=V(.028,.054,.076)+V(.129,.176,.189)*fog;
 veil=veil+V(.126,.154,.154)*powf(sat(d.dot(sun)),11)*(.3f+.83f*fog);
 veil=veil+V(.129,.198,.279)*flash;
 return mix(veil,c,opening);
}
}

namespace front {
V airPath(V color,V o,V d,float distance){
 if(humid<.001f||distance<10.f)return color;
 float mu=d.dot(sun);
 float range=min(distance,min(1410.f,(178.f-o.y)/max(d.y,.02f)));
 float dens=humid*(1-.77f*remap(22.07,23.74,seconds))*remap(10,55,distance)*remap(.15f,.68f,mu);
 if(dens<.002f)return color;
 auto fog=[&](V p){
  float h=remap(239,84,p.y)*remap(-45,1,p.y);
  float r=remap(55.f,183.f,p.dot(down));
  float layer=noise(p*V(.012,.061,.011)+V(seconds*.092,2,9));
  float gust=noise(p*V(.034,.115,.033)+V(seconds*.27,7,13));
  // Moisture trails behind the advancing front. The windward side clears first.
  float bank=remap(55.f,-86.f,p.dot(crosswind)+18.f*(seconds-21.45f)+29.f*(layer-.5f));
  float mist=.19f+.81f*bank;
  float veil=noise(p*V(.006f,.014f,.0052f)+V(seconds*.041f,13,7));
  return dens*(.000023f+.00285f*h*r*(.11f+.4f*layer+.23f*gust+.84f*veil)*remap(1400,690,p.dot(down))*mist);
 };
 auto direct=[](V p){return lightAt(p);};
 // Resolve the projected transmittance texels even at grazing angles.
 float speed=max(abs(d.dot(crosswind)),abs(d.dot(elevation)));
 int steps=max(12,int(ceilf(range*max(.068f,speed/2.05f))));
 auto integral=sunpath::march(o,d,range,steps,fog,direct);
 float power=opening*(.39f+2.66f*sunpath::phase(mu,.36f)+.092f*sunpath::phase(mu,.74f));
 return color*integral.through+V(.068,.108,.143)*(1-integral.through)+
       V(1,.618,.274)*(integral.source*power);
}
}
V aerial(V d){
 using namespace front;
 float veil=mix(.898f,.098f,opening)*remap(.235f,-.03f,sat(d.y));
 V c=mix(lookup(d),wetAir(d),veil);
 return c*(1-humid*.368f*remap(.156f,.02f,d.y));
}
V skyLayer(V d){
 using namespace front;
 V sky=aerial(d);float mu=sat(d.dot(sun));
 if(opening>.001f&&mu>.9991f){
  float beam=lightAt(eyeKm*1000);beam*=remap(.003f,.19f,beam);
  sky=sky+V(1,.701,.319)*(opening*beam*(32*remap(.99996f,.999992f,mu)+2.27f*powf(mu,4577)*remap(.9991f,.99958f,mu)));
 }
 return airPath(sky,eyeKm*1000,d,1500.f);
}
V weatherAir(V col,V o,V d,float l){
 using namespace front;
 float end=min(l,275.f);
 V p=(o+d*(end*.72f))*V(.037,.12,.041)+V(tmFilm*.147,7,0);
 float air=fbm(p,3);
 float opt=seaFog*max(0.f,l-2.7f);
 opt*=.639f+.713f*air;
 opt*=.024f+.967f*remap(36,88,end);
 opt+=.0019f*squall*min(l,44.f);
 float vis=expf(-opt);
 V mist=wetAir(d);
 float f=remap(.31f,1.947f,opt)*remap(-.237f,-.071f,d.y);
 if(f>.001f)mist=mix(mist,aerial(d),f);
 // Dense marine mist approaches the *illuminated* background.
 // Only the unresolvable fraction uses this far-field boundary condition.
 V base=airPath(mix(mist,col,vis),o,d,l);
 if(humid>.001f&&f>.003f){
  float lost=f*remap(.76f,.05f,vis)*remap(35.f,92.f,l);
  if(lost>.001f)base=mix(base,airPath(aerial(d),o,d,1500.f),lost);
 }
 return base;
}

#include "../understory/patina.h"
#include "sunpath.h"
// Thick understorey beyond the nave is substantially hazier.
V air(V c,float t){
 if(cloudy()||flags&16)return c;
 float optical=.0044f*t+.079f*max(0.f,t-21);
 return mix(c,V(.242,.339,.413),1-expf(-optical));
}
V radiance(V o,V d,int depth,float &length){
 Hit h;
 if(!h.find(o,d)){length=90;return climate(d);}
 length=h.t;
 V p=o+d*h.t,n=h.normal,q=p+n*.0018;
 int k=h.mat.k;
 if(k==WATER){
  V m=wave(p,h.t);
  float face=sat(-d.dot(m));
  float fr=.021f+.979f*powf(1-face,5);
  V r=d-m*(2*d.dot(m));float dist;
  V refl=(flags&1)?V(.14,.21,.27):depth?climate(r):radiance(q,r,1,dist);
  // Snell refraction into the real flooded floor and absorption along
  // the water path. The upward light path is tested from above the surface.
  bool lit=!cloudy()&&!blocked(q,(sun+ball()*.012).unit(),75);
  V silt(.004,.012,.012);
  V transmitted=d*.75188f+m*(.75188f*face-sqrtf(1-.5653f*(1-face*face)));
  Hit bed;
  if(h.t<24&&bed.find(p-Y*.001f,transmitted,1.17)){
   V point=p+transmitted*bed.t;
   Finish sediment=surface(point,closeNormal(bed),bed.mat);
   float l=bed.t+(p.y-point.y)*1.46f;
   V decay(expf(-5.8*l),expf(-3.922*l),expf(-3.77*l));
   V normal=sediment.normal;
   V through=V(sun.x*.752f,sqrtf(1-.5655f*(1-sun.y*sun.y)),sun.z*.752f);
   float bank=remap(.0,.086,margin(p));
   V incident=ambient(p+Y*.084,normal,bed.normal)*(1.08f+.64f*bank);
   if(lit)incident=incident+directSun*sat(normal.dot(through))*(.54f+.4f*bank);
   float falloff=.38f+.62f*remap(.011f,.082f,bed.t+margin(p));
   V sand=sediment.diffuse*incident*falloff;
   silt=V(.013,.029,.029)*(V(1)-decay)*(cloudy()?1.3f:lit?1.09f:.47f)+sand*decay;
  }
  return air(mix(silt,refl,fr),h.t);
 }
 Finish l=surface(p,closeNormal(h),h.mat);
 V color=l.diffuse;
 V s=(sun+ball()*.012f).unit();
 V w=(n+ball()).unit();
 float len=R(.12,1.51);
 float cover=1;
 bool leaf=leafMat(k);
 if(!(flags&4)){
  if(blocked(q,w,len))cover=leaf?.52f:.245f;
  if(!depth&&h.t<5.4f){
   unsigned keep=seed;
   float oc=blocked(q,(n+ball()).unit(),.174f)?.22f:1.f;
   oc=.5f*(oc+(blocked(q,(n+ball()).unit(),.44f)?.22f:1.f));
   cover=mix(cover,cover*.54f+oc*.46f,remap(5.4f,2.9f,h.t));
   seed=keep;
  }
 }
 V trans,solar;
 float cosine=l.normal.dot(s);
 float lambert=k==fallen?sat(cosine)*.69f:leaf?.186f+.681f*fabsf(cosine):sat(cosine);
 if(!cloudy()&&lambert>0&&!blocked(p+s*.002f,s,70)){
  solar=directSun*lambert;
  if(leaf&&k!=fallen)trans=directSun*(.117f+.965f*powf(sat(d.dot(s)),7));
 }
 float gloss=0;
 if(!leaf){
  float nh=sat(l.normal.dot((s-d).unit()));
  gloss=.022*powf(nh,9)+l.water*.91*powf(nh,183);
 }
 V amb=ambient(p,l.normal,n);
 if(leaf){
  amb=amb*(cloudy()?.81f:.64f)+V(.079,.094,.097);
  if(p.y<1.28f)amb=amb*(.74f+.36f*sat(l.normal.y+.32f));
 }
 if(leaf||l.water>0||k==cambium){
  V r=d-l.normal*(2*d.dot(l.normal));
  float coat=leaf?(k==fallen?.044f:.023f):.016f+.019f*l.water;

  gloss+=coat*powf(sat(s.dot(r)),24)*1.31f;
 }

 V c=(amb*cover*1.53f+solar+trans)*color+solar*gloss;
 if(k==fallen&&!(flags&2)){
  float fleck=remap(.46f,.716f,fbm(p*164.f,4));
  c=c*(1-.57f*fleck);
 }
 if(depth==0&&!(flags&1)&&(l.water>.12||k==cambium||(leaf&&h.t<4.2f))){
  float amount=leaf?(k==fallen?.51f:.163f):k==cambium?.175f:l.water;

  V m=(mix(l.normal,n,.45)+ball()*(leaf?.166:.118)).unit(),r=d-m*(2*d.dot(m));
  float fr=.024f+.68f*powf(1-sat(-d.dot(m)),5),dist;
  if(r.dot(n)>0){
    V reflection=radiance(q,r,1,dist);
    c=mix(c,clampV(reflection,0,2.8f),amount*fr);
   }
 }
 return air(c,h.t);
}
// A static visibility atlas in sun space, independent of either camera.
constexpr int sm=1640;
vector<float> closest;
V rightSun,upSun;
void atlas(){
 rightSun=Y.cross(sun).unit();upSun=sun.cross(rightSun);
 closest.resize(sm*sm);
 #pragma omp parallel for schedule(dynamic,8)
 for(int y=0;y<sm;y++)for(int x=0;x<sm;x++){
  V p=rightSun*((x+.5f-sm*.5f)*40/sm)+upSun*((y+.5f-sm*.5f)*40/sm);
  Hit h;h.find(p+sun*50,-sun,100,1);
  closest[x+y*sm]=50-h.t;
 }
}
V originalShafts(V d,float t){
 int num=128;
 float ds=min(30.f,t)/num;
 float sum=0;
 for(int j=0;j<num;j++){
  float dist=(j+R())*ds;
  V p=eye+d*dist;
  int a=int(rightSun.dot(p)*(sm/40.f)+sm*.5f),b=int(upSun.dot(p)*(sm/40.f)+sm*.5f);
  if(a<0||a>=sm||b<0||b>=sm)continue;
  if(p.dot(sun)>closest[a+b*sm]+.01f)
   sum+=ds*(1-.016f*dist)*(.44f+.8f*noise(p*.333f));
 }
 float mu=sat(d.dot(sun));
 return V(1,.737,.38)*sum*(.0077+.065f*powf(mu,5));
}
// Fractional visibility in the sun's orthographic shadow field.
float sunVisibility(V p){
 float u=rightSun.dot(p)*(sm/40.f)+sm*.5f-.5f;
 float v=upSun.dot(p)*(sm/40.f)+sm*.5f-.5f;
 if(min(u,v)<0||max(u,v)>=sm-1)return 0;
 int a=u,b=v;
 float z=p.dot(sun)-.012f;
 auto tap=[&](int i){return float(closest[i]<z);};
 int i=b*sm+a;
 return mix(mix(tap(i),tap(i+1),u-a),mix(tap(i+sm),tap(i+sm+1),u-a),v-b);
}
V shafts(V rgb,V d,float t){
 if(flags&131072)return rgb+originalShafts(d,t);
 auto vapor=[](V p){
  float mist=.42f+noise(p*V(.31,.65,.29))+.36f*(noise(p*1.66f)-.5f);
  float zone=remap(.13,1.64,p.y)*remap(6.7,1.83,p.z);
  return .0215f*mist*(.13f+1.83f*zone);
 };
 auto ray=sunpath::march(eye,d,min(t,30.f),184,vapor,sunVisibility);
 float mu=d.dot(sun);
 float light=.084f+1.955f*sunpath::phase(mu,.43f)+.77f*sunpath::phase(mu,.67f);
 return rgb*ray.through+V(.109,.149,.163)*(1-ray.through)+V(1,.697,.342)*(ray.source*light);
}
float lum(V c){return c.dot({.24,.674,.086});}
void scatter(vector<V>& pic,int W,int H){
 // Separable low-resolution diffusion in linear light prior to the shoulder.
 int w=W/4,h=H/4;
 vector<V> a(w*h),b(w*h);
 for(int i=0;i<H;i++)for(int j=0;j<W;j++){
  V c=pic[i*W+j];
  int k=i/4*w+j/4;
  a[k]=a[k]+c*(remap(.36,1.61,lum(c))/16);
 }
 for(int r:{2,4,12}){
  for(int pass=0;pass<3;pass++){
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V s;
    for(int i=-r;i<=r;i++)s=s+a[y*w+clamp(x+i,0,w-1)];
    b[y*w+x]=s/(2*r+1);
   }
   for(int y=0;y<h;y++)for(int x=0;x<w;x++){
    V s;
    for(int i=-r;i<=r;i++)s=s+b[clamp(y+i,0,h-1)*w+x];
    a[y*w+x]=s/(2*r+1);
   }
  }
  for(int i=0;i<H;i++)for(int j=0;j<W;j++){
   float u=max(0.f,j*.25f-.375f),v=max(0.f,i*.25f-.375f);
   int x=int(u),y=int(v),z=min(x+1,w-1),l=min(y+1,h-1);
   V glow=mix(mix(a[y*w+x],a[y*w+z],u-x),mix(a[l*w+x],a[l*w+z],u-x),v-y);
   pic[i*W+j]=pic[i*W+j]+glow*(r==2?.045f:.023f);
  }
 }
}
void expose(int W,int S,const char* file){
 int H=W/2;if(W%8||S<1)exit(6);
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float scale=tanf(fov*PI/360);
 vector<unsigned char> pixels(W*H*3);
 vector<V> linear(W*H);
 if(!cloudy()&&!(flags&16)&&closest.empty())atlas();
 #pragma omp parallel for schedule(dynamic,2)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V c;
  float t=0;
  for(int k=0;k<S;k++)for(int h=0;h<S;h++){
   seed=((1+i+j*W)*3173197103u)^((k*S+h+1)*2647529111u);R();R();
   float u=(2*((i+(k+R())/S)/W)-1),v=.5f-(j+(h+R())/S)/H+shift;
   V d=(f+(a*u+b*v)*scale).unit();
   V start=eye;
   if(flags&256){
    unsigned keep=seed;
    float angle=TAU*((h+R())/S+k*.618034);
    float radius=sqrtf((k+R())/S)*lensRadius;
    V offset=(a*cosf(angle)+b*sinf(angle))*radius;
    start=start+offset;
    d=(d*((target-eye).len()/d.dot(f))-offset).unit();
    seed=keep;
   }
   float l;c=c+clampV(radiance(start,d,0,l),0,16);
   t+=min(30.f,l);
  }
  c=c/(S*S);
  float x=(2*(i+.5f)/W-1),y=.5f-(j+.5f)/H+shift;
  if(!cloudy()&&!(flags&16)){
   seed=(1+i+j*W)*11715491u;
   c=shafts(c,(f+(a*x+b*y)*scale).unit(),t/(S*S));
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

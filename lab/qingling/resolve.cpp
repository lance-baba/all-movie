struct Raw { V rgb;float z;int kind; };
struct Record {Rig cam;float dx,dy;vector<Raw> ray;vector<V> reflection;};
float sequence(int j,int b){
 float t=0,w=1;
 for(;j;j/=b){w/=b;t+=w*(j%b);}return t;
}
void trace(Record& out,int t,int count,int W){
 int H=W/2;
 action((t+.5f)/24);
 Rig c=out.cam=photograph(shotID,(t+.5f)/count);
 eye=c.origin;
 float jx=out.dx=sequence(1+t%64,2)-.5f,jy=out.dy=sequence(1+t%64,3)-.5f;
 out.ray.resize(W*H);if(shotID==1)out.reflection.resize(W*H);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int idx=j*W+i;
  seed=3173197103u*(idx+1)^((t+1)*73856093u);R();R();
  float x=(i+.5f+jx-W*.5f)/H,y=(H*.5f-j-.5f-jy)/H;
  V filmRay=c.f+(c.r*x+c.b*y)*c.h;
  V d=filmRay.unit(),start=c.origin;
  if(c.aperture>0){
   float phi=TAU*R(),a=sqrtf(R())*c.aperture;
   V offset=(c.r*cosf(phi)+c.b*sinf(phi))*a;
   d=(filmRay*c.focus-offset).unit();
   start=start+offset;
  }
  float l;primary=-1;reflectedLight={};
  V light=clampV(radiance(start,d,0,l),0,16);
  if(shotID==1){
   V r=clampV(reflectedLight,0,16);
   out.reflection[idx]=r*(c.gain*(1-.256f*(x*x+2*y*y)));
   light=light-r;
  }
  if(shotID==3&&primary==101){
   for(int n=0;n<3;n++){float dist;light=light+clampV(radiance(start,d,0,dist),0,16);}
   light=light*.25f;
  }
  if(!(flags&16))light=light+shafts(filmRay.unit(),l);
  out.ray[idx]={light*(c.gain*(1-.256f*(x*x+2*y*y))),primary<0?700.f:l*d.dot(c.f),primary};
 }
}
const int window=7;
Record ringFrames[2*window+1];
Record& atTime(int i){return ringFrames[i%(2*window+1)];}
void develop(int t,int lo,int hi,int W){
 int H=W/2;
 auto &self=atTime(t);auto c=self.cam;
 vector<V> linear(W*H);
 #pragma omp parallel for schedule(dynamic,8)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int idx=j*W+i;
  auto p=self.ray[idx];
  V worldPoint=c.origin+(c.f+(c.r*((i+.5f-W*.5f)/H)+c.b*((H*.5f-j-.5f)/H))*c.h)*p.z;
  V sum=p.rgb;float weight=1;
  int limit=(flags&2048)?0:p.kind==101?1:p.kind==GLASS?3:window;
  for(int k=max(lo,t-limit);k<=min(hi,t+limit);k++){
   if(k==t)continue;
   auto &ref=atTime(k);auto &q=ref.cam;
   V local=worldPoint-q.origin;
   float z=local.dot(q.f);
   if(z<.01f)continue;
   float scale=H/(q.h*z),x=W*.5f-.5f+scale*local.dot(q.r)-ref.dx,y=H*.5f-.5f-scale*local.dot(q.b)-ref.dy;
   if(x<0||x>=W-1||y<0||y>=H-1)continue;
   int a=x,b=y;float u=x-a,v=y-b;
   float fall=1-.058f*abs(t-k);
   float tol=.004f+.012f*z;
   auto tap=[&](int index,float w){
    auto &s=ref.ray[index];
    float distance=abs(s.z-z);
    if(distance>tol)w*=distance>3*tol?.015f:.22f;
    if(s.kind!=p.kind)w*=.48f;
    sum=sum+s.rgb*w;weight+=w;
   };
   int m=b*W+a;
   tap(m,(1-u)*(1-v)*fall);tap(m+1,u*(1-v)*fall);
   tap(m+W,(1-u)*v*fall);tap(m+W+1,u*v*fall);
  }
  linear[idx]=sum/weight;if(shotID==1)linear[idx]=linear[idx]+self.reflection[idx];
 }
 scatter(linear,W,H);
 vector<unsigned char> pixels(W*H*3);
 #pragma omp parallel for schedule(static)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int idx=j*W+i;V col=linear[idx];
  if(i>0&&i+1<W&&j>0&&j+1<H&&!(flags&2048)){
    V mean=(linear[idx-1]+linear[idx+1]+linear[idx-W]+linear[idx+W])*.25f;
    float k=abs(lum(col)-lum(mean))/(.07f+lum(mean));
    float strength=remap(.23f,1.85f,k);
    int kind=self.ray[idx].kind;
    col=mix(col,mean,(kind==101||kind==WATER&&shotID==1?.27f:.081f)+.32f*strength);
  }
  col=mix(V(lum(col)),col,.888f);
  col=V(film(col.x),film(col.y),film(col.z));
  col=mix(V(lum(col)),col,1.04f);
  seed=(idx+1)*2816233471u;float grain=(R()+R()-1)*2;
  int k=idx*3;
  for(float v:{col.x,col.y,col.z})pixels[k++]=clamp(int(255*powf(sat(v),.4545f)+grain+.5f),0,255);
 }
 if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())exit(6);
}
void render(int lo,int hi,int count,int W,int stride){
 double start=omp_get_wtime();
 int first=hi==lo||stride!=1?lo:max(0,lo-window),last=stride!=1?hi:min(count-1,hi+window);
 int read=first-1;
 for(int t=lo;t<=hi;t+=stride){
  if(stride!=1){
   trace(atTime(t),t,count,W);develop(t,t,t,W);
  }else{
   while(read<min(last,t+window)){++read;trace(atTime(read),read,count,W);}
   develop(t,first,last,W);
  }
  if(t%12==0||t==hi)fprintf(stderr,"shot %d frame %d  %.2fs\n",shotID,t,omp_get_wtime()-start);
 }
}

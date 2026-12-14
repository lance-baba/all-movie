// Reproject the fixed pier and towers in world space. Water is explicitly
// sampled at shutter time. Recreate depth-tested rain after temporal resolve.
struct Raw {V rgb;float z;int kind;};
struct Record {Exposure pose;float dx,dy;vector<Raw> ray;};
float radical(int j,int b){
 float x=0,w=1;
 for(;j;j/=b){w/=b;x+=w*(j%b);}
 return x;
}
void trace(Record& out,int id,int t,int lo,int hi,int W){
 int H=W/2;
 out.pose=atFrame(t,lo,hi,id);
 Rig c=out.pose.cam;
 front::prepare(W,c.origin,c.f,c.r,c.b,c.h);
 float jx=out.dx=radical(1+t%64,2)-.5f,jy=out.dy=radical(1+t%64,3)-.5f;
 out.ray.resize(W*H);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int index=j*W+i;
  seed=3173197103u*(index+1)^((t+1)*73856093u);R();R();
  auto sample=[&](float x,float y){
   x=(i+x-W*.5f)/H;y=(H*.5f-j-y)/H;
   V d=(c.f+(c.r*x+c.b*y)*c.h).unit();
   float l;
   V rgb=radiance(c.origin,d,0,l);
   rgb=clampV(rgb+beams(c.origin,d,l),0,16)*(c.gain*(1-.256f*(x*x+2*y*y)));
   return Raw{rgb,l*c.f.dot(d),primary};
  };
  Raw p=sample(.5f+jx,.5f+jy);
  // Stratify at the water line to avoid boiling, and around intricate glazing.
  if(p.kind==WATER||p.kind==GLASS||p.kind==LENS){
   V sum=p.rgb;
   for(int a=0;a<2;a++)for(int b=0;b<2;b++){
    if(a==(jx>=0)&&b==(jy>=0))continue;
    sum=sum+sample((a+R())*.5f,(b+R())*.5f).rgb;
   }
   p.rgb=sum*.25f;
  }
  out.ray[index]=p;
 }
}
constexpr int span=5;
Record frames[2*span+1];
Record& slot(int t){return frames[t%(2*span+1)];}
void develop(int t,int low,int high,int W){
 int H=W/2;
 auto& self=slot(t);auto state=self.pose;auto c=state.cam;
 weather(state.seconds);
 vector<V> linear(W*H);
 vector<float> depth(W*H);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int idx=j*W+i;
  auto p=self.ray[idx];depth[idx]=p.z;
  V ray=c.f+(c.r*((i+.5f-W*.5f)/H)+c.b*((H*.5f-j-.5f)/H))*c.h;
  V worldPoint=c.origin+ray*p.z;
  V sum=p.rgb;float weight=1;
  int limit=(flags&2048)||p.kind==WATER?0:p.kind==GLASS||p.kind==LENS||p.kind<0?1:span;
  for(int k=max(low,t-limit);k<=min(high,t+limit);k++){
   if(k==t)continue;
   auto &ref=slot(k);auto other=ref.pose;auto q=other.cam;
   float diff=abs(other.source-state.source)+abs(other.reply-state.reply)+3*abs(other.skyFlash-state.skyFlash);
   if(diff>.11f)continue;
   V local=p.kind<0?ray:worldPoint-q.origin;
   float z=local.dot(q.f);
   if(z<.01f)continue;
   float scale=H/(q.h*z),x=W*.5f-.5f+scale*local.dot(q.r)-ref.dx,y=H*.5f-.5f-scale*local.dot(q.b)-ref.dy;
   if(x<0||x>=W-1||y<0||y>=H-1)continue;
   int a=x,b=y;float u=x-a,v=y-b;
   float fall=(1-.079f*abs(t-k))*(1-6*diff);
   float tol=.004f+.011f*z;
   auto tap=[&](int index,float w){
    auto &s=ref.ray[index];
    if(s.kind==WATER)return;
    if(p.kind<0){if(s.kind>=0)return;}
    else{
     float distance=abs(s.z-z);
     if(distance>tol)w*=distance>3*tol?.016f:.221f;
     if(s.kind!=p.kind)w*=.47f;
    }
    sum=sum+s.rgb*w;weight+=w;
   };
   int m=b*W+a;
   tap(m,(1-u)*(1-v)*fall);tap(m+1,u*(1-v)*fall);
   tap(m+W,(1-u)*v*fall);tap(m+W+1,u*v*fall);
  }
  linear[idx]=sum/weight;
 }
 // The sea moves independently of the static geometry. Use same-frame
 // neighbours for very short speculars; never carry them onto the quay.
 auto src=linear;
 #pragma omp parallel for
 for(int j=1;j<H-1;j++)for(int i=1;i<W-1;i++){
  int p=j*W+i;
  if(self.ray[p].kind!=WATER)continue;
  V s;int count=0;
  for(int q:{p-1,p+1,p-W,p+W})if(self.ray[q].kind==WATER){s=s+src[q];count++;}
  if(count>1)linear[p]=mix(src[p],s/count,.377f);
 }
 streaks(linear,depth,W,c,state.seconds);
 save(linear,W,stdout);
}
void render(int camera,int lo,int hi,int a,int b,int W){
 double start=omp_get_wtime();
 int first=max(lo,a-span),last=min(hi,b+span);
 int read=first-1;
 for(int t=a;t<=b;t++){
  while(read<min(last,t+span)){++read;trace(slot(read),camera,read,lo,hi,W);}
  develop(t,first,last,W);
  if((t-a)%12==0||t==b)fprintf(stderr,"camera %d frame %d  %.2fs\n",camera,t,omp_get_wtime()-start);
 }
}

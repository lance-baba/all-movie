// Clip temporal reuse before integrating fractional pixel coverage.
// Pixels near thin objects pay for visibility rays but can share a surface
// evaluation with a matching foreground or background sample.
constexpr float offsets[8][4]={
 {-.337,-.184,.462,.21},{.337,.184,-.462,-.21},{-.184,.337,.11,-.86},{.184,-.337,-.11,.86},
 {-.445,.087,.628,-.51},{.445,-.087,-.628,.51},{-.087,-.445,-.304,-.332},{.087,.445,.304,.332}};
struct Risk{float contrast; bool edge,sharp,hot,tex;};
inline Risk inspect(int k,int i,int j){
 auto s=hits[k];float v=energy(s.c);
 float lo=v,hi=v,maxEnergy=L(s.c);
 bool edge=false,sharp=false,tex=false;
 for(int d:{-W,-1,1,W}){
  int n=k+d;
  if(n<0||n>=P||(d==-1&&i==0)||(d==1&&i==W-1))continue;
  auto q=hits[n];bool separate=s.g!=q.g||abs(s.z-q.z)>.29f;
  if(s.g==Sea&&q.g==Sea)continue;
  edge|=separate;
  tex|=material[k]!=material[n];
  sharp|=q.g==Beacon||s.g==Beacon;
  if(!validity[n]&&q.g==Sea)continue;
  float e=energy(history[n].rgb);lo=min(lo,e);hi=max(hi,e);maxEnergy=max(maxEnergy,L(q.c));
 }
 return {hi-lo,edge,sharp,maxEnergy>.62f,tex||((material[k]>>24)>=TYPE)};
}
V coverage(int k,int i,int j,int taps){
 auto h=history[k];
 V sum=h.rgb;
 for(int s=0;s<taps;s++){
  const float* v=offsets[s];
  V d=now.direction(i+.5f+v[0],j+.5f+v[1]);
  V delta=(now.a*v[2]+now.b*v[3])*aperture;
  d=(d*(now.focus/d.dot(now.f))-delta).unit();
  V start=eye+delta;
  Hit hit;
  if(!hit.find(start,d,170)){
   sum=sum+(h.group==Sky?h.rgb:horizon(d));continue;
  }
  recordHit(hit);
  unsigned tag=surface(hit);int group=primary.group;
  if(hit.mat.k<TYPE&&tag==h.key&&h.group==group&&fabsf(hit.t-h.depth)<.34f){
   sum=sum+h.rgb;continue;
  }
  bool found=false;
  if(hit.mat.k<TYPE)for(int m:{v[0]>0?1:-1,v[1]>0?W:-W,1,-1,W,-W}){
   if(m+k<0||m+k>=P)continue;
   auto x=history[m+k];
   if(x.group==group&&x.key==tag&&abs(hit.t-x.depth)<.31f){
    sum=sum+x.rgb;found=true;break;
   }
  }
  if(found)continue;
  float z;cacheHit=hit;reuse=true;seed=28091217u*k+7853u*s;
  sum=sum+clampV(incoming(start,d,z),0,16);
 }
 return sum/(taps+1);
}
inline V integrate(int i,int j,int k,int n,int frame){
 // Select a stratified subset of the original thin-lens 7x7 integrator.
 // n=49 reconstructs its complete sampling pattern and deterministic seeds.
 V color;
 int phase=(k*39417u+frame*7817u)%49;
 for(int s=0;s<n;s++){
  int id=n==49?s:(s*19+phase)%49;
  int x=id/7,y=id%7;
  seed=((1+k)*3173197103u)^((id+1)*2647529111u);R();R();
  float u=2*((i+(x+R())/7)/W)-1,b=.5f-(j+(y+R())/7)/H+shift;
  V d=(now.f+(now.a*u+now.b*b)*now.scale).unit();
  unsigned keep=seed;
  float angle=TAU*((y+R())/7+x*.618034);
  float radius=sqrtf((x+R())/7)*aperture;
  V delta=(now.a*cosf(angle)+now.b*sinf(angle))*radius;
  d=(d*(now.focus/d.dot(now.f))-delta).unit();
  seed=keep;
  float z;
  color=color+clampV(incoming(eye+delta,d,z),0,16);
 }
 return color/n;
}
void adaptive(int frame){
 long long extra=0;
 #pragma omp parallel for schedule(dynamic,2) reduction(+:extra)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  Sample h=hits[k];
  Risk r=inspect(k,i,j);
  if(mode==2||mode==4){
   if(h.g==Sea&&!r.edge)continue;
   if((r.edge||r.tex||r.sharp)&&(r.contrast>.042f||r.hot)){
    if(mode==4 && (r.hot||r.sharp||((material[k]>>24)>=TYPE&&r.contrast>.11f))){
     radiance[k]=integrate(i,j,k,16,frame);extra+=16;continue;
    }
    int n=r.sharp||r.hot||r.contrast>.23f?8:4;
    radiance[k]=coverage(k,i,j,n);extra+=n;
   }
   continue;
  }
  if(h.g==Sky&&!r.edge)continue;
  int n=0;
  if(mode==5){
   if(r.hot||r.sharp||(((material[k]>>24)>=TYPE||r.edge)&&r.contrast>.21f))n=49;
   else if(h.g==Sea&&!r.edge){
    float b=L(h.c);
    for(int q:{-W,-1,1,W})if(k+q>=0&&k+q<P)b=max(b,L(hits[k+q].c));
    n=b>.145f?20:b>.052f?10:4;
   }else if(r.edge||r.tex||r.contrast>.15f||h.g==Glass)n=16;
   else if(h.g==Boat||h.g==Ramp)n=5;
  }else
  if(h.g==Sea&&!r.edge){
   float b=L(h.c);
   for(int q:{-W,-1,1,W})if(k+q>=0&&k+q<P)b=max(b,L(hits[k+q].c));
   n=b>.25f?15:b>.095f?8:3;
  }else if(r.hot||r.sharp)n=49;
  else if((r.edge||r.tex)&&r.contrast>.24f)n=24;
  else if(r.edge||r.tex||r.contrast>.16f)n=9;
  else if(h.g==Boat||h.g==Glass||h.g==Ramp)n=3;
  if(!n)continue;
  V color=integrate(i,j,k,n,frame);
  extra+=n;
  if(h.g==Sea&&!r.edge)color=mix(color,radiance[k],n>=8?.11:.32);
  else if(n==3)color=mix(color,radiance[k],.52f);
  else if(n<24&&!r.edge&&!r.tex)color=mix(color,radiance[k],.18f);
  if(mode==5&&h.g!=Sea&&!r.edge&&!r.tex&&n<=5)color=mix(color,radiance[k],.19f);
  radiance[k]=color;
 }
 budget+=extra;
}
// Narrow filter applied in linear light. Never gather across a material,
// depth break or foreground silhouette. Do not blur high-contrast contours.
void stabilize(){
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  auto s=hits[k];V base=radiance[k];
  filtered[k].c=base;
  if(s.g==Sky||s.g==Beacon||s.g==Glass)continue;
  bool water=s.g==Sea;
  V sum;float ws=0;float v=energy(base),delta=0;
  int radius=(water&&mode==2)?2:1;
  for(int y=max(0,j-1);y<=min(H-1,j+1);y++){
   for(int x=max(0,i-radius);x<=min(W-1,i+radius);x++){
    int q=y*W+x;
    if(s.g!=hits[q].g||material[k]!=material[q]||fabsf(s.z-hits[q].z)>(water?1.f:.22f))continue;
    V c=radiance[q];
    float de=abs(energy(c)-v);
    delta=max(delta,de);
    float w=(x==i?2.f:abs(i-x)==1?1:.4f)*(y==j?2:1)/(1+sq(de)*(water?5:120));
    ws+=w;sum=sum+c*w;
   }
  }
  float blend=water?(mode==2?.58f:mode==4?.42f:.23f):(.71f*remap(.17f,.061f,delta));
  filtered[k].c=mix(base,sum/ws,blend);
 }
 #pragma omp parallel for
 for(int k=0;k<P;k++)radiance[k]=filtered[k].c;
}

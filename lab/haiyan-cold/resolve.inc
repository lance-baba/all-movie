// The first ray is always intersected, even for a pixel reconstructed later.
// No prior footage. History is kept in linear light before rain, bloom and grain.
struct Pixel {V rgb;float depth;int group;unsigned key;};
vector<Pixel> history(P),outHistory(P);
vector<unsigned> material(P);
vector<unsigned char> validity(P);
bool useHistory=false;

long long budget,used;
unsigned surface(const Hit &h){
 V c=h.mat.c;
 return (unsigned(h.mat.k)<<24)^unsigned(c.x*3017)^
        (unsigned(c.y*16381)<<5)^(unsigned(c.z*8171)<<10);
}
bool lookup(int i,int j,const Sample &s,unsigned key, V &value){
 if(!useHistory||s.g==Sky||s.g==Sea||s.g==Beacon||s.g==Glass)return false;
 V p=eye+now.direction(i+.5f,j+.5f)*s.z;
 if(s.g==Boat||s.g==Ramp){
  V local=unship(p);
  if(s.g==Ramp){
   float a=past.theta-theta;
   V r=local-pivot;
   local=pivot+V(r.x,r.y*cosf(a)+r.z*sinf(a),r.z*cosf(a)-r.y*sinf(a));
  }
  p=past.ship.pt(local);
 }
 V delta=p-past.o;
 float d=past.f.dot(delta);
 if(d<1)return false;
 float scale=H/(d*past.scale);
 float u=H-.5f+past.a.dot(delta)*scale,v=H*(.5f+shift)-.5f-past.b.dot(delta)*scale;
 if(u<0||v<0||u>=W-1||v>=H-1)return false;
 int x=int(u),y=int(v);u-=x;v-=y;
 auto p0=&history[y*W+x];
 float dist=delta.len(),sum=0;V result;
 for(int n=0;n<4;n++){
  auto &h=p0[(n&1)+(n>>1)*W];
  if(h.group!=s.g||h.key!=key||fabsf(h.depth-dist)>.06f+.004f*dist)continue;
  float w=(n&1?u:1-u)*(n&2?v:1-v);
  result=result+h.rgb*w;sum+=w;
 }
 if(sum<.66f)return false;
 value=result/sum;return true;
}
void samplePass(int frame){
 long long rays=0;
 #pragma omp parallel for schedule(dynamic,2) reduction(+:rays)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  unsigned phase=(i+2*j+frame)%(mode==2?6:3);
  V d=now.direction(i+.5f,j+.5f);
  reuse=false;material[k]=0;validity[k]=1;
  if(!cacheHit.find(eye,d,170)){
   hits[k]={{},199,Sky};
   if((mode!=1&&mode!=2&&mode!=4)||((i|j)&1)==0)hits[k].c=horizon(d);else validity[k]=0;
   continue;
  }
  recordHit(cacheHit);
  material[k]=surface(cacheHit);
  Sample v={{},cacheHit.t,primary.group};
  if(mode==1||mode==2||mode==4){
   if(mode!=4&&v.g==Sea&&((i+j+frame)&1))validity[k]=0;
   else if(v.g!=Sea&&phase&&cacheHit.mat.k<TYPE&&lookup(i,j,v,material[k],v.c))validity[k]=2;
  }
  if(validity[k]==1){
   reuse=true;
   seed=((k+1)*3173197103u)^((unsigned(frame)+1)*2647529111u);R();R();R();R();
   v.c=clampV(incoming(eye,d,v.z),0,16);
   v.g=primary.group;
   rays++;
  }
  hits[k]=v;
 }
 budget=rays;
}
float L(V c){return c.x*.25f+c.y*.66f+c.z*.09f;}
float energy(V c){float l=L(c);return l/(.08f+l);}
V localFill(int i,int j,Sample h){
 V sum;float w=0;
 for(int y=max(0,j-1);y<=min(H-1,j+1);y++)
 for(int x=max(0,i-1);x<=min(W-1,i+1);x++){
  int k=y*W+x;
  if(!validity[k]||hits[k].g!=h.g)continue;
  float a=h.g==Sea?((y==j?2.f:1.f)/(1+.49f*fabsf(hits[k].z-h.z))):1.f;
  sum=sum+hits[k].c*a;w+=a;
 }
 if(w>0)return sum/w;
 if(h.g==Sky)return horizon(now.direction(i+.5f,j+.5f));
 return trace(j*W+i,j,i,.5,.5,0,0,0).c;
}
void refine(int frame){
 long long temporal=0;
 #pragma omp parallel for schedule(dynamic,2) reduction(+:temporal)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int k=j*W+i;
  Sample h=hits[k];V color=h.c;
  if(!validity[k])color=localFill(i,j,h);
  if(h.g!=Sky){
   V lo=h.c,hi=h.c,blur;
   float weight=0;
   for(int y=max(0,j-1);y<=min(H-1,j+1);y++)
   for(int x=max(0,i-1);x<=min(W-1,i+1);x++){
    int n=y*W+x;
    if(!validity[n])continue;
    Sample t=hits[n];
    if(t.g!=h.g||material[n]!=material[k]||abs(h.z-t.z)>(h.g==Sea?1.7f:.25f))continue;
    float a=(x==i?2:1)*(y==j?2:1);
    if(h.g==Sea)a=(j==y?1.32f:1)/(1+.9f*abs(t.z-h.z));
    else a/=1+40*sq(energy(t.c)-energy(h.c));
    blur=blur+t.c*a;weight+=a;
    lo={min(lo.x,t.c.x),min(lo.y,t.c.y),min(lo.z,t.c.z)};
    hi={max(hi.x,t.c.x),max(hi.y,t.c.y),max(hi.z,t.c.z)};
   }
   if(weight>0)color=mix(color,blur/weight,h.g==Sea?.98f:.60f);
   V old;
   if(validity[k]==2)temporal++;
   else if(lookup(i,j,h,material[k],old)){
    old={clamp(old.x,lo.x,hi.x),clamp(old.y,lo.y,hi.y),clamp(old.z,lo.z,hi.z)};
    color=mix(color,old,.7f/(1+12*sq(energy(old)-energy(color))));temporal++;
   }
  }
  outHistory[k]={color,h.z,h.g,material[k]};
  radiance[k]=color;depths[k]=min(30.f,h.z);
 }
 used=temporal;
 history.swap(outHistory);useHistory=true;
}

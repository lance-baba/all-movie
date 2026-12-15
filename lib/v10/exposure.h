// A clip occupies a subinterval of an approved camera track. Action and
// projection use the same centre-of-exposure timestamp at every frame rate.
namespace v10 {
const int rate=atoi(getenv("C17_FPS")),spp=atoi(getenv("C17_SPP"));
const float start=atof(getenv("V10_START")),span=atof(getenv("V10_SPAN")),clock0=atof(getenv("V10_CLOCK"));
bool pair(){return spp>1&&spp<49;}
float stamp(int i){return clock0+(i+.5f)/rate;}
float progress(int i,int count){return start+span*((i+.5f)/count);}
bool test(int i){return string(getenv("C17_CHECK")).find(","+to_string(i)+",")!=string::npos;}

// Reprojection follows a rigid surface, not its highlights. Bound the influence
// of history with the range of current, same-surface neighbours. Work in
// square-root space to avoid the brightest rays bleeding into dark paint.
template<class PixelAt,class Same>
void recover(vector<V>& rgb,int w,PixelAt now,Same same){
 if(spp==1)return;
 int h=w/2;
 #pragma omp parallel for schedule(static)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  V a=now(i);
  if(spp==49){rgb[i]=a;continue;}
  V sum=a*6.f;float total=6.f,lo=lum(a),hi=lo;
  for(int j=max(0,y-1);j<=min(y+1,h-1);j++)for(int u=max(0,x-1);u<=min(w-1,x+1);u++){
   int k=j*w+u;
   if(k==i||!same(i,k))continue;
   V p=now(k);float l=lum(p);
   lo=min(lo,l);hi=max(hi,l);
   float wt=1.f/(1+sq((l-lum(a))/(.026f+.49f*lum(a))));
   sum=sum+p*wt;total+=wt;
  }
  V b=rgb[i];
  float contrast=sat((hi-lo)/(.08f+hi));
  float conflict=sat(max(lo-lum(b),lum(b)-hi)/(.03f+hi));
  float anchor=sat(.19f+.48f*contrast+.52f*conflict+.36f*(1-4.f/spp));
  V c=mix(sum/total,a,sat(.1f+.8f*contrast+.014f*spp));
  auto blend=[&](float x,float y){return sq((1-anchor)*sqrtf(max(0.f,x))+anchor*sqrtf(max(0.f,y)));};
  rgb[i]=V(blend(b.x,c.x),blend(b.y,c.y),blend(b.z,c.z));
 }
}
template<class Reference>
void meter(int t,int w,Reference reference,const vector<V>& before,const vector<V>& after){
 string file=string(getenv("C17_METERS"))+"/"+to_string(t)+".rgb";
 FILE* fp=fopen(file.c_str(),"wb");if(!fp)exit(9);
 for(int y=4;y<w/2;y+=8)for(int x=4;x<w;x+=8){
  int i=y*w+x;
  for(V c:{reference(i),before[i],after[i]})for(float v:{c.x,c.y,c.z})
   fputc(clamp(int(255*powf(sat(film(v)),.4545f)+.5f),0,255),fp);
 }
 if(fclose(fp))exit(9);
}
}

#include "squall.h"
void streaks(vector<V>& frame,vector<float>& depth,int W,Rig c,float time){
 seaSpray(frame,depth,W,c,time);discharge(frame,depth,W,c,time);
 if(rain<.001)return;
 int H=W/2;
 unsigned old=seed;seed=145762;R();R();
 // Wind advects a repeatable cubic volume. Truncate each streak at opaque depth.
 for(int i=0;i<87630;i++){
  V base(R(0,24),R(0,24),R(0,24));
  float size=R(.39,1.1),rand=R();
  if(rand>rain)continue;
  V speed(-5.134f,-11.327f*size,1.234f);
  base=base+speed*time-c.origin;
  auto wrap=[](float x){return x-24*round(x/24);};
  V p(wrap(base.x),wrap(base.y),wrap(base.z));
  float z=p.dot(c.f);if(z<.48f)continue;
  auto project=[&](V v){float f=H/(c.h*v.dot(c.f));return V(W*.5+f*v.dot(c.r),H*.5-f*v.dot(c.b),0);};
  V a=project(p),u=project(p+speed*.0147f)-a;
  int n=ceilf(u.len());if(!n||n>H*.22f)continue;
  float power=min(.036f,.025f*(W/900.f)*size/(.38f+.17f*z));
  for(int b=0;b<=n;b++){
   float t=b/(float)n;V e=a+u*t;int x=floorf(e.x),y=floorf(e.y);
   if(x<0||x>=W-1||y<0||y>=H-1)continue;
   auto tap=[&](int j,float w){if(depth[j]>z)frame[j]=frame[j]+V(.784,.902,1)*(power*w*(1.41f-.87f*sq(2*t-1)));};
   float l=e.x-x,h=e.y-y;
   tap(y*W+x,(1-l)*(1-h));tap(y*W+x+1,l*(1-h));tap((y+1)*W+x,(1-l)*h);tap((y+1)*W+x+1,l*h);
  }
 }
 seed=old;
}
void save(vector<V>& filmIn,int W,FILE*f){
 int H=W/2;scatter(filmIn,W,H);
 vector<unsigned char> out(W*H*3);
 #pragma omp parallel for
 for(int j=0;j<W*H;j++){
  V c=filmIn[j];c=mix(V(lum(c)),c,.888f);
  c=V(film(c.x),film(c.y),film(c.z));c=mix(V(lum(c)),c,1.04f);
  seed=(j+1)*2816233471u;float grain=(R()+R()-1)*2;
  int k=3*j;
  for(float v:{c.x,c.y,c.z})out[k++]=clamp(int(255*powf(sat(v),.4545f)+grain+.5f),0,255);
 }
 if(fwrite(out.data(),1,out.size(),f)!=out.size())exit(12);
}
void snap(int W,int strata,Rig c,const char*name){
 int H=W/2;
 vector<V> linear(W*H);vector<float> z(W*H);
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  int idx=j*W+i;V sum;float depth=0;
  for(int a=0;a<strata;a++)for(int b=0;b<strata;b++){
   seed=(idx+1)*3173197103u^((a*strata+b+1)*2647529111u);R();R();
   float x=(i+(a+R())/strata-W*.5f)/H,y=(H*.5f-j-(b+R())/strata)/H;
   V d=(c.f+(c.r*x+c.b*y)*c.h).unit();
   float l;V light=radiance(c.origin,d,0,l);
   sum=sum+clampV(light+beams(c.origin,d,l),0,16)*(c.gain*(1-.256f*(x*x+2*y*y)));
   depth+=l*c.f.dot(d);
  }
  linear[idx]=sum/(strata*strata);z[idx]=depth/(strata*strata);
 }
 streaks(linear,z,W,c,tmFilm);
 FILE* f=fopen(name,"wb");fprintf(f,"P6\n%d %d\n255\n",W,H);save(linear,W,f);fclose(f);
}
void run(int argc,char**argv){
 char name[170];int w,s,id;float u,t;
 while(scanf("%d%d%d%f%f%d%169s",&w,&s,&id,&u,&t,&flags,name)==7){
  weather(t);double tic=omp_get_wtime();Rig c=shot(id,u);front::prepare(w,c.origin,c.f,c.r,c.b,c.h);snap(w,s,c,name);
  fprintf(stderr,"%s %.2fs\n",name,omp_get_wtime()-tic);
 }
}

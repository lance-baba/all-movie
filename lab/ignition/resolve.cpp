// Motion-aware reconstruction in linear space. Every input comes from new
// Embree intersections, with moving vertices, shadow rays and reflected rays.
struct Layer{
 Shot s;int f;vector<Pixel> data;
 Layer(int id,int n,int a,int b,int w,const char* folder):s(id,n/24.f,(n-a)/float(b-a)),f(n),data(w*w/2){
  char path[2048];sprintf(path,"%s/%04d.bin",folder,n);
  FILE*in=fopen(path,"rb");
  if(!in||fread(data.data(),sizeof(Pixel),data.size(),in)!=data.size()){fprintf(stderr,"missing %s\n",path);exit(6);}fclose(in);
 }
};
void precipitation(Shot &s,vector<V>&c,vector<Pixel>&pix,int w){
 if(setID!=2||flags&128)return;
 int h=w/2;
 auto drop=[&](V p,V u,V color,float size){
  V start=s.project(p,h),end=s.project(p+u,h);
  if(start.z<.49||start.x<1||start.x>w-3||start.y<1||start.y>h-3)return;
  int n=min(64,1+int((end-start).len()));
  for(int k=0;k<n;k++){
   float t=(k+.5f)/n;V r=mix(start,end,t);
   int x=r.x,y=r.y;
   if(x<0||x>=w-2||y<0||y>=h-2)continue;
   V light=color*((.5f+2*t*(1-t))*size);
   for(int j=y;j<=y+1;j++)for(int i=x;i<=x+1;i++){
    int q=j*w+i;
    if(pix[q].depth/2048.f+.012f>=r.z)c[q]=c[q]+light*((1-abs(i-r.x))*(1-abs(j-r.y)));
   }
  }
 };
 seed=24552;
 for(int i=0;i<67000;i++){
  V p(R(-3.55,4.5),R(0,7.9),R(-7,14));
  float slope=R(.57,1.05),velocity=R(5.6,8.7),ex=R(.006,.021),br=R(.002,.019);
  p.y=7.9f*frac((p.y-s.t*velocity)/7.9f);
  p.x-=slope*p.y/velocity;
  if((p.x<-1.02&&p.y<3&&p.z<3.3&&p.z>-5)||p.y<.02)continue;
  V v(slope,-velocity,.21),light(.48,.74,1);
  V q=invert(s.car.part[1],p);
  if(q.z>0&&q.y<1.1&&abs(q.x)<1.6)light=light+V(3.9,2,.71)*(s.car.power*remap(1.1,.25,q.y));
  drop(p,v*ex,light,br);
 }
 // Deterministic birth times. Particles originate at each moving contact patch.
 for(int j=int(s.t*240)-125;j<=int(s.t*240);j++){
  float born=j/240.f,t=s.t-born;Drive car(born);
  if(car.speed<.1)continue;
  for(int i=0;i<4;i++){
   V hit=car.part[i+2].pt(hub(i))-Y*rad;
   float water=pool(hit),speed=car.speed;
   seed=((j+931)*157623u)^(i+54)*74437u;
   for(int l=0;l<38;l++){
    float sign=i<2?-1:1;
    float side=R(.22,1.23),lift=R(.06,1.86),tail=R(-.77,.43),offset=R(-.145,.149);
    float bright=R(.013,.26),size=R(.0021,.0073);
    if(R()>.045+water*.955)continue;
    V v=car.part[1].vec(V(sign*side,lift,tail))*speed*(.54+.45*water);
    V p=hit+car.part[1].vec({sign*.092f,.012f,offset})+v*t-Y*(4.905*t*t);
    if(p.y<0)continue;
    V light=mix(V(.33,.56,.68),V(.78,.66,.53),sat(offset*3+.27));
    drop(p,(v-Y*(9.81*t))*size,light,bright*remap(.0,.09,p.y));
   }
  }
 }
}
void develop(deque<Layer> &ls,int j,int w){
 auto &mid=ls[j];auto &s=mid.s;
 int h=w/2,n=w*h;vector<V> image(n),motion(n),dst(n);
 V jitter0=jitter(mid.f);
 #pragma omp parallel for schedule(dynamic,6)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;auto &px=mid.data[i];
  V p=s.e+(s.f+(s.a*(x+jitter0.x-h)+s.b*(.5f*h-y-jitter0.y))*(s.scale/h))*(px.depth/2048.f);
  int part=px.part;
  V local=part?invert(s.car.part[part],p):p;
  V sum=px.col();float weight=1;
  for(auto &l:ls){
   int dt=l.f-mid.f;if(!dt)continue;
   V r=l.s.project(part?l.s.car.part[part].pt(local):local,h);
   if(abs(dt)==1&&(dt>0||j+1==ls.size()))motion[i]=(r-V(x+jitter0.x,y+jitter0.y,r.z))*float(dt);
   if(abs(l.s.car.power-s.car.power)>.28||r.z<=0)continue;
   V q=r-jitter(l.f);int u=floorf(q.x),v=floorf(q.y);
   if(u<0||v<0||u>=w-1||v>=h-1)continue;
   float taper=1.f/(1+.038f*dt*dt);
   for(int yy=v;yy<=v+1;yy++)for(int xx=u;xx<=u+1;xx++){
    auto &sm=l.data[yy*w+xx];
    bool split=sm.part!=part||abs(sm.depth/2048.f-r.z)>.055+.021*r.z;
    if(split&&abs(dt)>3)continue;
    float wt=(1-abs(xx-q.x))*(1-abs(yy-q.y))*taper*(split?.65f:1.f);
    sum=sum+sm.col()*wt;weight+=wt;
   }
  }
  image[i]=sum/weight;
 }
 // Only soften Monte Carlo noise within a surface; never borrow from across a tire edge.
 #pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;auto &px=mid.data[i];V a=image[i],b=a;
  float l=lum(a),wt=1;
  for(int yy=max(0,y-1);yy<=min(y+1,h-1);yy++)for(int xx=max(0,x-1);xx<=min(w-1,x+1);xx++){
   int k=yy*w+xx;auto &sm=mid.data[k];
   if(i==k)continue;
   float coc=s.iris*h/s.scale*abs(1/s.focus-2048.f/max(1.f,float(px.depth)));
   float q=.48f/(1+sq((lum(image[k])-l)/(.018f+.35f*l)))+.055f+.38f*sat(coc*.45f);
   b=b+image[k]*q;wt+=q;
  }
  dst[i]=b/wt;
 }
 #pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int i=y*w+x;
  V vel=motion[i],sum=dst[i];int count=1;
  int steps=min(11,int(vel.len()*.32));
  for(int j=-steps;j<=steps;j++)if(j){
   V a=vel*(j*.195f/steps);
   int k=clamp(int(y+.5+a.y),0,h-1)*w+clamp(int(x+.5+a.x),0,w-1);
   if(mid.data[k].part==mid.data[i].part){sum=sum+dst[k];count++;}
  }
  image[i]=sum*(s.ev*(1-.256f*(sq((x+.5f)/h-1)+sq(.5f-(y+.5f)/h)))/count);
 }
 precipitation(s,image,mid.data,w);scatter(image,w,h);
 vector<unsigned char> bytes(n*3);
 #pragma omp parallel for
 for(int i=0;i<n;i++){
  V c=image[i];c=mix(V(lum(c)),c,.888f);c=V(film(c.x),film(c.y),film(c.z));c=mix(V(lum(c)),c,1.04f);
  seed=(1+i)*2816233471u;float grain=(R()+R()-1)*2;
  int k=i*3;for(float v:{c.x,c.y,c.z})bytes[k++]=clamp(int(255*powf(sat(v),.4545f)+grain+.5f),0,255);
 }
 printf("P6\n%d %d\n255\n",w,h);fwrite(bytes.data(),1,bytes.size(),stdout);
}
void resolve(int id,int w,int a,int b,int lo,int hi,const char* folder){
 deque<Layer> layers;
 int radius=w==512?0:7;int next=max(a,lo-radius);
 for(int n=lo;n<=hi;n++){
  while(!layers.empty()&&layers.front().f<n-radius)layers.pop_front();
  while(next<=min(b,n+radius))layers.emplace_back(id,next++,a,b,w,folder);
  develop(layers,n-layers.front().f,w);
 }
}

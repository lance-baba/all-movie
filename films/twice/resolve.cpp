// Irradiance caches are computed from the approved 3D scene at this lens.
// Contact states are independent ray traces with translated cup vertices.
void lampPower(float v){
 for(auto &m:sets[0].mat)if(m.k==LIGHT&&m.c.y>40)m.c=m.c*v;
 for(auto &l:lamps)if(l.size>.22)l.color=l.color*v;
}
struct Contact{
 int x0=0,x1=0,y0=0,y1=0;
 vector<Tap> poses[9];
 void bake(int S){
  auto &m=sets[0];
  int lo=0,hi=0;
  for(int i=0;i<m.mat.size();i++){
   int k=m.mat[i].k;
   if(k==TRIM&&!lo)lo=i;
   if(k==STEEL||k==SHELL||k==TRIM)hi=i+1;
  }
  if(lo==0||hi<=lo)exit(8);
  hi+=300*20; // pot() ends with 300 five-sided, four-triangle-per-side crumbs.
  vector<Face> rest(m.tri.begin()+lo,m.tri.begin()+hi);
  x0=W;y0=H;
  for(auto &r:rest)for(V p:{r.a,r.b,r.c}){
   auto uv=lens.project(p);int x=(1+uv.x)*H,y=(.5-uv.y)*H;
   x0=min(x0,x);x1=max(x1,x);y0=min(y0,y);y1=max(y1,y);
  }
  x0=max(0,x0-22);x1=min(W,x1+22);y0=max(0,y0-18);y1=min(H,y1+20);
  auto geom=rtcGetGeometry(world,0);
  auto move=[&](float a){
   V shift=V(.0083,0,.0019)*a;
   for(int j=0;j<rest.size();j++){
    auto r=rest[j];m.tri[lo+j]={r.a+shift,r.b+shift,r.c+shift};
   }
   rtcUpdateGeometryBuffer(geom,RTC_BUFFER_TYPE_VERTEX,0);
   rtcCommitGeometry(geom);rtcCommitScene(world);
  };
  for(int j=0;j<9;j++)if(j!=4){
   move((j-4)*.25f);
   poses[j]=integrate(min(4,S),x0,x1,y0,y1);
  }
  move(0);
 }
 V get(int i,int j,float swing,V base){
  if(i<x0||i>=x1||j<y0||j>=y1||fabsf(swing)<.001)return base;
  int pos=(j-y0)*(x1-x0)+i-x0;
  float q=clamp(4.f+4*swing,0.f,8.f);int a=min(7,int(q));
  auto at=[&](int k){return k==4?base:poses[k][pos].c;};
  return mix(at(a),at(a+1),q-a);
 }
};
float rise(float x,float a,float b){return smooth(sat((x-a)/(b-a)));}
void floating(vector<V>&pix,vector<Tap>&ref,float t,float zoom,float pan,float tilt,float power){
 seed=41577+shot*31;R();R();
 for(int k=0;k<380;k++){
  float z=R(.26,1.86)*lens.focus;
  V home=eye+(lens.f+(lens.a*R(-1.6,1.6)+lens.b*R(-.84,.84))*lens.scale)*z;
  float drag=R(.04,.26),size=R(.35,1.44),jitter=R(0,TAU);
  float age=t*.74+jitter;
  V p=home+(lens.a*(drag*t*.21+.033*sin(age))-
      Y*(drag*t*.16+.023*sin(2*age))+lens.f*(.04*cos(age)))*(setID==1?.34:1.28);
  auto uv=lens.project(p);int x=(1+(uv.x-pan)*zoom)*H,y=(.5-(uv.y-tilt)*zoom)*H;
  if(x<1||x>=W-1||y<1||y>=H-1||uv.z<=0)continue;
  int u=clamp(int((uv.x+1)*H),0,W-1),v=clamp(int((.5f-uv.y)*H),0,H-1);
  if((p-eye).len()>ref[v*W+u].depth)continue;
  float r=min(8.f,(.51f+size*.49f+fabsf(1-uv.z/lens.focus)*aperture*H/(lens.scale*uv.z))*(W/1600.f));
  float weight=(.008f+.105f*sq(sin(age)))*power*size/max(1.f,r*r*.32f);
  V tint=setID==3?V(.63,.83,1.07):V(1,.76,.47);
  for(int j=max(0,int(y-2*r));j<=min(H-1,int(y+2*r));j++)for(int i=max(0,int(x-2*r));i<=min(W-1,int(x+2*r));i++)
   pix[j*W+i]=pix[j*W+i]+tint*(weight*expf(-1.51f*((x-i)*(x-i)+(y-j)*(y-j))/(r*r)));
 }
}
#include "debris.inc"
void sequence(int S,int start,int end){
 int begins[]={0,78,156,222,294,378,498,582,660,762,858,960,1080};
 vector<float> shakes(1080);ifstream input("../beats");for(float &k:shakes)if(!(input>>k))exit(6);
 bool toggle=shot==4||shot==11;
 vector<V> beacons;
 for(auto &l:lamps)if(l.size>.159f&&l.size<.19f){V delta=l.p-eye;if(!blocked(eye,delta.unit(),delta.len()-.27))beacons.push_back(lens.project(l.p));}
 if(setID==3&&shot>=5&&shot<11)lampPower(.000085);
 auto on=integrate(S);vector<Tap> off;
 if(toggle){lampPower(.000085);off=integrate(S);}
 Contact contact;
 bool impacts=shot==0||shot==10;
 if(impacts)contact.bake(S);
 vector<V> pic(W*H),stage(W*H);
 vector<unsigned char> pixels(W*H*3);
 for(int frame=start;frame<=end;frame++){
  float t=(frame+.5)/24,local=t-begins[shot]/24.f,progress=local*24/(begins[shot+1]-begins[shot]);
  float z=smooth(progress);
  float power=shot==11?rise(t,40.36,40.69):shot==4?1-rise(t,14.94,15.32):shot>=5?0:1;
  if(shot==4)power*=1-.36*expf(-sq((t-14.79f)/.041f));
  if(shot==11)power=max(power,.37f*expf(-sq((t-40.24f)/.041f)));
  float swing=shakes[frame];
  float zoom=1.012f+(.046f+.077f*(shot==9||shot==5||shot==6))*(shot==11?1-z:z);
  float pan=(zoom-1)*(.32f*sin(2.4*shot))+.0016*sin(local*2.1+shot);
  float tilt=(zoom-1)*(.12f*cos(shot))+.00083*sin(local*1.9);
  if(shot==4){pan+=swing*.0027;tilt+=swing*.00157;}
  float pulse=powf(sat(cosf(7.8f*t)),10)+.7f*powf(sat(cosf(7.8f*t-1.38)),12);
  float strength=(shot>=5&&shot<=11)?rise(t,20.7,22)*rise(t,41.4,40.4):0;
  float sweep=shot==6?-.91+1.73*z:shot==7?.88-1.22*z:shot==8?-.44+.74*z:.08+.08*sin(t*2.97);
  #pragma omp parallel for schedule(static)
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int idx=j*W+i;float x=(i+.5f)/H-1,y=.5f-(j+.5f)/H;
   V c=on[idx].c;
   if(toggle)c=mix(off[idx].c,c,power);
   if(impacts)c=contact.get(i,j,swing,c);
   if(shot==7||shot==9||shot==10)c=c*V(.044,.092,.173);
   if(strength>.001f){
    float aim=.08f*cos(t*1.76)+.016f*sin(t*6);
    float radius=shot==8?.28f:.56f;
    float angle=(sq(x-sweep)+sq(y-aim))/sq(radius);
    float beam=.078f+.51f*expf(-1.58f*angle)+.11f*expf(-11*angle);
    c=c+on[idx].spot*(beam*strength);
   }
   if(setID!=1){
    if(c.x>c.y*1.9f&&c.x>.12f)c=c*(.84f+.23f*pulse);
    if(shot==1||shot==2||shot==5||shot==8||shot==11||shot==3){
     for(auto a:beacons){
      float rr=sq(x-a.x)+sq(y-a.y);
      if(a.z>0&&rr<.24f&&on[idx].depth>a.z-.72f)c=c+V(1,.024,.005)*(pulse*(0.61*expf(-rr*131)+.039f*expf(-rr*17)));
     }
    }
   }
   stage[idx]=c;
  }
  // Optical zoom and nodal framing from the integrated ray grid.
  #pragma omp parallel for
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float u=(i+.5f-H)/zoom+H*(1+pan)-.5f,v=(j+.5f-H*.5f)/zoom+H*(.5f-tilt)-.5f;
   u=clamp(u,0.f,W-1.001f);v=clamp(v,0.f,H-1.001f);
   int x=u,y=v,n=x+y*W;
   pic[j*W+i]=mix(mix(stage[n],stage[n+1],u-x),mix(stage[n+W],stage[n+W+1],u-x),v-y);
  }
  floating(pic,on,local,zoom,pan,tilt,.26+.41*power);
  debris(pic,on,t,zoom,pan,tilt);
  scatter(pic,W,H);
  float fade=rise(t,44.66f,44.13f);
  #pragma omp parallel for
  for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   int p=j*W+i;V c=pic[p];
   c=mix(V(lum(c)),c,.888f);c=V(film(c.x),film(c.y),film(c.z));
   c=mix(V(lum(c)),c,1.04f);
   seed=(1+p)*2816233471u;float gr=(R()+R()-1)*2;
   int k=p*3;
   for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(fade*(255*powf(sat(v),.4545f)+gr+.5f)),0,255);
  }
  if(fwrite(pixels.data(),1,pixels.size(),stdout)!=pixels.size())exit(11);
 }
}

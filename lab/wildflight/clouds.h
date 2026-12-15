// Multiple layers share one directional transmittance field, in world space.
// X/Y/depth sample pitch 17, 16 and 20 m. Sun propagation is orthographic.
struct Cloudscape{
 static constexpr int W=336,H=116,L=392;
 struct Medium{float ext,pass;};
 vector<Medium> table;
 int index(int i,int j,int k){return i+W*(j+H*k);}
 void bake(){
  table.resize(W*H*L);
  #pragma omp parallel for schedule(dynamic,2)
  for(int z=0;z<L;z++)for(int i=0;i<W;i++){
   float x=(i-W/2)*17,depth=z*20;
   float roof=522+537*fb(.0012*x,.0012*depth,5)+
    572*gauss((depth-3270)/1990)*remap(.07,.75,fb(7+x*.00136,depth*.00107));
   for(int j=0;j<H;j++){
    float y=390+j*16;auto &q=table[index(i,j,z)];
    if(y>roof+420)continue;
    V pos(x*.0031,y*.004f,depth*.0031);
    float f=fbm(pos,5);
    float vol=roof-y+.14*315+758*(f-.51)+.125*max(0.f,y-840)*sin(3*f);
    q.ext=.017f*remap(0,197,vol);
   }
  }
  for(int z=L-1;z>=0;z--)for(int j=H-1;j>=0;j--)for(int i=0;i<W;i++){
   auto &q=table[index(i,j,z)];
   float g=1;
   if(z+1<L&&j+1<H&&i+1<W){
    auto *p=&table[index(i,j,z+1)];
    g=mix(mix(p[0].pass,p[1].pass,.147f),mix(p[W].pass,p[W+1].pass,.147f),.105f);
   }
   q.pass=g*expf(-q.ext*20);
  }
 }
 V through(V d,V back,float far,int ix){
  if(far<130||d.y>.241||flags&16)return back;
  float trans=1,mu=suncos(d);
  float t=41*hash2(ix,115)+78;
  V acc;
  for(;t<min(7950.f,far)&&trans>.008;){
   V p=eye+d*t;
   float x=p.x/17+W/2,y=(p.y-390)/16,z=-p.z/20;
   if(x<0||x>=W-1||y<0||y>=H-1||z<0||z>=L-1)break;
   int i=x,j=y,k=z;
   const auto *q=&table[index(i,j,k)];
   auto field=[&](int offset,bool light){
    const auto* a=q+offset;
    auto val=[&](int i){return light?a[i].pass:a[i].ext;};
    return mix(mix(val(0),val(1),x-i),mix(val(W),val(W+1),x-i),y-j);
   };
   float density=mix(field(0,0),field(W*H,0),z-k);
   float step=density<.0003?23:12;
   if(density>.00001){
    float w=fbm(p*.027f,4);
    density*=sat(.89f+(w-.56f)*2.9f);
    float optical=1-expf(-density*step);
    float lit=mix(field(0,1),field(W*H,1),z-k);
    V amb=mix(V(.045,.027,.055),V(.193,.112,.156),remap(850,1870,p.y));
    V c=amb+V(1,.417,.129)*((flags&32?.1:1)*(1.25+2.13*powf(mu,13))*powf(max(.0f,lit),.26));
    c=mix(c,V(1.5,.438,.134),1-expf(-t*.000078f));
    acc=acc+c*(trans*optical);trans*=1-optical;
   }
   t+=step;
  }
  return acc+back*trans;
 }
} cloud;

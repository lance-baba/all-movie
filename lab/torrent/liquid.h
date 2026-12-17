namespace aqua {
template<class Sampler> void grid(int w,int h,int mat,Sampler eval){
 int start=nodes.size(),stride=w+1;
 for(int j=0;j<=h;j++)for(int i=0;i<=w;i++)
    nodes.push_back(eval(float(i)/w,float(j)/h));
 for(int j=0;j<=h;j++)for(int i=0;i<=w;i++){
   int a=start+j*stride+i;
   V dx=nodes[a+(i<w)].p-nodes[a-(i>0)].p;
   V dy=nodes[a+(j<h)*stride].p-nodes[a-(j>0)*stride].p;
   nodes[a].normal=dx.cross(dy).unit();
   auto emit=[&](int u,int v,int q){
     if(mat==58&&max({nodes[u].attr.z,nodes[v].attr.z,nodes[q].attr.z})<=0)return;
     tri(nodes[u].p,nodes[v].p,nodes[q].p,M(V(u,v,q),mat));
   };
   if(i<w&&j<h){emit(a,a+1,a+stride);emit(a+1,a+stride+1,a+stride);}
 }
}
// Multi-layer free sheet. Turbulence travels with water along the sheet.
void veil(float t,int sign){
 bool sky=sign!=0;
 for(int layer=0;layer<3;layer++){
  auto sample=[=](float u,float v,float t){
    float x=2*u-1,s=layer*31+sign*7;
    float age=sky?v*3.5:2.01*v, flow=age-t;
    float scale=sky?4:1;
    float warp=fractal({x*3,flow*1.7f,s},3);
    float a=x+.086*warp+.075*noise(x*4,v*4,s);
    float br=fractal({a*14,flow*4,s+10},4);
    float jet=noise(a*8,s,0)+.49*noise(a*24,s,3);
    float rim=.77-abs(x)+.28*warp+.19*br;
    float th=sat(rim*7)*(.51+.61*jet+.54*br+.26*warp-.14*layer);
    float dis=.46*warp+.31*br+.23*noise(a*6,s,v*5);
    V p;
    if(sky){
      float q=v;
      // Advect the previous impulse along the path, with a short trailing response.
      float tau=t-.14*x-.074*layer;
      V base=stream(q,sign);
      V f=shear(tau,q,sign)*.51+shear(tau-.115,q-.032,sign)*.32
          +shear(tau-.27,q-.071,sign)*.17;
      float torn=ease(.51,.87,q);
      float gust=impact(t,(base-V(-4,319,-331)).len());
      float fray=torn+.45*abs(gust)*abs(x);
      f=f+V(warp*9+br*4,jet*5+br*3,warp*11)*fray;
      th*=sat(1.2-fray*(.57-.84*br-.52*warp));
      float breadth=11+3*sin(q*9+sign*2)+5*noise(q*3,s,4)+4*layer;
      p=base+f+V(a*breadth,2*br,(layer-1)*2.4+dis*6+sign*a*4);
      th*=ease(.02,.17,v)*ease(1,.73,v+.18*jet+.08*br+.11*warp);
    }else{
      float drop=19.8*v*v+.53*x-1.21*noise(x*1.8,0,1);
      p=V(a*(4.05+.45*layer+v*.77)+.62*noise(x*3,0,0),pool+18.35-drop,
       -10.78+v*(5.3+jet*1.32)+dis*(.41+v*1.33)+.52*layer);
      th*=ease(1,.96,v);
    }
    return Node{p,V(a*scale*4+s,(flow*7+v*.5)*scale,th),{}};
  };
  grid(194,sky?420:288,58,[&](float u,float v){return sample(u,v,t);});
  if(!sky)continue;
  // Stable emitters. Recover launch position and velocity at birth, independent of frame rate.
  unsigned state=1087+layer*71+sign*19;
  auto rand01=[&](){state=1664525u*state+1013904223u;return (state>>8)/16777216.f;};
  for(int i=0;i<2850;i++){
    float side=rand01()<.5?-1:1;
    float u=.5+side*(.17+.24*rand01()),v=.26+.61*rand01();
    float life=.34+.54*rand01(),age=fmodf(t+rand01()*life,life);
    float birth=t-age;
    float lateral=side*(6+24*rand01()),lift=rand01()*16,depth=rand01()*30-15;
    float size=.052+.202*powf(rand01(),3);
    Node origin=sample(u,v,birth);
    if(origin.attr.z<.105)continue;
    V speed=(sample(u,v+.012,birth+.042).p-origin.p)/.042;
    speed=speed*(78.f/(78.f+speed.len()))+V(lateral,lift,depth);
    V pos=origin.p+speed*(age*(1-.24*age))-Y*(9*age*age);
    float r=size*ease(0,.11,age/life)*ease(1,.56,age/life);
    if(r<.018)continue;
    V tail=(speed*(1-.48*age)-Y*(18*age))*(.006+.022*r);
    pipe(pos-tail,pos+tail,r,M(0xc1e5ef,61),5,.02,false);
  }
 }
}
void rapids(float t){
 grid(340,680,49,[=](float u,float v){
   float x=(u-.5)*24,z=-12+v*37,phase=z-3.84*t;
   float bend=0,surge=0,foam=0;
   for(auto b:rocks){
    float dx=(x-b.x)/b.r,dz=(z-b.z)/b.r;
    if(abs(dx)>5||dz<-3||dz>10)continue;
    float k=sqrtf(dx*dx+dz*dz);
    float wake=ease(-.4,1,dz)*expf(-.35*dz);
    float bow=pulse(1.02,.42,k);
    bend+=dx*expf(-dx*dx*.37)*(.4*bow+.81*wake);
    surge+=bow*(.115-.055*dz)+wake*.15*sin(8*k-7*t);
    foam+=bow*.97+1.65*wake*pulse(1.18+.18*dz,.58,abs(dx));
   }
   float ripple=fractal(V(x*1.8,z*.93-t*2.1,t*.25f));
   float drift=x-bend+.13*ripple;
   float boil=pulse(-4.1,1.55,z)*pulse(0,4.3,x);
   float white=foam+.27*abs(x)*ease(2.7,6,abs(x))+2.27*boil+
    .55*pulse(3.22,.72,z)+.64*pulse(7.12,.72,z)+.31*pulse(9,.51,z);
   float h=bed(z)+surge+(.047+.044*white)*ripple+.017*noise(drift*6,phase*3,7);
   return Node{V(x,h,z),V(drift,phase,white),{}};
 });
}
}
void tides(float t){
 if(aqua::baseline)return oldTides(t);
 aqua::nodes.clear();
 for(int j:{-1,1})aqua::veil(t,j);
}

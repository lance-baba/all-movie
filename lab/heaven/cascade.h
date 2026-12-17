// World-space integration through a short ballistic sheet and its expanding spray.
// Only the six foreground sources are close enough to resolve the droplets.
struct Cascade {V lip;float width;};
vector<Cascade> cataracts;
V riverMist(V c,V d,float distance){
 V bg=scatter(c,d,distance);
 if(eye.z<-124||d.z>-.12||d.y>.16)return bg;
 float tr=1;V sum;
 for(const auto &source:cataracts){
  V a=source.lip;float w=source.width;
  float mid=(a.z-eye.z)/d.z;
  if(mid<-8||mid>distance+8)continue;
  V at=eye+d*mid-a;
  if(abs(at.x)>7+abs(d.x/d.z)*6||at.y>3+abs(d.y/d.z)*6)continue;
  float line=0,white=0;
  for(int j=0;j<24;j++){
   float z=-1.4f+.32f*j;
   float t=mid+z/d.z;
   if(t<0||t>distance)continue;
   V p=eye+d*t-a;
   float drop=-p.y;
   if(drop<-.24||drop>59||abs(p.x)>5.4)continue;
   float age=sqrtf(.204f*max(.001f,drop));
   float phase=age-T;
   float f=ease(.18,13,drop);
   float spread=.32f+.79f*f;
   float cross=p.x+.15*sin(1.9*age+a.x)+.06*sin(4*phase+z);
   float depth=z+.51-age*(1.12+.37*N(cross*1.54,a.z));
   if(abs(depth)>spread*2.6)continue;
   float shear=fb(cross*1.83+z,phase*4,4)-.49;
   float u=cross+.14*shear+.21*f*(N(z*3,phase*5)-.5);
   float jet=ease(.472*w+f*1.3,.277*w,abs(u))*(.21+.81*N(u*2.6,a.z));
   float streak=fb(u*8.5+z,phase*8.5,4);
   float spray=fb(u*3.9+phase,z*3.6+phase*17,4);
   float density=jet*expf(-depth*depth/(spread*spread))*
        ease(-.19,.39,drop)*ease(59,43,drop)*(.56+1.51*streak+f*spray);
   line+=density;white+=density*(.15+.49*streak+.37*spray+.54*shear);
  }
  if(line>.001){
   float alpha=1-expf(-.51*line/(-d.z));
   V water=mix(V(.054,.103,.129),V(.72,.87,.94),sat(white/line-.23));
   sum=sum+scatter(water,d,max(.01f,mid))*tr*alpha;
   tr*=1-alpha;
  }
 }
 return sum+bg*tr;
}

// Single scattering along a camera ray in metres. The sampling callbacks
// supply a local extinction coefficient and the direct solar visibility.
// No film coordinates or post-processing. Preserve extinction in the off pass.
namespace sunpath {
struct Slab{float through=1,source=0;};
template<class Medium,class Occlusion>
Slab march(V o,V d,float length,int n, Medium medium,Occlusion light){
 Slab ray;
 if(length<1e-3f)return ray;
 float step=length/n;
 for(int j=0;j<n;j++){
  V p=o+d*(step*(j+.5f));
  float tau=step*medium(p);
  if(tau<1.e-6f)continue;
  float loss=-expm1f(-tau);
  if(!(flags&4096)){
   float v=(flags&65536)?1.f:light(p);
   ray.source+=ray.through*loss*v;
  }
  ray.through*=1-loss;
  if(ray.through<.002f)break;
 }
 return ray;
}
// Henyey-Greenstein, normalized at mu=1. Finite peak for water droplets.
inline float phase(float mu,float g){
 float b=sq(1-g)/(sq(1-g)+2*g*(1-clamp(mu,-1.f,1.f)));
 return b*sqrtf(b);
}
}

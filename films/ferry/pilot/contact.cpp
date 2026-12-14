// Compile against the generated shot headers. Read triangle vertices after sway,
// not merely the easing curve. Run a fresh instance for each frame as in pilot.
#define main renderer_entry
#include "../../../lab/haiyan-motion/main.cpp"
#undef main
int main(int argc,char**argv){
 if(argc!=2)return 1;
 int frame=atoi(argv[1]);if(frame<0||frame>71)return 2;
 setID=5;scene=3;seed=4817;initNoise();
 clockPose((float(frame)/71)*71/24);
 shell();gantries();house();endHull=sets[0].tri.size();sway();
 const auto &mesh=sets[0].tri;
 // Average opposite panel centroids on the 6.829 x 3.413 m steel deck.
 auto centre=[&](int i){
  auto f=mesh.at(rampStart+i);
  return (f.a+f.c)*.5f;
 };
 V tail=centre(4),nose=centre(10);
 V direction=(nose-tail).unit(),across=(centre(6)-centre(0)).unit();
 V hinge=tail-direction*(1.706f-3.413f*.5f);
 float bad=(hinge-shipPose.pt(pivot)).len(),slip=0;
 for(int i=0;i<2;++i){
  // Bearing 26 sides, three capped pipes with 18 sides, four faces per side.
  int side=2*i-1;
  size_t k=rampEnd+i*4*(26+3*18)+4*26;
  auto from=[&](int j){return mesh.at(k+j*72+2).a;};
  auto to=[&](int j){return mesh.at(k+j*72+3).a;};
  V axis=hinge+across*(side*3.397f)+direction*2.32f;
  V pin=(from(2)+to(2))*.5f;
  bad=max({bad,(pin-axis).len(),(pin-to(1)).len(),
           (from(0)-shipPose.pt({side*3.719f,3.751f,-.411f})).len()});
  float overlap=(to(0)-from(1)).dot((to(0)-from(0)).unit());
  if(overlap<.0039f||overlap>.0043f)return 4;
  slip=max(slip,abs((to(0)-from(0)).len()-2.233245217f));
  if(!i)printf("%d %.7f %.7f ",frame,theta,(to(1)-from(0)).len());
 }
 if(!(bad<.0001f&&slip<.0001f))return 5;
 printf("%.6f %.6f\n",bad*1000,slip*1000);
}

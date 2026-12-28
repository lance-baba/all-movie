// Report the amount of visible direct sun at the seat and a standing face.
// The rays are only a guide for scouting. Each selected light gets its own bake.
void scout(){
 commit();
 for(float a=-1.39;a<-.18;a+=.09)for(float z=-.46;z<1.21;z+=.09){
  V l=V(a,1,z).unit();
  auto measure=[&](V o,V u,V v){
   int n=0;
   for(int y=0;y<14;y++)for(int x=0;x<40;x++)n+=!blocked(o+u*(x/39.f)+v*(y/13.f),l,200);
   return n/560.f;
  };
  float s=measure({-.88,.445,-.22},X*1.75,Z*.44),
    f=measure({-.52,1.13,0},X*.97,Y*.49),
    p=measure({.108,.541,.034},X*.41,Y*.152),
    b=measure({-.84,.52,-.213},X*1.68,(Y-Z*.22)*.34),
    w=measure({-1.7,.018,.35},X*3.4,Z*1.56);
  printf("%5.2f %5.2f %4.2f %4.2f %4.2f %4.2f %4.2f\n",a,z,s,f,p,b,w);
 }
}

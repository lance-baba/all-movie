// Shared Qingling rig, in metres. The core uses horizontal field of view.
#include "dolly.inc"
Dolly route(){
 return {{{-1.95,1.32,7.4},{.25,1.46,-2.1},70},
         {{.74,1.54,5.4},{-.56,1.26,-3.2},62},{.15,.08,0},0,0,0,.55};
}
void view(float t){
 auto cam=route().at(t);
 eye=cam.origin;
 target=eye+cam.f;
 fov=atanf(cam.h)*360/PI;
 if(cam.r.len()<.99f || !(fov>1 && fov<170))exit(8);
}

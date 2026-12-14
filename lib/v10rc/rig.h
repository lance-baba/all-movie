// Camera centres, target points and lens parameters in world space.
struct Pose{V centre,focus;float angle,iris,ev;};
Pose rig[2];
float shutterTime=0;
void camera(int flank){
 auto a=rig[flank!=0],b=rig[1];
 float u=smooth(sat(shutterTime));
 eye=mix(a.centre,b.centre,u);target=mix(a.focus,b.focus,u);
 fov=mix(a.angle,b.angle,u);aperture=mix(a.iris,b.iris,u);exposure=mix(a.ev,b.ev,u);
}

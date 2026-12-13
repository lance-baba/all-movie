// Additional optical response inside the close-up only. The sill, glazing
// and bars all come from the station mesh. Keep the bands in cup space.
if(shotID==3 && h.face>=20000000 && !(flags&4096)){
 float a=vibration(seconds);
 V center=V(-4.94,1.077,-.316)+V(.00044,0,.00182)*a;
 V local=p-center,radial(local.x,0,local.z);float radius=radial.len();
 if(abs(local.y)<.0002f&&n.y>.9f){
   V r=radial.unit();
   float w=.52f+.48f*remap(.1f,.7f,seconds);
   float edge=remap(.051f,.055f,radius);
   float k=seconds*23.4f;
   float s=.133f*sinf(radius*316-k)+.062f*sinf(radius*484-k*1.71f);
   V m=(Y+r*(s*w-.26f*edge)+V(.039f*sinf(local.x*175+k),0,.087f*a)).unit();
   V view=d-m*(2*d.dot(m));float hitDist;
   V env=(depth||flags&1)?V():radiance(q,view,1,hitDist);
   // A barred east window subtends a bright patch of sky from the tea.
   // Clip this area light to the real opening and any blocking geometry.
   float span=(-4.37f-q.x)/max(.001f,view.x);
   V win=q+view*span;
   float open=remap(1.06,.95,abs(win.z))*remap(.89,1.02,win.y)*remap(2.3,2.13,win.y)*remap(.08,.38,view.x);
   if(!depth&&!(flags&1)&&open>0&&!testShadow(q,view,span+.31f))
    env=env+V(.77,.958,1.18)*open*remap(.216,.618,view.y);
   // Wide component of the same aperture. Its blur includes bounced daylight
   // on the inner enamel, even where a bar masks the narrow specular ray.
   float soft=expf(-sq((view.y-.53f)/.158f)-sq((view.z+.493f)/.322f));
   if(!depth&&!(flags&1))env=env+V(.75,.86,.97)*soft*remap(.02,.59,view.x);
   float fresnel=.026f+.94f*powf(1-sat(-d.dot(m)),5);
   V base=V(.032,.009,.0017)*(.6f+remap(-.04,.04,local.x)*.5f);
   return mix(base,clampV(env,0,3),fresnel);
 }
}

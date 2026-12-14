 // Separate grey base paint and Fresnel-weighted clear coat. Keep body reflections
 // grazing the doors. The original treats even a normal view like a pure mirror.
 if(setID==2&&h.mat.k==CHASSIS&&!(flags&2)){
  float f=.043f+.957f*powf(1.f-sat(-h.normal.dot(d)),5);
  V p=o+d*t,n=h.normal;
  V pigment=h.mat.c*(V(.085,.092,.112)+indirect(p+n*.28)*.66);
  c=mix(pigment,c,.15f+.85f*f);
 }

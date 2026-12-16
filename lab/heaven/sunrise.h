V skyDay(V d){
 float a=sat(d.dot(sun)),h=max(.006f,d.y),x=2.8*d.x/(.21+h),z=d.z/(.21+h);
 V c=mix(V(1.32,1.25,1.12),V(.033,.16,.35),ease(0,.74,sqrtf(h)));
 float cirrus=fb(x+fb(x,z,5),z*4,7),w=ease(.47,.73,cirrus);
 c=mix(c,V(1,.91,.78)*(.59+.75*cirrus),w*.81);
 return c+solar*(.13*powf(a,20)+.49*powf(a,200)+2.7*powf(a,1900)+19*ease(.99987,.99992,a));
}

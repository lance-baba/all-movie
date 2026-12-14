// Dusk. Angular cloud texture integrated on two cloud decks.
V horizon(V d){
 float y=max(.241f,d.y+.287f);
 float a=.52f*d.x/y,b=.63f*d.z/y;
 float n=fb(1.64f*a+4.16f,b*1.12f,6)*.63f+fb(a*.85f,b*2.3f+2,4)*.37f;
 float line=remap(.36,.05,d.y);
 float front=remap(.63,.26,n+.096f*d.y);
 float silver=powf(sat(-.50*d.x-.858*d.z),8);
 return mix(V(.021,.035,.062),V(.168,.256,.319),front)*(.41+.66*line)
    +V(.35,.28,.204)*(silver*line*(.11+.78*front)*expf(-abs(d.y-.032)*12));
}
float swell(float x,float z){
 return .64f*fb(x*.25f+.72f,z*.65f,5)+.16f*sinf(z*1.4f+.7f*x+fb(x,z,2)*1.3f)+.20f*fb(x*2,z*4,4);
}
V seaRay(V p,V d,float t,float slope){
 float x=p.x,z=p.z,m=swell(x,z);
 float side=(swell(x+.075,z)-m)*1.64;
 float fore=(swell(x,z+.075)-m)*1.76;
 float w=fb(x*4,z*16,3)-.5f;
 V n=(flags&2)?Y:V(side+.21*w,1,fore+.23*w).unit();
 V r=d-n*(2*d.dot(n));
 float f=.06+.94*powf(1-sat(-d.dot(n)),4);
 V col=V(.012,.044,.053)*(.42+1.16*m);
 if(!(flags&1)){
  Hit h;
  if(h.find(p+Y*.018,r,93)&&r.y>0)col=col+((h.mat.k==LIGHT)?h.mat.c:(h.mat.c*V(.047,.066,.085)))*f;
  else col=col+horizon(r)*(f*.76f);
 }
 float breaker=remap(.574,.68,m+.24*w+.12*noise(p*21));
 float edge=remap(1.7,.03,abs(slope));
 return mix(col,V(.29,.34,.35)*(.67f+.57f*w),sat(breaker*.68f+edge*remap(.29,.59,m+.37*w+noise(p*15)*.31)));
}

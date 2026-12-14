// Low cloud decks occlude a brighter opening in the weather over the strait.
V horizon(V d){
 float y=max(.192f,d.y+.197f);
 float a=.52f*d.x/y,b=.63f*d.z/y;
 float n=fb(1.64f*a+4.16f,b*1.12f,7)*.63f+fb(a*.85f,b*2.3f+2,5)*.37f;
 float line=remap(.38,.05,d.y);
 float front=remap(.627,.252,n+.096f*d.y);
 float silver=powf(sat(-.317*d.x-.948*d.z),8);
 return mix(V(.014,.025,.045),V(.152,.256,.352),front)*(.35+.68*line)
    +V(.74,.626,.49)*(silver*line*(.063+1.01*front)*expf(-abs(d.y-.064)*9));
}
V seaRay(V p,V d){
 float x=p.x,z=p.z;
 float m=surfaceHeight(x,z);
 float side=(m-surfaceHeight(x+.041,z))*14.3;
 float fore=(m-surfaceHeight(x,z+.041))*13.2;
 float w=fb(x*5,z*21,4)-.5f, grain=noise(p*78)-.5;
 V n=(flags&2)?Y:V(side+.275*w+.056*grain,1,fore+.21*w-.083*grain).unit();
 V r=d-n*(2*d.dot(n));
 float f=.051+.949*powf(1-sat(-d.dot(n)),4);
 float u=sat(-z/36);
 float beam=abs(contour(1,u,p.y).x);
 float dx=max(0.f,abs(x)-beam+1.46f), dz=max(0.f,max(z-.57f,-36.f-z)+1.46f);
 float gap=max(0.f,hypotf(dx,dz)-1.46f);
 float occlusion=(flags&4)?1.f:.31+.69*remap(0,3.51,gap);
 V col=V(.005,.026,.033)*(.73+m)*occlusion;
 if(!(flags&1)){
  Hit h;
  if(r.y>0&&h.find(p+Y*.029,r,118)){
   if(h.mat.k!=SEA)col=col+((h.mat.k==LIGHT)?h.mat.c*(.58f/(1+.004*h.t*h.t)):(h.mat.c*V(.079,.108,.133)))*f;
  }else if(r.y>0)col=col+horizon(r)*(f*.57f);
  if(!(flags&32))for(auto &l:lamps){
   V v=l.p-p;
   float dist=v.len();
   if(dist>36||dist<.1)continue;
   V L=v/dist;
   float phong=1-sat(r.dot(L));
   if(phong>.132)continue;
   float cone=remap(l.angle,min(1.f,l.angle+.37f),-l.axis.dot(L));
   if(cone>.01&&!blocked(p+Y*.04,L,dist-l.size*1.35f))
    col=col+l.color*(cone*(expf(-phong*165)*8.1+expf(-phong*32)*.93)/(3+dist*dist));
  }
 }
 float lace=fb(7*x,15*z,3)+.56*grain;
 float broken=remap(.162,.344,m+.217*w+.143*(lace-.5));
 float wash=remap(1.14,.018,gap)*remap(.505,.919,lace+.21*m+.16*fb(1.81*x,2*z,3));
 return mix(col,V(.202,.278,.319)*(.83f+.5f*w)*occlusion,sat(broken*.72+wash*.79));
}

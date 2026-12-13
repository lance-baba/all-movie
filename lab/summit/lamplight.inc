// The green reading shade directs light down onto the inner ticket counter.
// Estimate emitter visibility with a small disc and retain the same RNG stream.
if(p.x<-4.241f&&p.x>-7.2f&&abs(p.z)<2.6f&&p.y<deskLight.y&&!(flags&512)){
 unsigned before=seed;
 V off=deskLight-p;
 float reach=off.len(), cone=remap(.146,.52,off.y/reach);
 if(reach<2.19&&cone>0){
  V toLamp=(off+disk(R(0,TAU))*.071f*sqrtf(R())).unit();
  if(!blocked(p+toLamp*.0016,toLamp,reach-.128f)){
   float direct=sat(l.normal.dot(toLamp));
   float sheen=(k==ENAMEL||k==OXIDE?.156f:.021f)*powf(sat((toLamp-d).unit().dot(l.normal)),24);
   c=c+V(.212,.129,.069)*(cone*remap(2.19,1.6,reach)/(.13f+sq(reach)))*(color*direct+V(sheen));
  }
 }
 seed=before;
}

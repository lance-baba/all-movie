// Rounded glaze, a warmer reflected counter and worn rolled lip.
if(shotID==3 && h.face>=20000000 && depth==0 && !(flags&4096)){
 V local=p-V(-4.94,1.077,-.316)-V(.00044,0,.00182)*vibration(seconds);
 V radial(local.x,0,local.z);
 if(k==ENAMEL&&radial.len()<.059f&&abs(n.y)<.1f&&n.dot(radial)>0){
  V nn=(radial.unit()-Y*.0174f).unit();
  float facing=sat(-d.dot(nn)),side=sat(nn.dot(V(-.09,.1,-.97)));
  float wear=remap(.71,.88,fbm(local*570,3));
  float contact=remap(-.097,-.066,local.y);
  c=c*(.76f+contact*.46f)+V(.027,.022,.014)*(.1f+side)*contact;
  c=c*(1-.56f*wear*remap(-.056,-.095,local.y));
  if(!(flags&1)){
   float dist;V reflected=radiance(q,d-nn*(2*d.dot(nn)),1,dist);
   c=mix(c,clampV(reflected,0,1.88f),.056f+.69f*powf(1-facing,4));
  }
 }else if(k==PAINTED){
  float fleck=remap(.645f,.78f,fbm(local*480,3));
  c=mix(c,V(.17,.121,.083)*(.2f+sat(n.y)),fleck);
  c=c+V(.091,.11,.12)*powf(sat(n.dot((V(.21,.91,-.69)-d).unit())),8);
 }
}

 if(!cloudy()&&lambert>0){
  // Stratify the apparent solar disc instead of sampling a sphere at the edge of a leaf.
  unsigned original=seed;
  float visible=0;
  int samples=!leaf&&!depth&&h.t<26?3:1;
  float phi=TAU*R();
  for(int k=0;k<samples;k++){
   float angle=phi+2.39996f*k;
   V rayDir=(sun+(rightSun*cosf(angle)+upSun*sinf(angle))*(.0054f*sqrtf((k+R())/samples))).unit();
   if(!blocked(p+rayDir*.002f,rayDir,76))visible+=1.f/samples;
  }
  solar=directSun*(lambert*visible);
  if(leaf&&k!=fallen)trans=directSun*((.117f+.965f*powf(sat(d.dot(s)),7))*visible);
  seed=original;
 }

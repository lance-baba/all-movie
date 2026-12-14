 if(getenv("HYBRID")){
  // Body reflections move across the paint. Trust more of the present
  // signal when the rigid surface predictor misses them.
  #pragma omp parallel for
  for(int y=0;y<h;y++)for(int x=0;x<w;x++){
   int i=y*w+x;
   float ev=s.ev*(1-.256f*(sq((x+.5f)/h-1)+sq(.5f-(y+.5f)/h)));
   V a=mid.data[i].col(),sum=a*5; float weight=5;
   for(int j=max(0,y-1);j<=min(y+1,h-1);j++)for(int u=max(0,x-1);u<=min(w-1,x+1);u++){
    int k=j*w+u;
    if(k==i||mid.data[i].part!=mid.data[k].part||mid.data[i].k!=mid.data[k].k)continue;
    V v=mid.data[k].col();float z=1.f/(1+sq((lum(a)-lum(v))/(.033f+.75f*lum(a))));
    sum=sum+v*z;weight+=z;
   }
   V b=image[i],c=(sum/weight)*ev;
   auto blend=[](float a,float b){return sq(.59f*sqrtf(a)+.41f*sqrtf(b));};
   image[i]={blend(c.x,b.x),blend(c.y,b.y),blend(c.z,b.z)};
  }
 }

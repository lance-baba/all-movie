// V09 direct/indirect shader. Deterministic subpixels for animated subjects.
void resolve(int i,int w){
 int h=w*16/9;
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 vector<unsigned char> pixels(w*h*3),depth(w*h);
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  seed=(x+y*w+1)*3173197103u;
  V d=(f+(a*((x+.5f-w*.5f)/h)+b*((h*.5f-y-.5f)/h))*fov).unit();
  RTCRayHit hit{};hit.ray=ray(eye,d);hit.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&hit);
  float beyond=hit.ray.tfar-(target-eye).len();
  depth[y*w+x]=int(255*sat((beyond-.38f)*1.8f));
  V c=shade(eye,d)*exposure;
  if(t<3.75 && hit.hit.geomID!=RTC_INVALID_GEOMETRY_ID){
   V p=eye+d*hit.ray.tfar,light=lamp-p;float r=light.len(),cone=sat((axis.dot(-light.unit())-.94)*23);
   V n=V(hit.hit.Ng_x,hit.hit.Ng_y,hit.hit.Ng_z).unit();
   if(cone>0&&!blocked(p+light.unit()*.001,light.unit(),r-.005)) c=c+sets[hit.hit.geomID].mat[hit.hit.primID].c*V(1.7,2.5,3.2)*(cone*cone*abs(n.dot(light.unit()))/(.22+r*r));
  }
  if(t>=7.25&&t<9.75){float a=(d-(lamp-eye).unit()).len(); c=c+V(.45,.62,.86)*(.68*expf(-a*a*1900)+.15*expf(-a*a*166));}
  int k=(y*w+x)*3;
  for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(255*powf(film(v),.4545f)+.5f),0,255);
 }
 char file[125];sprintf(file,"../frames/%03d.ppm",i);
 FILE *out=fopen(file,"wb");fprintf(out,"P6\n%d %d\n255\n",w,h);
 fwrite(pixels.data(),1,pixels.size(),out);fclose(out);
 sprintf(file,"../frames/%03d.pgm",i);out=fopen(file,"wb");fprintf(out,"P5\n%d %d\n255\n",w,h);
 fwrite(depth.data(),1,depth.size(),out);fclose(out);
}

// V09 direct/indirect shader. Deterministic subpixels for animated subjects.
void resolve(int i,int w){
 int h=w*16/9;
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 double start=omp_get_wtime();
 // Stratified thin lens using the same geometry as the checked sets.
 // Trace the foreground and background separately for every point on the pupil.
 int rays=getenv("PUPIL")?atoi(getenv("PUPIL")):1;
 if(getenv("ADAPT"))rays=(i<32||(i>=103&&i<172)||(i>=216&&i<248)||(i>=294&&i<333)||i>=599)?2:1;
 vector<Guide> edges(w*h);vector<V> raw(w*h),resolved(w*h);vector<float> depth(w*h);
 float radius=iris*(getenv("PINHOLE")?0.f:1.f);

 vector<unsigned char> pixels(w*h*3);
 for(int k=0;k<rays;k++){
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  seed=(x+y*w+1)*3173197103u;
  seed^=(k+1)*2647529111u;
  float jx=rays==1?.5f:((k*2+1)%8+.5f)/8, jy=rays==1?.5f:((k*6+2)%8+.5f)/8;
  if(rays==2){jx=.25f+.5f*k;jy=.75f-.5f*k;}
  if(rays==4){jx=(.5f+((k*3+1)%4))/4; jy=(.5f+k)/4;}
  V d=(f+(a*((x+jx-w*.5f)/h)+b*((h*.5f-y-jy)/h))*fov);
  float theta=2.399963f*k+TAU*hash2(x,y),q=radius*sqrtf((k+.5f)/rays);
  if(rays==2){theta=PI*k+TAU*hash2(x,y);q=radius*.46f;}
  V delta=rays==1?V(0):(a*cosf(theta)+b*sinf(theta))*q;
  guide={};raw[y*w+x]=shade(eye+delta,(d*focusDist-delta).unit());edges[y*w+x]=guide;
  depth[y*w+x]+=(guide.dist>0?1.f/(guide.dist*d.unit().dot(f)):0.f)/rays;
 }

 // Joint filter visibility and occlusion only. No color or temporal averaging.
 bool bypass=getenv("RAW")!=nullptr;
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int idx=y*w+x;auto &g=edges[idx];V c=raw[idx];
  if(!bypass&&g.dist>0){
   float l=0,ao=0,total=0;
   for(int j=max(-2,-y);j<=min(2,h-y-1);j++){
    for(int i=max(-2,-x);i<=min(2,w-x-1);i++){
     auto &v=edges[idx+j*w+i];
     if(abs(g.dist-v.dist)>.009*g.dist||v.normal.dot(g.normal)<.94f)continue;
     float weight=1.f/(1+.16f*(i*i+j*j));
     l+=weight*v.light;ao+=weight*v.ao;total+=weight;
    }
   }
   if(total>0)c=c+g.direct*(l/total-g.light)+g.fill*(ao/total-g.ao);
  }
  resolved[idx]=resolved[idx]+V(min(c.x,10.f),min(c.y,10.f),min(c.z,10.f))/float(rays);
 }
 }
 double shaded=omp_get_wtime();
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  V c=resolved[y*w+x];
  // Denoise undersampled out-of-focus rays within the local depth layer.
  int idx=x+w*y;float z=depth[idx],blur=abs(z-1.f/focusDist)*radius*h/fov;
  if(blur>1.05f){
   int r=min(7,int(1.15f+.45f*blur));V sum;float total=0;
   for(int j=max(-r,-y);j<=min(r,h-1-y);j++)for(int l=max(-r,-x);l<=min(r,w-1-x);l++){
    int dest=idx+w*j+l;
    float dz=(depth[dest]-z)*radius*h/fov;
    float wgt=expf(-2.f*(l*l+j*j)/(r*r)-.48f*dz*dz);
    sum=sum+resolved[dest]*wgt;total+=wgt;
   }
   c=mix(c,sum/total,smooth(sat((blur-1.05f)/1.55f)));
  }
  float u=(x-w*.5f)/h,v=(y-h*.5f)/h;
  c=c*(exposure*(1.075f-.24f*(u*u+v*v)))*V(.91,1.012,1.153);float peak=max(c.x,max(c.y,c.z));if(peak>.42f)c=c*((.42f+(peak-.42f)/(1+.61f*(peak-.42f)))/peak);
  int k=(y*w+x)*3;
  for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(255*powf(film(v),.4545f)+.5f),0,255);
 }
 fprintf(stderr,"LENS %d %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f\n",i,eye.x,eye.y,eye.z,target.x,target.y,target.z,fov,focusDist,radius);
 fprintf(stderr,"TIME %d %d %.5f %.5f\n",samples,i,shaded-start,omp_get_wtime()-shaded);
 char file[125];sprintf(file,"frames/%03d.ppm",i);
 FILE *out=getenv("MOVIE_PIPE")?stdout:fopen(file,"wb");
 fwrite(pixels.data(),1,pixels.size(),out);if(out!=stdout)fclose(out);
}

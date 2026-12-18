// V09 direct/indirect shader. Deterministic subpixels for animated subjects.
void resolve(int i,int w){
 int h=w*16/9;
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 double start=omp_get_wtime();
 vector<Guide> edges(w*h);vector<V> raw(w*h);
 vector<unsigned char> pixels(w*h*3);
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  seed=(x+y*w+1)*3173197103u;
  V d=(f+(a*((x+.5f-w*.5f)/h)+b*((h*.5f-y-.5f)/h))*fov).unit();
  guide={};raw[y*w+x]=shade(eye,d);edges[y*w+x]=guide;
 }
 double shaded=omp_get_wtime();
 // Joint filter visibility and occlusion only. No color or temporal averaging.
 bool bypass=getenv("RAW")!=nullptr;
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  int idx=y*w+x;auto &g=edges[idx];V c=raw[idx];
  if(!bypass&&g.dist>0){
   float l=0,ao=0,total=0;
   for(int j=max(-3,-y);j<=min(3,h-y-1);j++){
    for(int i=max(-3,-x);i<=min(3,w-x-1);i++){
     auto &v=edges[idx+j*w+i];
     if(abs(g.dist-v.dist)>.009*g.dist||v.normal.dot(g.normal)<.94f)continue;
     float weight=1.f/(1+.16f*(i*i+j*j));
     l+=weight*v.light;ao+=weight*v.ao;total+=weight;
    }
   }
   if(total>0)c=c+g.direct*(l/total-g.light)+g.fill*(ao/total-g.ao);
  }
  c=c*exposure*V(.86,.96,1.13);float peak=max(c.x,max(c.y,c.z));if(peak>.42f)c=c*((.42f+(peak-.42f)/(1+.61f*(peak-.42f)))/peak);
  int k=(y*w+x)*3;
  for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(255*powf(film(v),.4545f)+.5f),0,255);
 }
 fprintf(stderr,"TIME %d %d %.5f %.5f\n",samples,i,shaded-start,omp_get_wtime()-shaded);
 char file[125];sprintf(file,"frames/%03d.ppm",i);
 FILE *out=getenv("MOVIE_PIPE")?stdout:fopen(file,"wb");fprintf(out,"P6\n%d %d\n255\n",w,h);
 fwrite(pixels.data(),1,pixels.size(),out);if(out!=stdout)fclose(out);
}

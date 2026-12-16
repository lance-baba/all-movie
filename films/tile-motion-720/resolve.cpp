// V09 direct/indirect shader. Deterministic subpixels for animated subjects.
void resolve(int i,int w){
 int h=w*16/9;
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 vector<unsigned char> pixels(w*h*3);
 #pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){
  seed=(x+y*w+1)*3173197103u;
  V d=(f+(a*((x+.5f-w*.5f)/h)+b*((h*.5f-y-.5f)/h))*fov).unit();
  V c=shade(eye,d) *exposure*V(.86,.96,1.13);float peak=max(c.x,max(c.y,c.z));if(peak>.42f)c=c*((.42f+(peak-.42f)/(1+.61f*(peak-.42f)))/peak);
  int k=(y*w+x)*3;
  for(float v:{c.x,c.y,c.z})pixels[k++]=clamp(int(255*powf(film(v),.4545f)+.5f),0,255);
 }
 char file[125];sprintf(file,"frames/%03d.ppm",i);
 FILE *out=getenv("MOVIE_PIPE")?stdout:fopen(file,"wb");fprintf(out,"P6\n%d %d\n255\n",w,h);
 fwrite(pixels.data(),1,pixels.size(),out);if(out!=stdout)fclose(out);
}

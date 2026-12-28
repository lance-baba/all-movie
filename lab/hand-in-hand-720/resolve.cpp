void renderFrame(int i,int w){
 int h=w*16/9;
 if(getenv("ANGLE")){float r=atof(getenv("ANGLE"));V a=eye-target;
  eye=target+V(a.x*cosf(r)+a.z*sinf(r),a.y,a.z*cosf(r)-a.x*sinf(r));}
 if(getenv("FLAGS"))flags=atoi(getenv("FLAGS"));
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float sc=tanf(fov*PI/360),focus=(eye-target).len();
 double st=omp_get_wtime();
 vector<SurfaceInfo> rec(w*h);vector<V> raw(w*h),surface(w*h);
 vector<unsigned char> px(w*h*3);
 #pragma omp parallel for schedule(dynamic,5)
 for(int j=0;j<h;j++)for(int k=0;k<w;k++){
   int id=j*w+k;seed=(1+id)*3173197103u;R();R();
   float u=2*((k+.5f)/w)-1,v=(h-2*(j+.5f))/w;
   V d=(f+(a*u+b*v)*sc).unit();
   float angle=R(0,TAU),radius=.00023*sqrtf(R());
   V off=(a*cosf(angle)+b*sinf(angle))*radius;
   d=(d*(focus/d.dot(f))-off).unit();group={};
   raw[id]=shade(eye+off,d);rec[id]=group;
 }
 double t1=omp_get_wtime();
 bool bypass=getenv("RAW")||flags&32;
 vector<float> vx(w*h),ox(w*h);
 #pragma omp parallel for schedule(static)
 for(int j=0;j<h;j++)for(int k=0;k<w;k++){
   int id=j*w+k;auto &g=rec[id];V c=raw[id];
   if(!bypass&&g.dist>0){
    float vs=0,ao=0,total=0;
    int rad=(g.actor?3:2);
    float tol=g.dist*(sc*.025f+.0011f);
    for(int m=max(-rad,-j);m<=min(rad,h-1-j);m++)
    for(int l=max(-rad,-k);l<=min(rad,w-1-k);l++){
     auto &q=rec[id+l+m*w];float dot=q.n.dot(g.n);
     if(dot<(g.actor?.88f:.84f)||fabsf(q.dist-g.dist)>tol||q.actor!=g.actor)continue;
     float weight=1.f/(1+.092f*(m*m+l*l)+3*(1-dot));
     vs+=weight*q.vis;ao+=weight*q.ao;total+=weight;
    }
    if(total>0){vx[id]=vs/total;ox[id]=ao/total;}
   }
 }
 #pragma omp parallel for schedule(static)
 for(int j=0;j<h;j++)for(int k=0;k<w;k++){
   int id=j*w+k;auto &g=rec[id];V c=raw[id];
   if(!bypass&&g.dist>0){
    float tol=g.dist*(sc*.043f+.002f),total=0,vs=0,ao=0;
    int r=g.actor?3:1;
    for(int m=-r;m<=r;m++){
     int y=j+3*m;if(y<0||y>=h)continue;
     for(int l=-r;l<=r;l++){
      int x=k+3*l;if(x<0||x>=w)continue;
      int at=x+y*w;auto &q=rec[at];
      float dot=q.n.dot(g.n);
      if(q.actor!=g.actor||dot<.87f||fabsf(q.dist-g.dist)>tol)continue;
      float weight=1.f/(1+.23f*(m*m+l*l)+14*(1-dot)+3*abs(vx[at]-vx[id]));
      vs+=weight*vx[at];ao+=weight*ox[at];total+=weight;
     }
    }
    if(total>0)c=c+g.direct*(vs/total-g.vis)+g.fill*(ao/total-g.ao);
   }
   surface[id]=c;
 }
 double t2=omp_get_wtime();
 #pragma omp parallel for
 for(int j=0;j<h;j++)for(int k=0;k<w;k++){
  int id=j*w+k;
  V c=surface[id];
  if(!bypass&&!rec[id].actor&&rec[id].dist>focus+.28f){
    float defocus=sat((rec[id].dist-focus-.28f)/.8f);
    int R=1+int(defocus*min(3.f,.0017f*w/(2*focus*sc)));
    float total=1;
    for(int m=-R;m<=R;m++)for(int l=-R;l<=R;l++){
     if(j+m<0||j+m>=h||k+l<0||k+l>=w||m*m+l*l>R*R)continue;
     int z=id+m*w+l;
     if(rec[z].actor)continue;
     c=c+surface[z]*defocus;total+=defocus;
    }
    c=c/total;
  }
  float x=(k+.5f)*2/w-1,y=.5f-(j+.5f)/h;
  c=c*V(1.045,1,.962)*(exposure*(1-.104*(x*x+y*y)));
  float peak=max(c.x,max(c.y,c.z));
  if(peak>.42f)c=c*((.42f+(peak-.42f)/(1+.61f*(peak-.42f)))/peak);
  c=c*1.064f;int n=id*3;
  for(float v:{c.x,c.y,c.z})px[n++]=clamp(int(255*powf(sat(film(v)),.4545f)+.5f),0,255);
 }
 fprintf(stderr,"TIME %d %d %.4f %.4f %.4f\n",i,suns,t1-st,t2-t1,omp_get_wtime()-t2);
 char path[512];sprintf(path,"%s/%03d.ppm",getenv("OUT")?getenv("OUT"):".",i);
 FILE*fp=fopen(path,"wb");if(!fp)exit(3);fprintf(fp,"P6\n%d %d\n255\n",w,h);
 fwrite(px.data(),1,px.size(),fp);fclose(fp);
}

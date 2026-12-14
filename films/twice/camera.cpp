// The base of each setup is a complete new lens integration. No readback from stills.
struct Lens{
 V f,a,b; float scale,focus;
 V rayAt(float u,float v) const{return (f+(a*u+b*v)*scale).unit();}
 V project(V p) const{V v=p-eye;float z=v.dot(f);return {v.dot(a)/(scale*z),v.dot(b)/(scale*z),z};}
};
Lens lens;
void choose(int shot){
 camera(0);
 switch(shot){
 case 2:eye={-3.15,.28,7.3};target={-4.78,-.34,3.24};fov=34;aperture=.027;break;
 case 3:eye={-.43,.80,2.42};target={-1.54,2.29,-3.64};fov=33;aperture=.029;break;
 case 4:eye={-.24,.31,-.34};target={-.94,.363,-3.24};fov=39;aperture=.042;break;
 case 6:eye={.2,.26,4.08};target={.899,.414,3.014};fov=59;aperture=.011;break;
 case 7:eye={1.24,.868,1.01};target={.275,.345,.065};fov=46;aperture=.014;break;
 case 8:eye={-.58,.377,3.88};target={-1.01,1.44,-3.65};fov=48;aperture=.018;break;
 case 9:eye={.714,1.23,1.17};target={.252,.282,.195};fov=30;aperture=.012;break;
 case 10:eye={-.36,.849,2.23};target={.052,.455,.08};fov=32;aperture=.022;break;
 }
 V f=(target-eye).unit(),a=f.cross(Y).unit();
 lens={f,a,a.cross(f),tanf(fov*PI/360),(target-eye).len()};
}
struct Tap{V c;float depth;V spot;};
int shot,W,H;
vector<Tap> integrate(int S,int x0=0,int x1=0,int y0=0,int y1=0){
 if(!x1){x1=W;y1=H;}
 vector<Tap> img((x1-x0)*(y1-y0));
 #pragma omp parallel for schedule(dynamic,3)
 for(int j=y0;j<y1;j++)for(int i=x0;i<x1;i++){
  V c;float t=0;
  for(int k=0;k<S;k++)for(int h=0;h<S;h++){
   seed=((1+i+j*W)*3173197103u)^((k*S+h+1)*2647529111u);R();R();
   V dir=lens.rayAt(2*((i+(k+R())/S)/W)-1,.5f-(j+(h+R())/S)/H);
   unsigned keep=seed;
   float angle=TAU*((h+R())/S+k*.618034);
   float r=sqrtf((k+R())/S)*aperture;
   V off=(lens.a*cosf(angle)+lens.b*sinf(angle))*r;
   dir=(dir*(lens.focus/dir.dot(lens.f))-off).unit();seed=keep;
   float l;c=c+clampV(incoming(eye+off,dir,l),0,16);t+=min(30.f,l);
  }
  float x=(2*(i+.5f)/W-1),y=.5f-(j+.5f)/H;
  c=c/(S*S);t=t/(S*S);
  V dir=lens.rayAt(x,y);
  seed=(1+i+j*W)*11715491u;
  if(!(flags&16))c=c+dust(dir,t);
  V light;
  if(shot>=5){
   Hit hit;
   if(hit.find(eye,dir,30)){
    V hitP=eye+dir*hit.t,N=hit.normal;
    V origin=setID==1?V(-.53,1.49,.79):V(-.72,.96,.36);
    V delta=origin-hitP;float r=delta.len();V L=delta/r;
    int m=hit.mat.k;V base=hit.mat.c;
    if(!(flags&2)&&m<TYPE)surfaces(m,base,N,hitP);
    float lambert=sat(N.dot(L));
    if(lambert>.001&&!blocked(hitP+hit.normal*.0016f,L,r-.005))
     light=(base*lambert+V(.137f*powf(sat(N.dot((L-dir).unit())),43)))*V(.74,.932,1.21)*(4.86f/(.49f+r*r));
   }
  }
  img[(j-y0)*(x1-x0)+i-x0]={c*(exposure*(1-.256f*(x*x+2*y*y))),t,light};
 }
 return img;
}

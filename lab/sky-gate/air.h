// Depth indexed front-to-back integration, world space. Alpha stores transmittance.
struct Air {V radiance; float tr=1;};
constexpr int AW=384,AH=216,AZ=60;
Air shafts[AH+1][AW+1][AZ+1];
float cumulus(V p){
 float x=p.x*.031,z=p.z*.031;
 float y=p.y+(scene==2?17.f:scene==3?24.f:18.f);
 if(y>26||y<-55)return 0;
 float base=fb(x,z,4);
 float warp=N(x*2.1+y*.087,z*2.6);
 float peak=41*(base-.45)+6*warp+5*fb(x*6,z*6+y*.28,3);
 return sat((peak-y)*.16f)*sat((y+55)*.08);
}
void atmospherePass(){
 #pragma omp parallel for schedule(dynamic)
 for(int j=0;j<=AH;++j)for(int i=0;i<=AW;++i){
  V d=(dirV+(rightV*(2.f*i/AW-1)+upV*((AH-2.f*j)/AW))*fov).unit();
  Air a;float prev=0;
  float sunward=powf(sat(d.dot(sun)),12);
  for(int k=1;k<=AZ;k++){
   float t=.082f*k*k,l=t-prev;
   V p=eye+d*(prev+.5*l);
   prev=t;
   if(a.tr>.003){
    float fogD=density*(scene==2?1.07f:.68f);
    V color=mist*(.74+.43*flash)+solar*(.21*sunward);
    if(scene==1){
     float band=expf(-.51*abs(p.y-1.1));
     fogD*=.61+band*.78;
     bool lit=!blocked(p,sun,56);
     color=lit?V(.32,.68,.74)*(.56+sunward*.71):V(.042,.144,.174);
    }else{
     float cloud=cumulus(p);
     if(cloud>.001){
      float shade=expf(-(.65*cumulus(p+sun*4)+1.39*cumulus(p+sun*12)+1.22*cumulus(p+sun*25)));
      V fill=scene==3?V(.062,.076,.136):V(.177,.256,.369);
      V c=fill+solar*((.39+.16*sunward)*shade)+V(.6,.76,1)*flash;
      float extinction=cloud*.137;
      color=mix(color,c,extinction/(fogD+extinction));fogD+=extinction;
     }
     if(scene==2)fogD+=.0035*ease(95,251,t);
     if(scene==3){
      float band=fb(.023*p.x,.034*p.z+.01*p.y,4);
      fogD*=.32+2.33*band;
      color=color+V(.069,.112,.17)*band*(.22+sunward*1.78);
     }
    }
    float u=expf(-l*fogD);
    a.radiance=a.radiance+color*(a.tr*(1-u));a.tr*=u;
   }
   shafts[j][i][k]=a;
  }
 }
}
V scatter(V c,V d,float t){
 float z=d.dot(dirV)*fov;
 if(z<=0)return mix(c,mist,1-expf(-density*t));
 float x=(1+d.dot(rightV)/z)*AW*.5,y=(AH-d.dot(upV)/z*AW)*.5;
 if(x<0||x>AW||y<0||y>AH)return mix(c,mist,1-expf(-density*t));
 float h=min(float(AZ),sqrtf(t/.082f));
 int i=min(AW-1,int(x)),j=min(AH-1,int(y)),k=min(AZ-1,int(h));
 auto val=[&](int u,int v,int w){auto a=shafts[v][u][w];return c*a.tr+a.radiance;};
 auto slice=[&](int w){return mix(mix(val(i,j,w),val(i+1,j,w),x-i),mix(val(i,j+1,w),val(i+1,j+1,w),x-i),y-j);};
 return mix(slice(k),slice(k+1),h-k);
}

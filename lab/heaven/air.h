// World-space cloud deck and occluded haze on a depth grid.
struct Air{V c;float tr=1;};
constexpr int AW=352,AH=198,AZ=70;
Air air[AH+1][AW+1][AZ+1];
float cloud(V p){
 if(p.y>48){float h=p.y-258;float v=fb(p.x*.005+.01*T,p.z*.005,5)+.31*fb(p.z*.022,h*.026+p.x*.019,4);float upper=.083*ease(.663,.936,v)*ease(90,295,-p.z-465)*ease(82,14,abs(h));
  float wisp=.038*ease(.68,.86,v)*ease(140,345,abs(p.x))*ease(105,37,abs(p.y-323));
  return upper+wisp;}
 float x=p.x*.013+T*.005,z=p.z*.011;
 float y=100*(fb(x,z,5)-.61)+18*(fb(x*3.7+p.y*.042,z*4,4)-.45);
 return ease(-4,15,y-p.y);
}
void atmospherePass(){
 #pragma omp parallel for schedule(dynamic,3)
 for(int j=0;j<=AH;j++)for(int i=0;i<=AW;i++){
  V d=(dirV+(rightV*(i*2.f/AW-1)+upV*((AH-2.f*j)/AW))*fov).unit();
  float last=0,glint=powf(sat(d.dot(sun)),16);
  Air a;
  for(int k=1;k<=AZ;k++){
   float t=.00355f*k*k*k,u=(t+last)*.5,step=t-last;last=t;
   if(a.tr>.004){
    V p=eye+d*u;
    float b=cloud(p),low=expf(-abs(p.y-16)*.042);
    float airD=.000425+.0038*low,water=.106*b;
    float sunlit=1;
    if(u<237&&p.y<380)sunlit=blocked(p,sun,385)?.22:1;
    V col=mix(V(.082,.17,.26),mist+solar*(.27*glint),sunlit*.93);
    if(b>.001){
     float light=sunlit*expf(-.76*cloud(p+sun*9)-1.36*cloud(p+sun*26)-.9*cloud(p+sun*48));
     V fog=V(.198,.282,.395)+solar*((.235+.33*glint)*light);
     col=mix(col,fog,water/(water+airD));
    }
    float tr=expf(-step*(airD+water));
    a.c=a.c+col*((1-tr)*a.tr);a.tr*=tr;
   }
   air[j][i][k]=a;
  }
 }
}
bool clearAir=false;
V scatter(V c,V d,float t){
 if(clearAir)return c;
 float z=d.dot(dirV)*fov;
 if(z<=0)return mix(c,mist,1-expf(-density*t));
 float x=(1+d.dot(rightV)/z)*AW*.5,y=(AH-d.dot(upV)/z*AW)*.5;
 if(x<0||x>AW||y<0||y>AH)return mix(c,mist,1-expf(-density*t));
 float h=min(float(AZ),cbrtf(t/.00355f));
 int i=min(AW-1,int(x)),j=min(AH-1,int(y)),k=min(AZ-1,int(h));
 auto val=[&](int u,int v,int w){auto a=air[v][u][w];return c*a.tr+a.c;};
 auto slice=[&](int w){return mix(mix(val(i,j,w),val(i+1,j,w),x-i),mix(val(i,j+1,w),val(i+1,j+1,w),x-i),y-j);};
 return mix(slice(k),slice(k+1),h-k);
}

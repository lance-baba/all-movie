struct SurfaceInfo {V n;float dist,vis,ao;V direct,fill;int actor;};
thread_local SurfaceInfo group;
const int suns=getenv("SUNS")?atoi(getenv("SUNS")):1;
float sunshine(V p){
 V dir=(sun+ball()*.013f).unit();
 float visible=!blocked(p,dir,2000);
 if(suns==1)return visible;
 unsigned keep=seed;
 for(int i=1;i<suns;i++)visible+=!blocked(p,sun+ball()*.013f,2000);
 seed=keep;return visible/suns;
}

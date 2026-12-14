// Tap a single call boundary in the unmodified CPU pipeline.
void showers(vector<V>&,const vector<float>&,int,int,V,V,V,float);
extern "C" void recordRain(vector<V>& rgb,const vector<float>& depths,
                           int w,int h,V f,V a,V b,float scale){
 if(w!=1600||h!=800||!getenv("LAYER"))exit(10);
 storeLayer(getenv("LAYER"),w,h,7,rgb,depths,f,a,b,scale);
 showers(rgb,depths,w,h,f,a,b,scale);
}

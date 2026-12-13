// A direction-indexed sky. Bake the high octave gas bands once, never a shot.
constexpr int BW=3600,BH=2160;
V *background;
V starfield(float x,float y){
 float dot=0;
 for(float g:{260.f,85.f,28.f}){
  float u=x*g,w=y*g;
  int i=floorf(u),j=floorf(w);
  float h=hash2(i,j);
  if(h<.938f)continue;
  float a=u-i-.5f,b=w-j-.5f,z=(a*a+b*b)*(g<30?1300:255);
  dot+=max(0.f,(h-.938f)*22)*expf(-z);
 }
 return V(.002,.004,.011)+V(.72,.87,1)*dot;
}
V atmosphere(float u,float v){
 float x=u*.952f+v*.306f,y=-u*.306f+v*.952f;
 float a=x-.28f,b=y+1.13f,r=sqrtf(a*a+b*b);
 V space=starfield(u,v);
 float band=y+.082f-x*.055f;
 if(r<1.12f){
  V n=V(a,b,sqrtf(1.2544f-r*r))/1.12;
  float lat=asinf(n.y*.966f-.258f*n.z)*1.6f;
  float w=fb(x*5,y*6);
  float e=lat+.034f*w+.03f*fb(x*4+w,y*28+w*3);
  float storm=fb(x*19+w*2,lat*120+w*7,7);
  float q=fb(e*38,7)+.23f*fb(e*270,2)+.36f*(storm-.5f);
  V paint=mix(V(.12,.235,.33),V(.91,.67,.38),smooth(sat(q*1.79f-.6f)));
  paint=mix(paint,V(.91,.84,.71),sat((q-.58f)*3.1f));
  float lam=sat(n.dot(V(-.91,.32,-.31))+.035f);
  space=paint*(.018f+.6f*lam+.031f*storm)+V(.021,.105,.23)*powf(r/1.12,8)*(.3f+lam*3);
  space=space+V(.65,.88,1.05)*powf(r/1.12,86)*(.07f+lam);
 }else{
  space=space+V(.13,.36,.57)*expf(-53*(r-1.12f))*sat(.6f-a);
 }
 float rs=abs(band+.008f*sinf(x*1.82f));
 if(rs<.087f&&rs>.003f){
  float g=fb(rs*600,x*.5f,5);
  float f=(.19f+g)*smooth(sat((.087f-rs)*150))*smooth(sat((rs-.003f)*800));
  if(rs>.041&&rs<.048)f*=.04;
  if(rs>.018&&rs<.019)f*=.1;
  space=mix(space,V(.91,.76,.57)*(.66f+.18f*x)*g,sat(f));
 }
 float d=hypotf(x+.62f,y+.018f);
 return space+V(1,.7,.39)*(.00033f/(d*d+.00002f)+.22f*expf(-9*d));
}
void skycache(bool write){
 background=new V[BW*BH];
 if(write){
 #pragma omp parallel for schedule(dynamic,4)
 for(int j=0;j<BH;j++)for(int i=0;i<BW;i++)
 background[j*BW+i]=atmosphere((i-BW*.5f)/1100,(j-BH*.5f)/1100);
 auto f=fopen("orb.bin","wb");fwrite(background,12,BW*BH,f);fclose(f);
 }else{auto f=fopen("orb.bin","rb");if(!f||fread(background,12,BW*BH,f)!=BW*BH)exit(4);fclose(f);}
}
V env(V d){
 float inv=1100.f/max(.42f,-d.z);
 float u=d.x*inv+BW*.5f,v=d.y*inv+BH*.5f;
 if(u<0||v<0||u>=BW-1||v>=BH-1||d.z>-.12f)return V(.002,.006,.014);
 int a=u,b=v;V *p=background+b*BW+a;
 return mix(mix(p[0],p[1],u-a),mix(p[BW],p[BW+1],u-a),v-b);
}

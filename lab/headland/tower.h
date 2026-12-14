enum Marine{LIME=37,STRIPE,BASALT,STEEL,TARNISH,CAST,LEADED,GLAZE,SLATE,COPPER,DOOR,SIGN,LENS,CORD,GULL,POOL};
const M whitewash(0xd8cdb9,LIME),red(0xa53220,STRIPE),ledge(0x8c8b7c,CAST),granite(0x454444,BASALT),metal(0x31393a,STEEL),rust(0x70422a,TARNISH),green(0x295450,DOOR),pane(0x123342,GLASS),soot(0x1e2020,SLATE),lip(0x566356,COPPER);
const V twin(49,-5.45,-70);
constexpr float tilt=.31f;
V up2(sinf(tilt),cosf(tilt),0),across(cosf(tilt),-sinf(tilt),0);
const V head(0,20.63,0);
V head2=twin+up2*20.63;
V front2=Z*.817f-across*.5767f;
void drum(float low,float high,float r,float top,M m,int n=112){
 pipe(Y*low,Y*high,r,m,n,top);
}
void window(float h,float r,float angle,float w=.52,float height=1.07){
 V out=disk(angle);auto old=place(Y*h+out*r,Y.cross(out),Y,out);
 box({0,0,.062},{w+.18f,height+.16f,.34},whitewash);
 box({0,0,.233},{w,height,.06},metal);
 box({0,0,.265},{w-.074f,height-.074f,.015},soot);
 panel({0,0,.279},X*(w-.068),Y*(height-.055),pane);
 for(int i=-1;i<=1;i++)box({0,i*height/3.3f,.295},{w,.029,.035},metal);
 box({0,0,.295},{.025,height,.029},metal);
 for(int i:{1,-1})box({0,i*(height*.5+.079),.093},{w+.31f,.103,.48},ledge);
 F=old;
}
void hoops(float r,float base,int count,float high,bool full=true){
 for(int i=0;i<count;i++){
  if(!full&&(i==count/4||i==count/4+1))continue;
  V p=disk(TAU*i/count)*r+Y*base;
  pipe(p,p+Y*high,.025,metal,9);
  pipe(p,p+Y*.126,.062,rust,9);
  for(float dy:{high*.45f,high}){
   pipe(p+Y*dy,disk(TAU*(i+1)/count)*r+Y*(base+dy),.021,metal,8);
   pipe(p+Y*(dy-.036),p+Y*(dy+.038),.041,metal,9);
  }
 }
}
void lighthouse(bool replica){
 auto old=F;
 if(replica)place(twin,up2.cross(front2),up2,front2);
 drum(-1,3.57,4.77,3.97,ledge);
 drum(3.54,3.73,4.02,4.02,ledge);
 drum(3.68,4.64,3.14,3.08,granite);
 drum(4.62,4.84,3.16,3.07,ledge);
 auto radius=[](float y){return 2.94f-(y-4.8f)*.083f;};
 float base=4.8;
 for(float h:{9.48f,13.62f,17.96f}){
  drum(base,h,radius(base),radius(h),base==9.48f?red:whitewash);base=h;
 }
 for(float h:{4.94f,9.46f,13.63f,17.72f}){
  drum(h-.046,h+.052,radius(h)+.071,radius(h)+.054,ledge);
  drum(h-.086,h-.046,radius(h)+.04,radius(h)+.04,metal);
 }
 for(int i=0;i<4;i++){
  float h=6.59+i*3.02;
  window(h,radius(h)-.046,3.06-.34*(i%2));
  window(h-.36,radius(h)-.01,.347+.44*(i%2));
  window(h+.35,radius(h)-.003,4.82);
 }
 // A sealed entrance and the stencilled number on the upper drum.
 box({0,5.119,2.887},{1.92,2.915,.662},whitewash);
 box({0,5.069,3.209},{1.46,2.661,.106},metal);
 for(int i=-4;i<5;i++)box({.142f*i,5.07,3.271},{.138,2.53,.079},green.scale(R(.62,1.25)));
 for(int s:{1,-1}){
  box({s*.795,5.107,3.265},{.132,2.792,.204},ledge);
  beam({-.705,5.042+s*.724,3.394},{.734,5.042-s*.724,3.389+s*.039},.18,.058,rust);
  for(int i:{-1,1})pipe({i*.569,5.05-s*i*.579,3.327},{i*.569,5.05-s*i*.579,3.48},.024,metal,8);
 }
 box({0,6.625,3.101},{2.18,.213,1.018},ledge);
 box({0,6.742,3.131},{2.257,.051,1.016},metal);
 for(int s:{1,-1})box({0,5.108+s*.983,3.345},{1.381,.11,.053},rust);
 // Downspout with real supports.
 for(int i=0;i<5;i++){
  float y=4.18+2.755*i;
  V u=disk(2.24);
  V a=Y*y+u*(radius(y)+.193),b=Y*(y+2.757)+u*(radius(y+2.757)+.193);
  pipe(a,b,.073,lip,14);
  pipe(a,mix(a,b,.053f),.096,metal,12);
  pipe(a,a-u*.27,.047,rust);
 }
 drum(17.93,18.74,1.87,2.654,whitewash);
 drum(18.725,19.038,2.79,2.79,metal);
 drum(19.035,19.137,2.815,2.81,rust);
 for(int i=0;i<26;i++){
  V v=disk(i*TAU/26);
  beam(Y*17.77+v*1.839,Y*18.775+v*2.72,.113,.108,metal);
 }
 hoops(2.676,19.1,23,1.087);
 drum(19.12,19.68,1.72,1.705,red);
 for(float y:{19.24f,19.55f,19.673f,21.57f,21.68f}){
  drum(y,y+.046,1.771,1.771,metal);
  for(int i=0;i<36;i++)oval(disk(TAU*i/36)*1.775+Y*(y+.023),V(.018),rust,6);
 }
 drum(19.68,19.776,1.772,1.782,metal);
 drum(19.766,19.88,1.204,1.04,metal);
 for(int i=0;i<20;i++){
  float a=i*TAU/20;V q=disk(a)*1.662f,r=disk(a+TAU/20)*1.662f;
  pipe(q+Y*19.73,q+Y*21.62,.036,metal,10);
  quad(q+Y*19.76,r+Y*19.76,r+Y*21.57,q+Y*21.57,pane);
  pipe(q+Y*20.327,r+Y*20.327,.015,metal,7);
  if(i%2)pipe(q+Y*19.78,r+Y*21.57,.015,metal,6);
  pipe(q*1.177+Y*21.854,q*.208+Y*22.932,.027,metal,7);
 }
 for(int i=-13;i<=13;i++){
  float y=20.63+i*.056f,r=.827-.194*sq(i/13.f);
  drum(y-.027,y+.027,r,r-.027,M(V(replica?.8:1,.61,.3),LENS),60);
 }
 for(int i=0;i<7;i++)pipe(Y*19.8+disk(i*TAU/7)*.83,Y*21.58+disk(i*TAU/7)*.83,.019,metal,7);
 drum(21.56,21.718,1.74,2.11,metal);drum(21.71,21.823,2.12,2.11,lip);
 drum(21.813,22.92,2.04,.346,red);drum(22.9,23.08,.41,.39,metal);
 oval(Y*23.19,V(.275),lip,28);
 drum(23.195,24.82,.056,.019,metal,12);
 pipe({-.64,24.15,0},{.64,24.15,0},.024,metal);
 if(!replica){
  for(int i:{-1,1}){
   float x=.26*i;
   pipe({x,19.12,-2.17},{x,22.47,-2.17},.024,rust);
   pipe({x,22.45,-2.17},{x,22.45,-.91},.024,rust);
  }
  for(int i=0;i<12;i++)pipe({-.26,19.24+i*.28,-2.17},{.26,19.24+i*.28,-2.17},.019,metal);
 }
 F=old;
}
void cottage(){
 auto old=place({-6.14,3.27,-.83});
 box({0,.998,0},{5.38,4.98,4.51},whitewash);
 for(int s:{-1,1}){
  tri({-2.69,3.48,2.255*s},{2.69,3.48,2.255*s},{0,4.87,2.255*s},whitewash);
  beam({0,4.9,0},{s*3.06,3.345,0},5.334,.188,soot);
  for(int i=-20;i<=20;i++)pipe({0,4.983,i*.131},{s*3.058,3.403,i*.131},.028,metal,6);
  pipe({s*2.989,3.285,-2.687},{s*2.989,3.285,2.687},.091,lip);
  pipe({s*2.677,3.254,2.315},{s*2.677,0,2.315},.089,metal,10);
  pipe({s*2.677,3.194,2.315},{s*3.026,3.264,2.315},.091,metal);
 }
 pipe({0,4.98,-2.72},{0,4.98,2.72},.119,metal,13);
 for(float x:{-1.74f,-.15f,1.59f}){
  auto o=place({x,1.976,2.29});
  box({},{1.078,1.629,.131},green);
  box({0,0,.067},{.91,1.43,.033},soot);
  panel({0,0,.091},X*.9,Y*1.43,pane);
  box({0,0,.118},{.054,1.43,.058},whitewash);
  for(int j:{-1,1})box({0,.233*j,.116},{.906,.048,.048},whitewash);
  box({0,-.854,.024},{1.224,.142,.307},ledge);
  F=o;
 }
 for(float y:{4.4f,5.63f})box({-1.412,y,-.917},{y>5?.706:.61,y>5?.19:2.46,.653},M(0x864c37,STRIPE));
 pipe({-1.412,5.69,-.917},{-1.412,6.14,-.917},.189,metal,12);
 F=old;
}

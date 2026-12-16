// Choreography for the first ascent only, in seconds and metres.
namespace wind {
float air(float t){return ease(16.69,17.11,t);}
float ride(float t){return ease(18.49,19.13,t);}
float lift(float t,int j){
 float lead=j<0;
 float peak=lead?17.30f:17.54f;
 float folded=ease(16.73,peak,t)*ease(lead?18.98:19.11,peak,t);
 float reach=ease(18.05,18.53,t)*ease(lead?18.98:19.11,18.53,t);
 return (lead?.39:.195)*folded+(lead?.063:.094)*reach;
}
float pitch(float t,int j){
 return (j<0?.26:.58)*ease(16.72,17.36,t)*ease(18.93,17.69,t);
}
float board(float z){return .027f-.028f-.004f*(.84f-z)/2.45f;}
V ankle(float t,int j){
 float z=j*(.245+.101*pulse(17.57,.47,t))+.09*pulse(17.49,.44,t);
 return V(j*.083,.105+board(z-.055)+lift(t,j),z);
}
float bank(float t){
#ifdef SERENE
 return .067*sin((t-19)*3)*ride(t)*ease(23.64,21.52,t)+.058*pulse(17.64,.45,t);
#endif
 return .067*sin((t-19)*3)*ride(t)+.058*pulse(17.64,.45,t);}
float load(float t){return .157*pulse(19.15,.168,t)+.021*pulse(19.72,.29,t);}
float gust(float t){
 return .54+.26*ease(16.7,17.4,t)-.23*pulse(18.7,.37,t)+.38*ease(19,20.5,t);
}
// Integrate tangent directions, not point offsets, so the tail cannot stretch.
using Train=array<V,33>;
Train train(V root,int j,float t){
 Train p;p[0]=root;
 for(int i=1;i<=32;i++){
 float u=i/32.f,s=t-.34*u,phase=8.5*s+j*.88-3*u;
 float a=gust(s)*1.36+.32*sin(phase)*u-.49*load(s);
#ifdef BREEZE
 a=gust(s)*1.22+.62*sin(phase)*u+.24*sin(4*t-6*u)-.15-.49*load(s);
#endif
 V direction(.16*j+.22*sin(phase*.79)*u+.65*bank(s),-cos(a),sin(a));
#ifdef BREEZE
 p[i]=p[i-1]+direction.unit()*((j<0?1.24f:1.06f)/32);
#else
 p[i]=p[i-1]+direction.unit()*((j<0?.81f:.735f)/32);
#endif
}
 return p;
}
void panels(V waist,M cloth,M trim){
 for(int j:{-1,1}){
 auto p=train(waist+V(.097*j,.013,.116),j,T);
 auto hem=[&](int i,float w){
 float u=i/32.f,angle=.38*sin(7*(T-u*.34)+j)*u;
 V along=(p[min(32,i+1)]-p[max(0,i-1)]).unit();
 V out=along.cross(X).unit();
#ifdef BREEZE
 angle+=.58*j+.45*sin(6*T-7*u+j);
 float fold=w*(.117+.116*sin(PI*u)-.032*u*u);
#else
 float fold=w*(.104+.033*sin(PI*u)-.052*u*u);
#endif
 return p[i]+(X*cos(angle)+out*sin(angle))*fold+out*(.012*sin(6*w+3*u+j)*(.4+.6*u))
  -along*(.061*w*w*u*u);};
#ifdef BREEZE
 silkGrid(32,32,false,[&](float k,float u){return hem(roundf(32*u),2*k-1);},
 [&](float k,float u){return (u>.955||k<.035||k>.965)?trim:(u>.916||k<.065?threadM:cloth);});
#else
 for(int i=0;i<32;i++)for(int k=-10;k<10;k++){
 float w=k*.1;
 M dye=i==30||k==-10?threadM:(i==31||k==9?trim:cloth);
 quad(hem(i,w),hem(i+1,w),hem(i+1,w+.1),hem(i,w+.1),dye);}
#endif
 }}
}

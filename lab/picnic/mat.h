namespace picnic {
const float top=.015;
const M binding(0xaa3821,29),linenTop(0xf6b56e,BLANKET),seam(0xffcb88,28);
float height(float x,float z){
 float r=smooth(sat((max(abs(x)/1.1f,abs(z)/.82f)-.806)*5.15));
 return top+r*(.006+.005*sin(15*x+17*z)+.004*sin(22*x-14*z)+.005*cos(28*x-23*z)+.019*exp(-94*((x-.91)*(x-.91)+(z-.8)*(z-.8))));
}
V fabric(float u,float v){
 float x=u*1.10,z=v*.82;
 float a=smooth(sat((abs(x)-.945f)*6.45)),b=smooth(sat((abs(z)-.702f)*8.47));
 float r=a*b;
 x+=a*(.004*sin(17*z)+.002*sin(31*z-.1))-r*u*.028;
 z+=b*(.004*cos(15*x)+.002*cos(32*x))+v*(.003*sin(7*x)-r*.026);
 return {x,height(x,z),z};
}
void rug(){
 grid([](float u,float v){return fabric(u*2-1,v*2-1);},linenTop,284,218);
 for(int j:{0,1})for(int s:{-1,1}){
  auto edge=[&](float t,float inset){return j?fabric((2*t-1)*(1-inset/1.1f),s*(1-inset/.82f)):fabric(s*(1-inset/1.1f),(2*t-1)*(1-inset/.82f));};
  grid([&](float t,float u){return edge(t,u*.031)+Y*(.0015+.0012*sin(PI*u));},binding,200,6);
  grid([&](float t,float u){V a=edge(t,0);a.y=(a.y+.0016)*u;return a;},binding.scale(.62),220,1);
  for(int i=0;i<230;i++){
   float t=i/230.f,f=(i+1)/230.f;
   pipe(edge(t,0),edge(f,0),.0042,binding,8);
   pipe(edge(t,.029)+Y*.0017,edge(f,.029)+Y*.0017,.0014,seam,6);
   pipe(edge(t,.009)+Y*.0026,edge(t+.0028,.009)+Y*.0026,.00065,seam,5);
  }
 }
 // Two cotton handles laid flat on the far edge, sewn into the binding.
 for(int q:{-1,1}){
  auto handle=[&](float t,float v){
   float x=.28*q+.122*cos(t*PI);
   float z=-.804+.102*sin(t*PI);
   x+=cos(t*PI)*(v-.5)*.022;z+=sin(t*PI)*(v-.5)*.022;
   return V(x,height(x,z)+.0035+.012*sin(PI*t),z);
  };
  grid(handle,M(0xd9964f,29),67,6);
  for(int s:{0,1})suv::trace([&](float t){return handle(t,s);},.00137,binding,56);
 }
}
}

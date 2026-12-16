// Position-based guide chains. Replay a bounded history for deterministic
// seeking, even when a worker starts mid-shot. Coordinates relative to the tie.
using Guide=array<V,17>;
Guide simulate(float time,float run,float spread,float lean,int id){
 Guide p,prev;
 float seedAngle=2.4*id,len=.034+.007*hash2(id,3);
 V root=disk(seedAngle)*.017+V(0,.023,0);
 for(int i=0;i<=16;i++)prev[i]=p[i]=root+V(.01,-.8,.6)*len*i;
 for(int frame=-96;frame<=0;frame++){
 float t=time+frame/96.f;
 Look g=focus(t);
 float yaw=g.yaw;
 float gust=1.65+5.3*run+6*spread;
#ifdef SERENE
 gust+=15*ease(19.6,23.5,t);
#endif
 V fixed=V(-.053*sin(yaw),.016*run*cos(22.87*t),.053*(cos(yaw)-1));
 p[0]=fixed+V(root.x*cos(yaw)-root.z*sin(yaw),root.y,root.z*cos(yaw)+root.x*sin(yaw));
 for(int i=1;i<=16;i++){
 float f=i/16.f;
 V wind=V(3.9*sin(5*t-3*f+id*.22)+3*lean,-9.81+1.4*cos(6*t+seedAngle),gust*(1+.15*sin(t*6+seedAngle)));
#ifdef BREEZE
 float flick=sin(7.3*t-5*f+.09*id)+.44*sin(4.1*t-3*f);
 wind=wind+V(9*cos(5*t-5*f+.24*id),19*flick,6*flick)*f;
#endif
 V q=p[i];
 p[i]=q+(q-prev[i])*.938+wind/(96*96);
 prev[i]=q;}
 for(int pass=0;pass<14;pass++){
 for(int i=1;i<=16;i++){
 V diff=p[i]-p[i-1];
 V correction=diff-diff.unit()*len;
 if(i>1)p[i-1]=p[i-1]+correction*.47;
 p[i]=p[i]-correction*(i>1?.53:1.);
 // Clear the occiput, raised collar and upper back.
 float back=.009+.062*ease(.01,-.068,p[i].y)+.05*ease(-.14,-.23,p[i].y);
 p[i].z=max(p[i].z,back);
 if(i<=3)p[i].z=max(p[i].z,p[0].z+.028f*i);
 }}
 if(frame!=0)continue;
 // Project outward from the root. Preserve the clearance plane wherever
 // reachable while restoring the exact segment length.
 for(int i=1;i<=16;i++){
 V a=p[i-1],v=(p[i]-a).unit()*len;
 float z=.009+.062*ease(.01,-.068,p[i].y)+.05*ease(-.14,-.23,p[i].y);
 if(i<=3)z=max(z,p[0].z+.028f*i);
 if(a.z+v.z<z){
 float dz=min(len,z-a.z);
 V side=V(v.x,v.y,0);if(side.len()<1e-6)side=-Y;
 v=side.unit()*sqrtf(max(0.f,len*len-dz*dz))+Z*dz;}
 p[i]=a+v;}
 }
 V right=disk(focus(time).yaw),rear=right.cross(Y);
 V origin=p[0];for(auto &v:p)v=V((v-origin).dot(right),v.y-origin.y,(v-origin).dot(rear))+root;
 return p;}
void pony(V tie,float run,float spread,float lean){
 for(int j=0;j<12;j++){
 auto path=simulate(T,run,spread,lean,j);
 for(int k=0;k<12;k++){
 int id=j*12+k;
 V off=disk(2.4*k)*(.004+.012*hash2(id,5));
 auto point=[&](float t){
 int i=min(15,int(t));float u=t-i,v=t/16;
 V a=path[max(0,i-1)],b=path[i],c=path[i+1],d=path[min(16,i+2)];
 V guide=mix(b,c,smooth(u))+((c-a)*(1-u)-(d-b)*u)*(.5*u*(1-u));
#ifdef BREEZE
 guide=guide+V(.066*sin(5.7*T-4*v+.087*j),.081*sin(7.1*T-5*v+.093*j),.105)*v*v;
#endif
#ifdef BREEZE
 return tie+guide+off*(.61+.37*v)+V(.009*sin(9*v+id),.011*sin(4*v+id),.017*cos(v*6+id))*v*v;};
#else
 return tie+guide+off*(.61+v)+V(.022*sin(9*v+id),.025*sin(4*v+id),.024*cos(v*6+id))*v*v;};
#endif
 M color=braid.scale(.49+hash2(id,23));
 for(int i=0;i<16;i++){
#ifdef BREEZE
 float r=(k<3?.007:.0017)*(1-i*.041);
#else
 float r=(k<3?.0035:.00127)*(1-i*.047);
#endif
 int samples=i<6?3:1;
 for(int s=0;s<samples;s++)
 pipe(point(i+s/float(samples)),point(i+(s+1.f)/samples),r,color,4,i==15?.00017:r*.95,false);}
 }}}

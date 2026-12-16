// Ground remains at village level inside the path and under the roofs.
float riverbed(float z){return 21*sin(z*.041)+11*cos(z*.071);}
float massif(float x,float z){
 float r=hypotf(x*.87,z+119);
 float a=x*.0091,b=z*.0084;
 float u=a+.65*fb(a-.5,b,4),v=b+.62*fb(a,b+7,4);
 float spine=1-abs(2*fb(u,v,7)-1);
 float cuts=powf(spine,3.4)*(.46+.8*N(a*1.6,b*1.4));
 float h=.33*fb(a*4,b*3,5)+.72*cuts+.2*N(u*2,v*2);
 float flat=max(abs(x)*1.48f,-z-134);
 float valley=pulse(x-36*sin(z*.024),45,-16);
 float ground=-1.35+ease(37,125,flat)*(6+19*fb(a*2,b*2))+
 ease(60,354,r)*(21+91*h)*(1-.74*valley*ease(465,204,r))+
 ease(318,681,r)*(32+39*h);
 float bend=abs(x-riverbed(z));
 float channel=ease(0,74,bend-7)*ease(422,310,-z);
 float ravine=ease(117,178,-z)*ease(419,317,-z);
 float basin=ground+ease(116,152,-z)*ease(211,174,-z)*(3.9+3*fb(x*.18,z*.31,4));
 return mix(basin,-1.2f+channel*(4+19*fb(x*.09,z*.06,5))+.28f*ground,ravine*ease(160,69,bend))
 +ease(115,155,-z)*fb(x*.063,z*.064)*3
 +ease(116,158,-z)*ease(182,169,-z)*3;
}
void pine(V a,float h){
 pipe(a-Y*h*.18,a+Y*h,.033*h,0x40392e,4,.001,false);
 float c=R(.52,1.34);
 for(int n=0;n<12;n++){
 float t=n/13.f;
 V d=disk(n*2.4+a.x),e=a+Y*h*(.23+.72*t),b=e+d*(h*(.36-.29*t)*R(.61,1.18)),w=d.cross(Y)*h*(.22-.15*t);
 V p=b+Y*h*.115;
 M m=M(n%4?0x31412a:0x465436,37).scale(c*(.52+.61*t));
 V stem=mix(e,b,.54);
 tri(e,stem+w*.15,b,m.scale(.54));
 int bunch=hypotf(a.x,a.z+130)<145?9:3;
 for(int k=0;k<bunch;k++){
 V tip=mix(stem,b,R(.1,1.1))+w*R(-1,1)+Y*h*R(-.027,.069);
 V mid=mix(stem,tip,.6f),off=w*(bunch==3?.59:.34);
 quad(stem,mid-off,tip+Y*h*.044,mid+off,m.scale(R(.68,1.27)));}}
}
void watershed(){
 unsigned keep=seed;seed=711931;
 panel({0,1.16,-274},X*208,Z*228,M(0x345553,WATER));
 const int K=680;
 V prev[K+1];
 for(int j=0;j<=548;j++){
 V left,old;
 for(int i=0;i<=K;i++){
 float x=(i-340)*1.9f+R(-.48,.48),z=268-j*1.9f+R(-.48,.48);
 V p(x,massif(x,z),z);
 if(i&&j){
 V norm=(p-left).cross(p-prev[i]).unit();
 float slope=abs(norm.y);
 M m(mix(rgb(0x645c49),rgb(0x414a32),ease(.41,.91,slope)),37);
 quad(old,left,p,prev[i],m.scale(.64+.72*fb(.046*x,z*.038,3)));
 if(p.y>1.24&&p.y<38&&z<-145&&z>-323&&abs(x)<103){
 for(int k=0;k<9;k++){
 float u=hash2(k+i,j),v=hash2(k+j,i);
 V foot=u+v<1?left+(p-left)*u+(old-left)*v:prev[i]+(p-prev[i])*(1-v)+(old-prev[i])*(1-u);
 V edge=disk(k*2.4+v)*.097;
 if(foot.y>1.16){
 V peak=foot+Y*(.08+.36*v)+edge.cross(Y)*1.36;
 quad(foot-edge,peak-edge*.21,peak+edge*.2,foot+edge,M(0x48522d,37).scale(.45+u*.71));}}}
 if(slope>.57&&p.y>1.43&&p.y<141&&R()<.154&&N(x*.035,z*.034)>.32)pine(p,R(2.7,6.1)*(.62+N(x*.04,z*.03)));}
 old=prev[i];prev[i]=left=p;}}
 seed=keep;
 // Match the four random calls made by each legacy peak.
 for(int i=0;i<4*84;i++)R();
}

void outcrop(V a,V scale){
 unsigned keep=seed;
 for(int i=0;i<40;i++)R();
 unsigned next=seed;
 seed=keep;
 for(int k=0;k<3;k++){
 V o=a+disk(2.4*k)*k*.8;
 V size=scale*R(.42,.88);
 auto point=[&](float u,float v){
 V s=disk(u);
 float f=fb(s.x*1.8+o.x+v*.62,s.z*1.6+o.z+v,4);
 return o+size*(s*powf(sat(1-v*v),.46f)*(.54+.73*f)+Y*v*(.64+.49*f)+X*v*.31);};
 for(int i=0;i<21;i++)for(int j=0;j<9;j++){
 float u=i*TAU/21,r=u+TAU/21,v=j/9.f,b=v+1/9.f;
 quad(point(u,v),point(r,v),point(r,b),point(u,b),M(0x605845,ROCK).scale(R(.8,1.11)));}}
 seed=next;}

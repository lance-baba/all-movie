// Small-step position solver. All coordinates are body-relative, in metres.
// A closed bell sleeve and an open coat tail share the same constraint code.
namespace loom {
constexpr int sub=12;
constexpr float dt=1.f/(24*sub);
struct Link {int a,b;float rest,alpha,lambda;};
struct Cloth {
 int cols,rows;bool tube;
 vector<V> x,old,goal,last,rest;
 vector<float> inv;
 vector<Link> edges;
 int id(int i,int j)const{return clamp(j,0,rows)*cols+(tube?(i+cols)%cols:clamp(i,0,cols-1));}
 void link(int a,int b,float compliance){
 float r=(rest[a]-rest[b]).len();
 if(r>1e-5)edges.push_back({a,b,r,compliance/(dt*dt),0});}
 void init(int c,int r,bool closed){
 cols=c;rows=r;tube=closed;
 x.resize(c*(r+1));goal=last=rest=old=x;inv.resize(x.size());}
 void start(){
 x=last=old=goal;
 for(int j=0;j<=rows;j++)for(int i=0;i<cols;i++){
 int a=id(i,j);
 if(i+1<cols||tube){
 link(a,id(i+1,j),1.3e-6);
 if(j<rows){
 link(a,id(i+1,j+1),2.0e-5);
 link(id(i+1,j),id(i,j+1),2.0e-5);}}
 if(j<rows)link(a,id(i,j+1),6e-7);
 // Soft two-hop chord constraints approximate bending resistance.
 if(i+2<cols||tube)link(a,id(i+2,j),.00145);
 if(j+2<=rows)link(a,id(i,j+2),.00077);
 }}
 void evolve(int side,V root,V elbow,V wrist){
 bool fresh=edges.empty();if(fresh)start();
 int count=fresh?sub*5:sub;
 for(int it=1;it<=count;it++){
 float f=float(it)/count,t=T-dt*(count-it);
 for(int k=0;k<(int)x.size();k++)if(inv[k]){V follow=(goal[k]-last[k])*((tube?.70f:.58f)/count);x[k]=x[k]+follow;old[k]=old[k]+follow;}
 for(int j=0;j<=rows;j++)for(int i=0;i<cols;i++){
 int k=id(i,j);V anchor=mix(last[k],goal[k],f),p=x[k];
 if(!inv[k]){old[k]=p;x[k]=anchor;continue;}
 V n=(x[id(i+1,j)]-x[id(i-1,j)]).cross(x[id(i,j+1)]-x[id(i,j-1)]).unit();
 float s=t-.18*p.z,flight=ease(16.6,19.6,t);
 float gust=sin(6.7*s+4*p.x)+.53*sin(11.2*s-5*p.y+side);
 V wind(.85*sin(4*s+3*p.z)+.44*side,
  .35+1.78*gust+.78*sin(7*s+side*2-7*p.z),3.4+flight*3.25+.94*gust);
 V vel=(p-old[k])/dt,rel=wind-vel;
 float pressure=clamp(n.dot(rel),-8.f,8.f);
 V force=V(0,-9.81,0)+n*(pressure*abs(pressure)*(tube?.79:1.26))+rel*(tube?.38:1.21);
 if(tube)force=force+(anchor-p)*42;
 else force=force+X*(1.8*side);
 old[k]=p;x[k]=p+vel*(dt*.990)+force*(dt*dt);
 }
 for(auto& l:edges)l.lambda=0;
 for(int pass=0;pass<4;pass++){
 for(int q=0;q<(int)edges.size();q++){
 auto& l=edges[(pass+it)%2?q:edges.size()-1-q];
 int a=l.a,b=l.b;float wa=inv[a],wb=inv[b];
 if(wa+wb==0)continue;
 V d=x[a]-x[b];float len=d.len();if(len<1e-7)continue;
 float dl=(l.rest-len-l.alpha*l.lambda)/(wa+wb+l.alpha);
 l.lambda+=dl;d=d*(dl/len);x[a]=x[a]+d*wa;x[b]=x[b]-d*wb;
 }
 for(int k=0;k<(int)x.size();k++)if(inv[k]){
 V& p=x[k];
 if(tube){
 auto repel=[&](V a,V b,float r){
 V axis=b-a,v=p-a;V d=v-axis*sat(v.dot(axis)/max(1e-6f,axis.dot(axis)));
 if(d.len()<r)p=p+d.unit()*(r-d.len());};
 repel(root,elbow,.049);repel(elbow,wrist,.040);
 V d=p-mix(last[k],goal[k],f);float limit=.097+.282*float(k/cols)/rows;
#ifdef RIDGE
 float cuff=ease(.62,.91,float(k/cols)/rows)*ease(.44,.96,sin(TAU*(k%cols)/cols));
 p=p-d*(.075*cuff);
 d=p-mix(last[k],goal[k],f);
#endif
 if(d.len()>limit)p=p-d.unit()*(d.len()-limit);
 }else p.z=max(p.z,root.z-.024f);
 }}
 // Correct local tensile outliers near the moving pins before carrying velocity forward.
#ifdef RIDGE
 int rounds=it==count?60:5;
 if(tube)for(int round=0;round<rounds;round++){
#else
 if(tube)for(int round=0;round<5;round++){
#endif
 for(int i=0;i<(int)edges.size();i++){
 auto &l=edges[round%2?edges.size()-1-i:i];
 if(l.alpha>.15)continue;
 float w=inv[l.a]+inv[l.b];if(!w)continue;
 V d=x[l.b]-x[l.a];float len=d.len();
#ifdef RIDGE
 float target=clamp(len,.95f*l.rest,1.042f*l.rest);
 if(len!=target&&len>1e-7){
 V fix=d*((len-target)/(len*w));
#else
 if(len>l.rest*1.075f){
 V fix=d*((len-l.rest*1.075f)/(len*w));
#endif
 x[l.a]=x[l.a]+fix*inv[l.a];x[l.b]=x[l.b]-fix*inv[l.b];}
 }}
 }
 float peak=0,mean=0;int samples=0;
 for(auto l:edges)if(l.alpha<.15f&&(inv[l.a]||inv[l.b])){
 float strain=abs((x[l.a]-x[l.b]).len()/l.rest-1);peak=max(peak,strain);mean+=strain;samples++;}
 V tip=x[id(tube?3*cols/4:cols/2,rows)];
 fprintf(stderr,"cloth,%.4f,%d,%d,%.5f,%.5f,%.4f,%.4f,%.4f\n",T,side,int(tube),mean/samples,peak,tip.x,tip.y,tip.z);
 last=goal;
 }
 V surface(float u,float v)const{
 float a=u*(tube?cols:cols-1),b=v*rows;
 int i=int(a),j=int(b);a-=i;b-=j;
 auto spline=[](V p,V q,V r,V s,float t){
 return mix(q,r,smooth(t))+((r-p)*(1-t)-(s-q)*t)*(.5*t*(1-t));};
 auto row=[&](int l){return spline(x[id(i-1,l)],x[id(i,l)],x[id(i+1,l)],x[id(i+2,l)],a);};
 return spline(row(j-1),row(j),row(j+1),row(j+2),b);}
};
Cloth sleeves[2],tails[2];
M dye(float u,float v,float edge,M base){
 if(edge<.014)return M(0xdfbe81,33);
 if(edge<.032)return M(0x264557,33);
 if(edge<.044)return M(0xc7a26a,33);
 float fade=ease(.04,.93,v);
 float lace=sin(70*u+5*sin(29*u)+edge*60);
 V c=mix(base.c,V(.46,.58,.56),fade*.71);
 if(edge<.078+.013*lace)c=c*1.35;
 return M(c,33);}
void train(V waist,M cloth){
 for(int side:{-1,1}){
 auto& m=tails[side>0];if(m.x.empty())m.init(13,36,false);
 V root=waist+V(.093*side,.036,.108);
 for(int j=0;j<=m.rows;j++)for(int i=0;i<m.cols;i++){
 int k=m.id(i,j);float u=float(j)/m.rows,w=2.f*i/(m.cols-1)-1;
 float length=side>0?1.23:1.43;
 float width=.083+.167*ease(0,.6,u);
 m.rest[k]=V(w*width,0,u*length-.12*w*w*u*u);
 m.goal[k]=root+V(w*width+side*.13*u,-.36*u+.037*sin(5*w)*u,u*length+.008*cos(w*4));
 m.inv[k]=j>0;}
 m.evolve(side,root,root,root);
 silkGrid(48,90,false,[&](float u,float v){return m.surface(u,v);},
 [&](float u,float v){return dye(u,v,min(1-v,min(u,1-u)*.38f),cloth);});
 }}
}

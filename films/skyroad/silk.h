// Vertex normals and cloth coordinates are indexed by the actual actor triangles.
#ifdef LOOM
struct SilkVertex {V n;float u,v;V warp;};
#else
struct SilkVertex {V n;float u,v;};
#endif

vector<array<SilkVertex,3>> silkHits;
template<class Point,class Dye>
void silkGrid(int cols,int rows,bool loop,Point pt,Dye dye){
 int stride=cols+1;
 vector<V> points(stride*(rows+1));
 vector<SilkVertex> attr(points.size());
 for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
 int a=j*stride+i;
 float u=float(i)/cols,v=float(j)/rows;
 points[a]=pt(u,v);attr[a]={V(),u,v};}
 for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
 int a=j*stride+i,b=a+1,c=b+stride,d=a+stride;
 V normal=F.vec((points[c]-points[a]).cross(points[d]-points[b]));
 for(int k:{a,b,c,d})attr[k].n=attr[k].n+normal;}
 if(loop)for(int j=0;j<=rows;j++){
 int a=j*stride,b=a+cols;
 attr[a].n=attr[b].n=attr[a].n+attr[b].n;}
#ifdef LOOM
 for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
 auto& t=attr[j*stride+i];t.n=t.n.unit();
 t.warp=F.vec(points[min(rows,j+1)*stride+i]-points[max(0,j-1)*stride+i]).unit();}
#else
 for(auto& t:attr)t.n=t.n.unit();
#endif

 silkHits.resize(sets[0].tri.size());
 for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
 int a=j*stride+i,b=a+1,c=b+stride,d=a+stride;
 M m=dye((i+.5f)/cols,(j+.5f)/rows);
 quad(points[a],points[b],points[c],points[d],M(m.c,45));
 silkHits.push_back({attr[a],attr[b],attr[c]});
 silkHits.push_back({attr[c],attr[d],attr[a]});}
}
V silkNormal(unsigned id,float u,float v,V fallback,V& dye){
 auto &q=silkHits[id];float t=1-u-v;
 V n=q[0].n*t+q[1].n*u+q[2].n*v;
 if(n.len()<.3)return fallback;
 float x=q[0].u*t+q[1].u*u+q[2].u*v,y=q[0].v*t+q[1].v*u+q[2].v*v;
 float yarn=N(x*330,y*270)*.092+.062*fb(75*x,10*y,3)+.033*sin(720*y+3*sin(44*x));
 dye=dye*(.904+yarn);
 return n.unit();
}

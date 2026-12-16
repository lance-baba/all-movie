// HM08 shape keys, millimetres converted to metres at import.
#include <cstdlib>
struct BaseFace {
 vector<array<V,11>> shape;
 vector<array<int,4>> quads;
 vector<V> xyz,normal;
 unsigned first;
 BaseFace(){
 const char *file=getenv("HM_FACE");
 FILE *fp=file?fopen(file,"rb"):nullptr;
 int n[2];
 static_assert(sizeof(V)==12);
 if(!fp||fread(n,4,2,fp)!=2||n[0]!=17165||n[1]!=17112){fprintf(stderr,"Missing or invalid HM_FACE\n");exit(2);}
 shape.resize(n[0]);quads.resize(n[1]);xyz.resize(n[0]);normal.resize(n[0]);
 if(fread(shape.data(),132,n[0],fp)!=shape.size()||fread(quads.data(),16,n[1],fp)!=quads.size()||fgetc(fp)!=EOF)exit(2);
 fclose(fp);
 for(auto q:quads)for(int i:q)if(i<0||i>=n[0])exit(2);
 }
 V skinTint(unsigned id,float u,float v,V c){
 auto q=quads[(id-first)/2];int k=(id-first)%2?2:0;
 auto rest=[&](int i){return shape[q[(k+i)%4]][0];};
 V p=(rest(0)*(1-u-v)+rest(1)*u+rest(2)*v)*1000;
 float x=abs(p.x),y=p.y,z=p.z;
 float width=ease(23,12,x);
 float line=y+77.24f-.006*x*x-.72*pulse(6,4,x);
 float edge=ease(24,19,x)*ease(-89,-96,z);
 float top=4.6*width+1.3*pulse(6,3,x);
 float mask=ease(top+2,top-1,line)*ease(-7*width-2,-4*width,line)*edge;
 c=mix(c,line>0?rgb(0x904f40):rgb(0xaf6451),mask*.86);
 return c*(1-.82*edge*pulse(0,1.2,line));}
 V smoothN(unsigned id,float u,float v){
 auto q=quads[(id-first)/2];
 int k=(id-first)%2?2:0;
 return Fnormal(normal[q[k]]*(1-u-v)+normal[q[(k+1)%4]]*u+normal[q[(k+2)%4]]*v);}
 V Fnormal(V n){return cranial.vec(n.unit());}
};
BaseFace& faceModel(){static BaseFace face;return face;}

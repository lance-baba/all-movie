// Material 50 carries three indices into this immutable field instead of a flat colour.
// For every rock, interpolate tangent normals across the cylinder seam and at the cap.
vector<V> cliffNormals;
#include "bounce.h"
V cliffSurface(V p,V face,V d,V& normal,V indices,float u,float v,float t){
 V a=cliffNormals[(int)indices.x],b=cliffNormals[(int)indices.y],c=cliffNormals[(int)indices.z];
 V n=(a*(1-u-v)+b*u+c*v).unit();
 if(n.dot(face)<0)n=-n;
 n=mix(face,n,.84f*ease(.05,.68,face.dot(n))).unit();
 float x=p.x+.73f*p.z,y=p.y-.118f*p.z+.044f*p.x,z=p.z-.61f*p.x;
 float warp=fb(x*.144,z*.17+y*.08,4);
 float rock=fb(x*.31+warp,y*.56+z*.19,4);
 float bed=y*.37+.91*warp+.28*rock+.083*sin(.93*x);
 float breakline=abs(bed-floorf(bed)-.5);
 float joints=abs(fb(x*.49+.13*warp,z*.38+y*.063,4)-.48);
 float depth=ease(.052,.008,breakline)*ease(.34,.62,rock)+.74*ease(.059,.005,joints);
 float fine=fb(x*2.3+z,y*3.29-z*.63,3);
 float wet=ease(.43,.67,fb(x*.61,z*.64+y*.046,4)+.28*(warp-.5));
 float growth=ease(.47,.73,.72*warp+.36*rock+.22*fine+.22*n.y-.157);
 V stone=mix(rgb(0x424344),rgb(0x9f917e),sat(rock+.21*(fine-.48)));
 V moss=mix(rgb(0x2a4230),rgb(0x788146),sat(fine*.8+.19*n.y));
 float grain=N(x*17+y*6,y*23-z*11)-.5;
 n=(n+V(rock-.46, .7*(fine-.49)+depth*(breakline-.026)*6,warp-.53)*.5+
      V(fine-.48,grain,rock-.52)*(.21*ease(430,0,t))).unit();
 if(n.dot(d)<0)normal=n;
 return mix(stone,moss,growth)*((.77+.73*fine+.29*grain)*(1-.27*wet)*(1-.46*depth));
}
V gateWood(V p,V& n,V c){
 float q=p.z+.78*p.y;
 float drift=fb(.23*p.x,.91*q,3)-.5;
 float b=q+.043*drift+.012*sin(.52*p.x);
 float grain=fb(p.x*.53,b*17,4),thread=N(2.25*p.x,b*94);
 float split=ease(.21,.07,N(1.14*p.x,b*38))*ease(.58,.76,grain);
 float wear=ease(.53,.79,.51*fb(.8*p.x,q*1.8,4)+.38*grain+.22*thread);
 n=(n+V(.036*drift,.088*(grain-.46),.11*(thread-.52))).unit();
 return mix(c,rgb(0xb28a51),wear)*(.52+.67*grain+.24*thread-.28*split);
}
V lampShade(V p,V n,V d,V c){
 float ribs=.5+.5*cosf(p.y*41+.36*N(p.x*13,p.z*7));
 float light=powf(sat(-d.dot(n)),.76f);
 float paper=fb(p.x*15+p.z*16,p.y*23,3);
 return c*(.21+.96*light)*(.69+.18*ribs+.32*paper)+V(.38,.135,.023)*powf(light,5);
}
V spill(V p,V c,float t){
 float x=p.x+.047*p.z+.23*fb(p.x*.94,p.y*.21,3),y=p.y+T*11;
 float air=fb(x*2.51,y*.21,4),f=N(x*21,y*1.22);
 float width=fb(x*.78,p.z*.67+y*.067,3);
 float lace=fb(x*4.3+air*1.2,y*1.87,4);
 float foam=ease(.23,.75,lace+.22*air-.09);
 float froth=ease(.52,.89,fb(x*12.6,y*3.43,3));
 return mix(c*V(.37,.56,.67),V(.68,.81,.85),.65*foam)*(.12+.42*air+.41*f+.47*froth)*(.39+.56*width);
}

// Per-corner normals and colour in the moving head's own coordinates.
struct Hide {V n,c;};
vector<Hide> hideCorners;
V livingSkin(V ids,float u,float v,V d,V &normal){
 auto a=hideCorners[int(ids.x)],b=hideCorners[int(ids.y)],c=hideCorners[int(ids.z)];
 V n=(a.n*(1-u-v)+b.n*u+c.n*v).unit();
 if(n.dot(d)>0)n=-n;
 normal=mix(normal,n,.94f).unit();
 return a.c*(1-u-v)+b.c*u+c.c*v;
}

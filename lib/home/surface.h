#pragma once
// Cinema 08/09 extension. Reserve 32..59; bind one frame per textured assembly.
namespace home {
enum Finish {Board,Pottery,Peel,Paper,Weave,Soft,Grain,Suede,Hide,Leaf,Glaze,Carpet};
struct Local {Frame frame; Finish kind;};
inline vector<Local> bindings;
inline int bind(Finish kind){
 if(bindings.size()>=28)throw "home material slots exhausted";
 bindings.push_back({F,kind});return 31+bindings.size();
}
inline void begin(){bindings.clear();}
inline void surface(int &k,V& c,V& n,V p){
 if(k<32||k>=32+int(bindings.size()))return;
 auto ref=bindings[k-32];auto &f=ref.frame;
 V a=p-f.o;
 float x=a.dot(f.x),y=a.dot(f.y),z=a.dot(f.z);
 float u=x+y*.37f,v=z+y*.89f;
 float q=N(u*770,v*770),r=N(783*u+71,v*783);
 k=PLAIN;
 auto bump=[&](float t,float b){n=(n+f.x*t+f.z*b+f.y*((t+b)*.49f)).unit();};
 switch(ref.kind){
 case Board:{
  float w=z+y*.48,plank=floor(w/.136f),j=plank*17.5f;
  float s=w+.008*(fb(4*x+j,w*13,4)-.5)+.011*sin(5*x+j);
  float rings=s*177+1.3*fb(1.8*x,s*39,4);
  float line=powf(.5+.5*cosf(rings),6);
  float streak=fb(4*x+j,s*180,4),fibres=N(x*32,780*s+j);
  c=c*(.90+.12*hash2(int(plank),2)+.39*(streak-.48)+.15*(fibres-.5)-.102*line);
  if(abs(w/.136-round(w/.136))<.003)c=c*.74;
  bump((q-.5)*.006,(fibres-.5)*.023);
  break;}
 case Glaze:case Pottery:{
  float w=fb(u*46,v*46,4),dots=N(u*359,v*359);
  c=c*(.87+.27*w+.06*(q-.5)-(dots>.845?.38:0));
  bump(.015*(q-.5),.016*(r-.5));
  if(ref.kind==Glaze){k=METAL;c=c*1.27f;}
  break;}
 case Peel:{
  float pore=N(1130*u,1141*v);
  float fleck=fb(u*120,v*120,3);
  c=c*V(.81+.28*fleck,.69+.57*fleck,.95)*(1+.28*(pore-.5)-.32*(q>.81));
  bump(.14*(pore-.5),.17*(q-.5));break;}
 case Paper:{
  c=c*(.94+.092*q-.113*powf(.5+.5*sin(y*8130+.38*N(34*x,21*z)),5));
  break;}
 case Soft:case Weave:case Carpet:{
  float warp=sin(2640*u+sin(v*38)),weft=sin(3100*v+u*14);
  float fold=fb(32*u,32*v,3);
  c=c*(.93+.23*(q-.5)+.15*fold+.078*warp*weft);
  if(ref.kind==Soft)c=c*(.74+.35*abs(n.y)+.09*N(u*125,v*53));
  if(ref.kind==Carpet)c=c*(.91+.18*cos(543*sqrt(u*u+v*v)));
  bump(.056*warp,.06*weft);break;}
 case Grain:case Suede:case Hide:
  c=c*(.88+.235*q-.065*(r>.86));bump(.048*(q-.5),.058*(r-.5));
  if(ref.kind==Hide)c=c*(.94+.21*fb(u*16,v*16,4)+.06*sin(135*u+5*sin(v*32)));
  break;
 case Leaf:c=c*(.83+.27*q);k=LEAF;break;
 }
}
}

#pragma once
// Metres. A stone, the skin (dimpled around the stem socket), the inner cut wall.
namespace stonefruit {
void pit(V p,float angle=0){
 auto f=pose(p,angle,.49f+angle*.5f,.31f+angle);
 oval({},{.0064,.0077,.0059},0xb86b21,24,.027);
 for(int i=0;i<7;i++){
   float a=i*.45;
   stroke3({0,-.006,0},disk(a)*.0106,{0,.006,0},.00032,0xffbf68,.00021,7);
 }
 F=f;
}
// Distinct cultivars are not implied by the slight variations in colour and shape.
void cherry(V center,int index,bool pitted,float spin=0,float tilt=0,int quality=24){
 auto save=pose(center,spin,tilt,.04*sin(index*2.71));
 int reds[]={0xb60926,0xc21028,0x930b26,0xc71925,0xaf1024,0x8b1025};
 M red(reds[index%6],ENAMEL);
 float r=.0159f+.0006f*sin(index*7.23f);
 float margin=pitted?.31:.004;
 auto shell=[&](float a,float b){
   float u=TAU*a,v=margin-PI*.5+b*(PI-2*margin),s=sinf(v),c=cosf(v);
   float d=c*(1+.053*s+.026*cosf(2*u)-.048*gauss(sinf(u)*8));
   return V(d*cosf(u),.952*s-.207*powf(sat(s),13)+.099*powf(sat(-s),16),d*sinf(u)*.954)*r;
 };
 grid(shell,red,quality,quality*2/3);
 if(pitted){
  grid([&](float u,float v){return mix(shell(u,0),shell(u,1),v);},0x6e0b16,quality,2);
  ring(Y*(r*.795f),X,Z,.0048,.00048,0xe84b32,22);
 }else{
  oval(Y*(r*.748f),{.0016,.00076,.0016},0x6d2614,10);
 }
 F=save;
}
}

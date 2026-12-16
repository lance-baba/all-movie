// Optical layer only. Coordinates are stored on the moving plates, never in pixels.
namespace Keratin {
struct Coat {V axis; float rough,patina;};
vector<Coat> coats;
int start;
void reset(int first){start=first;coats.clear();}
void bind(V axis,float lane,float row,float belly,int id){
 float patch=fb(row*.20f,cosf(lane)*2.8f+sinf(lane)*1.4f,4);
 float wear=hash2(id,162);
 coats.push_back({axis,.33f+.24f*patch+.11f*belly+.093f*(wear-.5f),patch});
}
float fresnel(float angle){return .042f+.958f*powf(1-sat(angle),5);}
float ggx(float nv,float nl,float nh,float vh,float rough){
 float a=rough*rough,a2=a*a;
 float den=1+(a2-1)*nh*nh;
 float vis=.5f/max(.0001f,nl*sqrtf(a2+(1-a2)*nv*nv)+nv*sqrtf(a2+(1-a2)*nl*nl));
 return fresnel(vh)*a2*vis/(PI*den*den);
}
V plate(V base,V c,V ids,float u,float v,V q,V n,V d,float li,float distance){
 int idx=int(ids.x)-start;
 if(idx<0||idx>=15*int(coats.size()))
  return base+c*ambient*.29+solar*(li*.063*powf(sat(n.dot((sun-d).unit())),28));
 int id=idx/15;
 Coat coat=coats[id];
 auto local=[&](int k){k-=start+id*15;return V(.25f*(k/3),float(k%3-1),0);};
 V uv=local(int(ids.x))*(1-u-v)+local(int(ids.y))*u+local(int(ids.z))*v;
 float edge=ease(.68,1,uv.x),ridge=1-abs(uv.y);
 float fine=ease(95,24,distance);
 float grain=(N(uv.x*5+id%127,uv.y*14+id%79)-.5f)*fine;
 float rough=clamp(coat.rough+.119f*(1-uv.x)-.077f*ridge-.05f*edge+.092f*grain,.27f,.72f);
 V across=coat.axis.cross(n).unit();
 n=(n+across*(.093f*grain+.047f*sinf(uv.y*4.9f)) + coat.axis*(.046f*(2*uv.x-1))).unit();
 V h=(sun-d).unit();
 float nv=sat(-n.dot(d)),nl=sat(n.dot(sun)),nh=sat(n.dot(h));
 float direct=ggx(nv,nl,nh,sat(-d.dot(h)),rough)*min(li,nl);
 V reflected=(d+n*(2*nv)).unit();
 // A broad environment reflection with a visibility sample. Sun is evaluated separately.
 float open=ease(-.22,.63,reflected.y);
 V env=mix(ambient*.36,mix(mist,zenith,ease(.0,.86,reflected.y)),open);
 if(open>.06 && blocked(q,reflected,85))env=mix(env,ambient*.32,.81);
 float sheen=(.042f+.32f*powf(1-nv,4))*(1-.84f*rough)*(.49f+.41f*uv.x);
 V dye=mix(V(.86,.97,1.06),V(1.12,1.035,.86),sat(1.65f*coat.patina-.33f));
 float wear=.90f+.115f*ridge+.09f*edge+.14f*grain;
 return (base*.94+c*ambient*.24)*dye*wear+env*sheen+solar*(direct/(1+direct*2.7f));
}
// lockOfHair emits a quad as (a,b,c),(c,d,a). Edge 1->2 runs along
// the strand on both halves. The lobes are invariant under tangent reversal.
float lobe(V axis,V halfDir,float power){
 float t=axis.dot(halfDir);return powf(sat(1-t*t),power);
}
V fiber(V base,V c,V n,V d,V q,float li,const Face &face){
 V axis=(face.c-face.b).unit(),h=(sun-d).unit();
 float spec=lobe(axis,h,29),wide=lobe(axis,h,6);
 float skyBand=lobe(axis,(Y-d).unit(),9);
 float grazing=1-sat(-n.dot(d)),forward=powf(sat(sun.dot(d)),4);
 float transmission=forward*sqrtf(sat(1-powf(axis.dot(sun),2)))*grazing;
 if(transmission>.01 && blocked(q,sun,85))transmission=0;
 V dye=V(sqrtf(c.x),sqrtf(c.y),sqrtf(c.z));
 return base*(.82f+.14f*wide)+dye*ambient*(.039f+.115f*skyBand)
       +solar*(li*(.061f*spec+.018f*wide))+dye*solar*(.12f*transmission);
}
}

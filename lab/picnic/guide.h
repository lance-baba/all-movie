// Keep the traced light and the reflectance at separate scales on a smooth,
// opaque patch. Never mix different parts, silhouettes, leaves or specular rays.
struct Lighting {
 V base,normal,point,raw;
 int tag=-1;
 float samples=0;
 void add(V origin,V d) {
  if(tag==-2)return;
  RTCRayHit hit{};hit.ray=ray(origin,d);hit.hit.geomID=RTC_INVALID_GEOMETRY_ID;
  rtcIntersect1(world,&hit);
  if(hit.hit.geomID!=0){tag=-2;return;}
  M mat=sets[0].mat[hit.hit.primID];int k=mat.k;
  if(!(k==BLANKET||k==TEAK||k==BLOCK||k==TRUNK||k==CAST||k==28||k==29||k==30||k==KPAINT||k>=32&&k<60)){
   tag=-2;return;
  }
  V p=origin+d*hit.ray.tfar,n=V(hit.hit.Ng_x,hit.hit.Ng_y,hit.hit.Ng_z).unit();
  if(n.dot(d)>0)n=-n;
  if(tag==-1){tag=k;normal=n;point=p;}
  else if(tag!=k||normal.dot(n)<.986||abs((p-point).dot(normal))>.001){tag=-2;return;}
  V color=mat.c;
  if(!(flags&2))surfaces(k,color,n,p);
  if(k==METAL||k==LEAF){tag=-2;return;}
  base=base+color;samples++;
 }
 float light()const{return (raw.x+raw.y+raw.z)/max(.001f,base.x+base.y+base.z);}
};
V gather(const vector<Lighting>& pixels,int x,int y,int w,int h){
 auto &here=pixels[y*w+x];
 if(here.tag<0||flags&32)return here.raw;
 float own=here.light(),total=0,sum=0;
 for(int j=max(0,y-2);j<=min(h-1,y+2);j++)
  for(int i=max(0,x-2);i<=min(w-1,x+2);i++){
   auto &p=pixels[j*w+i];
   if(p.tag!=here.tag||p.normal.dot(here.normal)<.986||abs(here.normal.dot(p.point-here.point))>.0015)continue;
   float value=p.light(),diff=(value-own)/(.267f+.31f*own);
   float weight=expf(-.32f*((i-x)*(i-x)+(j-y)*(j-y))-.52f*diff*diff);
   sum+=weight*value;total+=weight;
  }
 float gain=sum/max(.0001f,total*own);
 return here.raw*clamp(gain,.59f,1.48f);
}

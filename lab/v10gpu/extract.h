// Save triangles, never precomputed pixel colours. 2x2 subpixel probes at 640x360.
int extract(V o,V aim,V light,float scale){
 V f=(aim-o).unit(),r=f.cross(Y).unit(),b=r.cross(f);
 commit();
 vector<unsigned char> used[3];
 for(int i=0;i<3;i++)used[i].resize(sets[i].tri.size());
 auto mark=[&](V p,V d){
   RTCRayHit h{}; h.ray={p.x,p.y,p.z,.001f,d.x,d.y,d.z,0,10000,3,0,0};
   h.hit.geomID=RTC_INVALID_GEOMETRY_ID;rtcIntersect1(world,&h);
   if(h.hit.geomID<3)used[h.hit.geomID][h.hit.primID]=1;
   return h;
 };
 for(int y=0;y<720;y++)for(int x=0;x<1280;x++){
   V d=(f+(r*(x-639.5f)+b*(359.5f-y))*(scale/640)).unit();
   auto h=mark(o,d);if(h.hit.geomID>=3)continue;
   V n=V(h.hit.Ng_x,h.hit.Ng_y,h.hit.Ng_z).unit();
   if(n.dot(d)>0)n=-n;
   V p=o+d*h.ray.tfar+n*.003f;
   mark(p,light.unit());mark(p,d-n*(2*d.dot(n)));mark(p,(n+Y*.78+X*.24).unit());
 }
 FILE *out=fopen("scene.bin","wb");if(!out)return 3;
 for(V a:{o,f,r,b,light.unit(),V(scale)})fwrite(&a,12,1,out);
 for(int i=0;i<3;i++)for(size_t j=0;j<used[i].size();j++)if(used[i][j]||getenv("FULL_GEOMETRY")){
   auto m=sets[i].mat[j];auto face=sets[i].tri[j];
   V c=m.c;
   if(m.k>=60)c=V(.77,.67,.47);
#ifdef SKY_EXPORT
   if(m.k==50)c=V(.19,.17,.14);
#endif
   float k=m.k;
   fwrite(&face,36,1,out);fwrite(&c,12,1,out);fwrite(&k,4,1,out);
 }
 return fclose(out);
}

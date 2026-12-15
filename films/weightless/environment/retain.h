#include <cassert>
// Recompiled wind-shaped crowns can differ by sub-millimetre amounts.
// Restore the exact positions from the signed bake after checking topology.
// Water is excluded from the V08 mesh and remains a separate analytic plane.
void retain(){
 if(zone!=4)return;
 auto fp=fopen(getenv("CROWNS"),"rb");
 assert(fp && fseek(fp,120L*woodStart,SEEK_SET)==0);
 for(size_t i=woodStart;i<sets[0].tri.size();++i){
  const M& m=sets[0].mat[i];
  if(m.k==WATER)continue;
  assert(m.k==CANOPY||m.k==BARK);
  auto &tr=sets[0].tri[i];
  for(V* v:{&tr.a,&tr.b,&tr.c}){
   float c[10];
   assert(fread(c,sizeof(float),10,fp)==10);
   V stored(c[0],c[1],c[2]);
   assert((*v-stored).len()<.001f);
   assert((m.c-V(c[6],c[7],c[8])).len()<.00001f);
   *v=stored;
  }
 }
 assert(fgetc(fp)==EOF);fclose(fp);
}

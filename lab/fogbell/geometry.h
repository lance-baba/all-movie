// The bake omits leaves, glass and water. Keep those as built by setUp().
// For the remaining opaque faces read the exact approved projection geometry.
// This keeps recursive fracture vertices independent of compiler inlining.
void loadBakedFaces(){
 const char *overridePath=getenv("FOGBELL_MESH");
 FILE *input=fopen(overridePath?overridePath:"mesh.bin","rb");
 if(!input)exit(10);
 auto &opaque=sets[0];
 for(size_t i=0;i<opaque.tri.size();i++){
  auto m=opaque.mat[i];if(m.k==WATER||m.k==LEAF)continue;
  V color=m.k==LIGHT?m.c*.23f:m.c;
  auto &t=opaque.tri[i];
  float row[3][10];
  if(fread(row,sizeof row,1,input)!=1)exit(11);
  int j=0;
  for(V *v:{&t.a,&t.b,&t.c}){
   float *a=row[j++];
   if((V(a[6],a[7],a[8])-color).len()>.0001f)exit(12);
   *v=V(a[0],a[1],a[2]);
  }
 }
 if(fgetc(input)!=EOF||ferror(input))exit(13);
 fclose(input);
}

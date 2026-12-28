// Draw the same meshes in a blank world to compare the two placements.
int match(){
 auto report=[](const char*name,V anchor,int from){
  V lo(1e6),hi(-1e6);
  for(int i=from;i<sets[0].tri.size();i++){
   Face t=sets[0].tri[i];
   for(V p:{t.a,t.b,t.c}){
    lo=V(min(lo.x,p.x),min(lo.y,p.y),min(lo.z,p.z));
    hi=V(max(hi.x,p.x),max(hi.y,p.y),max(hi.z,p.z));
    for(float a:{p.x,p.y,p.z})fwrite(&a,sizeof(float),1,stdout);
   }
  }
  fprintf(stderr,"%s xyz bounds %.5f %.5f %.5f / %.5f %.5f %.5f n=%zu\n",name,lo.x,lo.y,lo.z,hi.x,hi.y,hi.z,sets[0].tri.size()-from);
  if(abs(lo.y-anchor.y)>.0001)exit(4);
  return pair<V,V>(lo,hi);
 };
 V b=loc?V(-.219,.674,.147):V(-.128,.735,.432),p=loc?V(.244,.674,.169):V(1.463,.4035,.337);
 farm::basket(b,-.126);auto first=report("basket",b,0);
 int n=sets[0].tri.size();
 farm::pot(p);auto second=report("onions",p,n);
 if(first.second.x>=second.first.x)exit(5);
 if(loc&&(first.first.x<-.53||second.second.x>.53||second.second.y>=1.431))exit(6);
 return 0;
}

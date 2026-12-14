void diagnose(){
 commit();
 auto &s=sets[0];
 printf("{\"faces\":%zu,\"wheel_floor_mm\":[",s.tri.size());
 int number=0;
 for(int sign:{-1,1})for(float z:{-.875f,-3.417f}){
  float floor=100;
  for(int i=0;i<groupId.size();i++)if(groupId[i]==1&&s.mat[i].k==RUB){
   Face f=s.tri[i];
   for(V v:{f.a,f.b,f.c})if(abs(v.z-z)<.02&&v.x*sign>.62)floor=min(floor,v.y);
  }
  printf("%s%.4f",number++?",":"",floor*1000);
 }
 printf("],\"views\":[");
 for(int i=0;i<2;i++){
  camera(i);
  V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
  float scale=tanf(fov*PI/360);
  unsigned counts[5]={},optics=0,curves=0;
  for(int y=0;y<256;y++)for(int x=0;x<512;x++){
   V d=(f+(a*(2*(x+.5f)/512-1)+b*(.5f-(y+.5f)/256+shift))*scale).unit();
   Hit h;
   if(!h.find(eye,d,96,1))continue;
   int k=h.face<groupId.size()?groupId[h.face]:0;
   counts[k]++;
   if(k==1&&h.face<smoothFaces.size()&&smoothFaces[h.face][0].len()>.9)curves++;
   if(h.mat.k==NICKEL||h.mat.k==LAC||h.mat.k==WIN||h.mat.k==FLUTE)optics++;
  }
  printf("%s{\"vehicle\":%u,\"curved\":%u,\"windows\":%u,\"use\":%u,\"services\":%u,\"optical\":%u}",i?",":"",counts[1],curves,counts[2],counts[3],counts[4],optics);
 }
 printf("]}\n");
}

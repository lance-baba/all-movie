// Rebuild a diagnostic pinhole camera from the same study without modifying the lens.
// The AOV is used only to locate material checks. No render reads this output.
#define main original_main
#include "main.cpp"
#undef main
int main(int argc,char**argv){
 if(argc!=2)return 1;
 setID=atoi(argv[1]);scene=3;seed=4817;initNoise();layout();commit();camera(0);
 V f=(target-eye).unit(),a=f.cross(Y).unit(),b=a.cross(f);
 float scale=tanf(fov*PI/360);
 for(int j=0;j<256;j++)for(int i=0;i<512;i++){
  V ray=(f+(a*(2*(i+.5f)/512-1)+b*(.5f-(j+.5f)/256+shift))*scale).unit();
  Hit h;int mask=0;
  if(h.find(eye,ray,96,1)&&h.face<groupId.size()&&groupId[h.face]==1){
   int k=h.mat.k;
   if(k==LAC)mask=1;
   else if(k==NICKEL)mask=2;
   else if(k==FLUTE)mask=3;
  }
  putchar(mask);
 }
}

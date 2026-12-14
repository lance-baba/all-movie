// Exact noise lattice. Out-of-range octaves always use the original hash.
constexpr int RADIUS=512;
static float lattice[2*RADIUS+1][2*RADIUS+1];
static void prepareNoise(){
 for(int j=-RADIUS;j<=RADIUS;j++)
  for(int i=-RADIUS;i<=RADIUS;i++)lattice[j+RADIUS][i+RADIUS]=hash2(i,j);
}
__attribute__((noinline,optimize("no-unsafe-math-optimizations")))
float N(float u,float v){
 float i=floorf(u),j=floorf(v);
 int x=int(i),y=int(j);
 float a=smooth(u-i),b=v-j;
 float p,q,r,s;
 if(unsigned(x+RADIUS)<2*RADIUS&&unsigned(y+RADIUS)<2*RADIUS){
  p=lattice[y+RADIUS][x+RADIUS];q=lattice[y+RADIUS][x+RADIUS+1];
  r=lattice[y+RADIUS+1][x+RADIUS];s=lattice[y+RADIUS+1][x+RADIUS+1];
 }else{
  p=hash2(x,y);q=hash2(x+1,y);r=hash2(x,y+1);s=hash2(x+1,y+1);
 }
 float lo=fmaf(a,q-p,p);
 float hi=fmaf(a,s-r,r-lo);
 return fmaf(b*b,hi*fmaf(-2.f,b,3.f),lo);
}

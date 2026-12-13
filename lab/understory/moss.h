// Small stone fragments settle at the foot of a riser. The footprint
// constraint also rejects a clast halfway through a step or in midair.
void scree(){
 size_t offset=sets[0].tri.size();
 for(int i=0;i<2081;i++){
  V p;
  if(i%3==0)p={R(-2.93,3.61),0,R(-8.13,-5.47)};
  else if(i%3==1)p={R(.1,2.75),0,R(5.6,8.711)};
  else p=foot+disk(R(0,TAU))*R(.741,2.14);
  float h=ground(p),r=R(.003,.027)*R(.14,1.394);
  if(h<level-.015f||h>1.03||abs(h-ground(p+X*r))>r)continue;
  if(i%3==0&&ground(p-Z*.097)-h<.068&&R()<.78)continue;
  p.y=h+.114f*r;
  cobble(p,r,M(mix(rgb(0x372821),rgb(0xa39270),R()),pebble),9);
 }
 imprint(offset);
}
// Project the colony on the actual receiver. Its fringe carries a few
// millimetres of filaments. A clump cannot bridge a step in the contact grid.
vector<unsigned char> matting(rx*rz);
float pad(V p){
 float a=(p.x+6)*res-.5f,b=(p.z+9)*res-.5f;
 if(a<0||a>=rx-1||b<0||b>=rz-1)return 0;
 int x=int(a),z=int(b),i=z*rx+x;
 if(abs(altitude[i]-p.y)>.026f)return 0;
 float u=a-x,v=b-z;
 return ((matting[i]*(1-u)+matting[i+1]*u)*(1-v)+
   (matting[i+rx]*(1-u)+matting[i+rx+1]*u)*v)/255;
}
void cushions(){
 for(int i=0;i<12321;i++){
  V p=i%2==0?foot+disk(R(0,TAU))*R(.52,1.416):V(R(-2.24,3.17),0,R(-8,-5.454));
  float h=ground(p);
  if(h<.032||h>.753||(p.z>-5.38&&h>.386))continue;
  float step=ground(p-Z*.042)-h;
  float moist=fbm(p*4.4,4)+.059*rill(p)+.092*sat(step*10);
  if(moist<.586)continue;
  float r=R(.028,.088);
  V tint=mix(rgb(0x42562a),rgb(0x939435),R());
  int j=cell(p.x,p.z);
  for(int z=-14;z<=14;z++)for(int x=-14;x<=14;x++){
   int i=j+x+z*rx;
   if(abs(altitude[i]-h)>.038f)continue;
   float u=(x*x+z*z*1.37f)/(r*r*res*res);
   float density=sat((1.04f-u)*R(.92,1.34));
   matting[i]=max(matting[i],(unsigned char)(density*255));
  }
  for(int k=0;k<106;k++){
   V a=p+disk(k*2.399f)*sqrtf(R())*r;
   float g=ground(a);
   if(abs(g-h)>.027f)continue;
   a.y=g-.0019f;
   V t=disk(k*1.642f)*R(.00037,.00119);
   V point=a+(Y+ball()*.431f)*R(.0032,.0119);
   tri(a-t,a+t,point,M(tint*R(.48,1.52),LEAF));
  }
 }
 seed=9851;
}
// A climbing stem follows the radius of the tree and roots at the ground.
void climber(float phase){
 V last;
 for(int i=0;i<67;i++){
  float f=i/66.f;
  float y=.123+f*1.68f;
  float t=phase+.41f*sinf(5*f)+.092f*sinf(21*f);
  V d=disk(t),side=d.cross(Y);
  float r=.492f-.039f*y+.347f*expf(-2.79f*y);
  V q=foot+d*r+V(.046f,y,.084);
  if(!i)pipe(q-d*.29f-Y*.109f,q,.0086,trunk,6);
  if(i){
   pipe(last,q,.0067f*(1-.69f*f),trunk,6);
   if(i%2&&R()>.27f){
    V off=side*(i%4==1?1:-1)+Y*R(-.52,.41);
    V stem=q+(off+d*.82)*R(.038,.086);
    pipe(q,stem,.0017f,trunk,4);
    float h=R(.036,.087)*(1-.46f*f);
    V u=(off*R(.24,.71)+d*.34f-Y*R(.51,1.06)).unit();
    blade(stem,u*h,(off-Y*.15f)*h,M(mix(rgb(0x243618),rgb(0x647933),R()),LEAF),1);
   }
  }
  last=q;
 }
}

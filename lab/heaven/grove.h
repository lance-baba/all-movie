// Preserve the original random sequence driving the rest of each district.
// Larger crowns along the route use sprays attached to branches instead of flat cards.
void mountainPine(V a,float h){
 if(h<4||a.z<-825||abs(a.x)>265){pine(a,h);return;}
 int bunch=hypotf(a.x,a.z+130)<145?9:3;
 float c=R(.52,1.34);
 for(int k=0;k<12*(1+bunch*4);k++)R();
 unsigned stash=seed;seed=1+unsigned(abs(a.x*375121+a.z*4749));
 V lean=disk(a.x)*R(.021,.181);
 auto trunk=[&](float t){return a+(Y*t+lean*(t*t)+disk(a.x+t*5)*(.023*t))*h;};
 bool near=abs(a.x)<168&&a.z>-572&&h>6;
 V stem=trunk(-.27);
 for(int i=1;i<=6;i++){
  V p=trunk(i/6.f);pipe(stem,p,.021*h*(7-i)/6,old.scale(.46),5,.021*h*(6.02-i)/6,false);stem=p;
 }
 for(int i=0;i<14;i++){
  float t=.19+.053*i+R(-.019,.019);
  V u=disk(i*2.4+R(-.37,.37)+a.x),v=u.cross(Y),p=trunk(t);
  float extent=h*(.39-.24*t)*R(.6,1.27);
  V q=p+u*extent+Y*h*R(.037,.115);
  pipe(p,q,.009*h,old.scale(.4),3,.001*h,false);
  int count=near?13:6;
  for(int k=0;k<count;k++){
   float s=R(-1,1),f=R(.33,1.05);
   V base=mix(p,q,f),mid=base+(v*s*.54+u*.09)*extent+Y*h*R(.017,.064);
   M col=M(k%5?0x304335:0x525c32,LEAF).scale(c*R(.54,1.19)*(.66+.48*t));
   tri(base-u*.16*extent,mid,base+u*.09*extent,col.scale(.69));
   for(int r=0;r<(near?7:3);r++){
    V b=mix(base,mid,R(.25,1)),d=disk(r*2.4+i);
    V tip=b+(d*R(.036,.104)+Y*R(.013,.086))*h;
    V w=d.cross(Y)*h*R(.009,.025);
    tri(b-w,tip,b+w,col.scale(R(.58,1.33)));
   }
  }
 }
 seed=stash;
}

// Adjacent outcrops expose the same dipping beds, even across mesh boundaries.
float bedRelief(V p){
 float x=p.x+.64*p.z,h=p.y+.19*p.x-.08*p.z;
 float fold=fb(x*.047,h*.052,4);
 float ledge=h*.143+fold*.55;
 float joint=fb(x*.147+fold*.66,h*.032+.13*p.z,4);
 float seam=ease(.17,.026,abs(ledge-floorf(ledge)-.5));
 return 2.8*(joint-.48)+1.7*(fold-.47)-seam*(.31+.77*joint);
}
// Eroded buttresses. Their long axis sinks into the parent cliff.
// The horizontal shelves carry sparse shrubs and hanging creepers.
void buttress(V base,float r,float height,int salt){
 unsigned stash=seed;seed=873738u+salt*31181u;
 V tilt=disk(R(0,6.28))*r*1.31;
 const int slices=62,rows=68;
 V grid[rows+1][slices];
 float phase=R(-8,8);
 for(int j=0;j<=rows;j++){
  float t=j/float(rows);

  for(int i=0;i<=slices;i++){
   V u=disk((i%slices)*TAU/slices);
   float fissure=fb(u.x*3.14+phase+t,u.z*2.49+t*.93,4);
   float q=1-ease(.74,1,t);
   float w=r*(.46+.86*fissure+.024*sin(18*t+phase)+.31*(1-t))*sqrtf(q);
   V p=base+tilt*(1-t)+u*w-Y*((1-t)*height+r*q*(.44*fissure+.23*u.x));
   if(base.z<-170)p=p+u*(bedRelief(p)*sqrtf(q));
   if(i&&j&&t>.53&&t<.98){
    V normal=(p-grid[j-1][i%slices]).cross(p-grid[j][i-1]).unit();
    if(normal.dot(u)<0)normal=-normal;
    float soil=fb(.23*p.x+.05*p.y,.21*p.z,3);
    if(normal.y>.31&&soil>.51&&R()<.043)
      mountainPine(p-Y*r*.093,r*R(.29,.72));
   }
   grid[j][i%slices]=p;
  }
 }
 int start=cliffNormals.size();
 for(int j=0;j<=rows;j++)for(int i=0;i<slices;i++){
  int r=(i+1)%slices,l=(i+slices-1)%slices;
  V dx=grid[j][r]-grid[j][l],dy=grid[min(j+1,rows)][i]-grid[max(j-1,0)][i];
  cliffPoints.push_back(F.pt(grid[j][i]));
  cliffNormals.push_back(j==rows?Y:dy.cross(dx).unit());
  if(!j)continue;
  int x=start+j*slices+i,y=start+j*slices+r;
  tri(grid[j-1][i],grid[j-1][r],grid[j][r],M(V(x-slices,y-slices,y),50));
  if(j<rows)tri(grid[j][r],grid[j][i],grid[j-1][i],M(V(y,x,x-slices),50));
 }
 seed=stash;
}
void creepers(V p,float h,int salt){
 unsigned stash=seed;seed=8101+salt*651781u;
 for(int i=0;i<19;i++){
  V a=p+X*R(-h*.22,h*.22);
  float len=h*R(.26,1.24);
  V last=a;
  for(int j=1;j<24;j++){
   float t=j/23.f;
   V b=a-Y*len*t+disk(.46*j+i)*h*t*.027;
   pipe(last,b,h*.004,old.scale(.43),3,-1,false);
   for(int k=0;k<5;k++){
    V v=disk(k*2.4+j)*h*R(.017,.092)-Y*h*.045,w=v.cross(Y)*.47;
    quad(b,b+v*.36+w,b+v,b+v*.46-w,M(k?0x4c632f:0x748637,LEAF).scale(R(.41,1.42)));
   }
   last=b;
  }
 }
 seed=stash;
}

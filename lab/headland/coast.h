// Conforming midpoint displacement. The same edge always receives the same
// offsets on either face. Preserve the bedding direction while chipping the lip.
void fracture(V a,V b,V c,M m,int n){
 if(n==0){tri(a,b,c,m);return;}
 auto chip=[](V p,V q){
  V v=(p+q)*.5f;
  float len=(p-q).len();
  V r=v*(2.38f/max(len,.26f));
  V f=V(noise(r),noise(r+V(47)),noise(r+V(61)))-V(.5);
  return v+f*V(.364,.447,.354)*min(2.12f,len);
 };
 V d=chip(a,b),e=chip(b,c),f=chip(c,a);
 fracture(a,d,f,m,n-1);fracture(b,e,d,m,n-1);
 fracture(c,f,e,m,n-1);fracture(d,e,f,m,n-1);
}
// The steep wave-cut shelves share a bedding direction and fracture at several scales.
void boulder(V p,float a,float b,float c,float angle,int n=9,int layers=5){
 V row[2][22],u=disk(angle),v=u.cross(Y);
 float phase=R(0,TAU),cut=R(-.3,.3),edge[22],top[22];
 for(int j=0;j<n;j++){edge[j]=R(.72,1.188);top[j]=R(-.143,.125);}
 M m=granite.scale(R(.51,1.13));
 for(int i=0;i<=layers;i++){
  float h=(float)i/layers;
  float w=i==layers?.536f:i==layers-1?.827f:1.08f-.31f*h;
  float shelf=R(.91,1.09);
  for(int j=0;j<n;j++){
   float t=j*TAU/n+phase;
   float l=w*edge[j]*shelf*R(.922,1.086);
   V q=u*(a*(cosf(t)*l+cut*h))+v*(c*sinf(t)*l);
   row[i%2][j]=p+q+Y*(b*(h+h*top[j]*.72+R(-.042,.047))+.216*q.x-.072*q.z);
  }
  if(i)for(int j=0;j<n;j++){
   int z=(j+1)%n;
   V q=row[i%2][j],r=row[i%2][z];
   int depth=a>4.6f?3:a>1.82f&&p.z<14?2:a>.66f&&p.z<27?1:0;
   V o=row[1-i%2][z],d=row[1-i%2][j];
   fracture(q,r,o,m,depth);fracture(o,d,q,m,depth);
   if(i==layers)fracture(q,r,p+Y*(b*1.026)+u*(a*cut),m,depth);
  }
 }
}
void island(){
 for(int z=-11;z<=10;z++)for(int x=-14;x<=8;x++){
  float d=sqrtf(sq((x+2)/12.f)+sq(z/10.f));
  if(d>1.126)continue;
  float h=3.62-3.59*remap(.348,1.2,d)+R(-.33,.59);
  if(z>2&&abs(x)<2.9)h=min(h,3.164f);
  if(x< -3&&x> -9&&abs(z)<3)h=min(h,3.12f);
  boulder({x+R(-.4,.4),-1.77,z+R(-.4,.4)},R(1.41,2.66),1.79+h,R(.85,1.62),R(.11,.66),12,8);
 }
 for(int i=0;i<230;i++){
  float a=R(0,TAU),d=R(8.55,17.83),s=R(.21,1.74);
  V v=disk(a);
  boulder({v.x*d*1.165-2,-1.034,v.z*d},s,1+R(.101,1.87)*s*.81,s*R(.54,1.03),R(.12,.69));
 }
 for(int i=0;i<76;i++){
  V pos(R(-126,110),-2.473,R(-137,-13));
  float scale=R(.7,6.8);
  // The crossing between lights is open water. Smaller skerries
  // on the horizon sit behind the tilted tower.
  float lane=abs(pos.x-(39.f-pos.z)*.473);
  if((pos-twin).len()<21||abs(pos.x)<14||lane<13+2*scale)continue;
  scale*=.72f;
  boulder(pos,scale*1.42,2.558+R(.05,1.33)*scale,scale,R(-.2,.61),15,8);
  for(int j=0;j<12;j++)boulder(pos+disk(R(0,6.29))*scale*R(.67,1.98),scale*R(.2,.62),R(2.2,3.12)+scale*.274,scale*.44,R(.22,.39));
 }
 // Wind-scoured ridge drops into a saddle above the harbour.
 for(int j=0;j<3;j++){
  V last[200];
  for(int z=0;z<47;z++) for(int i=0;i<196;i++){
   float x=i*1.19f-214,zp=-91-58*j-1.711*z;
   V q(x*.065,j*.852,zp*.062);
   float coast=remap(-8,-97,x+9*noise(q*.27f));
   float height=(17+8*j+23*fbm(q*.42,6)+13*fbm(q*1.4,4)+R(-.442,.442))*coast;
   float y=height*remap(0,25,z)-7;
   V p(x+.29f*R(),y,zp+.24f*R());
   static V prev,old;
   if(z&&i)quad(prev,p,last[i],old,granite.scale(.87));
   old=last[i];last[i]=p;prev=p;
  }
 }
 box({-6.15,1.18,-.854},{6.21,4.44,5.018},ledge);
 box({-3.66,2.262,.721},{8.31,2.346,5.882},ledge);
 // Tufts with seed heads, salt-tolerant leaves along the tower garden.
 for(int j=0;j<360;j++){
  float x=R(-7.56,-3.091);
  V p(x,3.4,R(2.176,3.612));
  V color=mix(rgb(0x4a4d23),rgb(0xc5ab58),R());
  float s=R(.14,.66);
  for(int i=0;i<43;i++){
   V dir=disk(R(0,TAU));
   V a=p+dir*R(0,.22),w=dir.cross(Y)*R(.006,.021);
   V b=a+(Y*.64+dir*.26)*s;
   V c=b+(Y*R(-.02,.82)+dir*R(.12,.56)-X*.34)*s;
   M leaf(color*R(.55,1.39),LEAF);
   quad(a-w,a+w,b+w*.55,b-w*.55,leaf);tri(b-w*.55,b+w*.55,c,leaf);
   if(R()<.043)pipe(c,c+(c-b).unit()*.095,.008,M(0xbd884d,LEAF),4,.002,false);
  }
 }
}
void chain(V a,V b){
 int count=36;
 auto sag=[&](float t){return mix(a,b,t)-Y*(1.91f*t*(1-t));};
 for(int i=0;i<count;i++){
  float x=i/(float)count,y=(i+1)/(float)count;
  V p=sag((x+y)/2),u=(sag(y)-sag(x)).unit(),r=u.cross(X).unit(),v=i%2?X:r;
  v=(v+u.cross(v)*R(-.169,.169)).unit();
  auto point=[&](int k){float t=k*(TAU/18);return p+u*(.086f*cosf(t))+v*(.041f*sinf(t));};
  for(int k=0;k<18;k++)pipe(point(k),point(k+1),.0127,metal,8,-1,false);
 }
}
void jetty(){
 box({0,.746,23.61},{3.83,5.04,40.23},granite);
 for(int i=0;i<20;i++){
  float z=4.6+2*i;
  box({0,3.445,z},{3.98,.338,1.991},ledge.scale(R(.864,1.08)));
  for(int s:{-1,1}){
   box({s*1.888,3.654,z},{.292,.219,1.972},ledge.scale(R(.54,1.14)));
   for(int j=0;j<6;j++)box({s*1.923,.483*j+.489,z+R(-.018,.018)},{.18,.464,1.98},granite.scale(R(.72,1.34)));
   for(int j=0;j<39;j++){
    V p(s*R(1.488,1.748),3.608,z+R(-.98,.98));
    oval(p,{R(.011,.071),R(.006,.049),R(.012,.097)},granite.scale(R(.38,1.839)),6,.272);
   }
   boulder({s*R(3.29,4.34),-1.081,z},R(.73,1.31),R(1.35,3.13),R(1.41,2.74),.315);
  }
 }
 for(int s:{-1,1}){
  for(int j=0;j<10;j++){
   V p(s*1.806,3.746,4.11+j*4.29);
   box(p+Y*.036,{.3,.084,.35},metal);
   pipe(p,p+Y*1.067,.086,metal,22,.072);
   for(float y:{.107f,.897f,1.017f})pipe(p+Y*y,p+Y*(y+.064),.098,rust,22);
   for(int a:{-1,1})for(int b:{-1,1})pipe(p+V(a*.105,.08,b*.122),p+V(a*.105,.11,b*.122),.027,rust,6);
   if(j!=9)chain(p+Y*.936,p+Y*.936+Z*4.29);
  }
 }
 // Only shallow depressions reflect. Kept at the slab surface by the paved shader.
}

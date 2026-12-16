// Curled floating leaves with midribs and scalloped margins.
void lily(V p,float r){
 float phase=hash2(int(p.x*19),int(p.z*17))*6.28;
 auto at=[&](float a,float l){
  float u=phase+a;
  return p+disk(u)*r*l*(.88+.047*sin(7*a)+.032*sin(11*a))+
    Y*r*(.02+.041*l+.082*l*l*(1+.69*sin(a*4)+.23*cos(a*9)));
 };
 for(int i=0;i<31;i++){
  float a=i*.19,b=a+.19;
  M col=M(0x36654a,49).scale(.65+.31*hash2(int(p.z*25),int(p.x*100)) );
  tri(p,at(a,.59),at(b,.59),col);
  quad(at(a,.59),at(a,1),at(b,1),at(b,.59),col);
  if(!(i%3))pipe(p,at(a,.71),.005*r,M(0x91ac62,LEAF),3,.001,false);
 }
}
void crags(V p,float r,float h){
 unsigned keep=seed;
 seed=8893u+unsigned(abs(p.x*71+p.z*958));
 for(int i=0;i<91;i++){
  V u=disk(2.4*i);
  V a=p+u*r*R(.51,.82)-Y*R(1,5);
  float size=r*R(.046,.165);
  V b=a-Y*R(.094,.38)*h;
  M m=M(i%3?0x6e655b:0x49464a,ROCK).scale(R(.61,1.27));
  for(int j=0;j<9;j++){
   float v=j/9.f,w=(j+1)/9.f;
   V q=mix(a,b,v)-u*r*.27*v;
   V l=mix(a,b,w)-u*r*.27*w;
   pipe(q,l,size*(1-.96*v)*R(.75,1.15),m,7,size*(1-.96*w));
  }
  if(i%2)continue;
  V o=a+Y*(p.y-a.y-.56);
  oval(o,{size*1.4f,R(.63,2.16),size},M(0x465336,ROCK),10,.33);
  float ht=R(1.35,5.8);
  V top=o+Y*ht+u*R(.37,1.82);
  pipe(o-Y*1.2,top,.056*ht,old,6,.037);
  for(int k=1;k<11;k++){
   V e=mix(o,top,.33+.064*k),side=disk(2.4*k)*ht*(.35-.019*k);
   pipe(e,e+side,.021,old,4,.01);
   for(int l=0;l<4;l++)oval(e+side+ball()*.33,{ht*.131f,ht*.063f,ht*.14f},M(i%6?0x374533:0x9d4522,LEAF).scale(R(.5,1.32)),6,.4);
  }
 }
 for(int j=0;j<99;j++){V a=p+disk(2.4*j)*r*R(.59,.84);pine(a-Y*.31,R(1.34,4.4));}
 seed=keep;
}
// Continuous ring mesh: eroded buttresses and horizontal ledges, no independent vertex spikes.
void karst(V center,V ext,int color,int n){
 auto pt=[&](int i,int j){
  V u=disk(TAU*(i%n)/n);
  float a=u.x*2.8+center.x,b=u.z*2.8+center.z;
  float f=j*2.f/n, y=2*f-1;
  float crag=fb(a+.36*y,b+y*.57,5);
  float taper=powf(max(0.f,1-y*y),.36);
  float w=(.55+.64*crag+.095*N(a+y*7,b+y*8)+.053*sinf(y*33+crag*4))*taper;
  return center+ext*(u*w+X*(.137*y)+Y*y*(.93+.11*crag*taper));
 };
 for(int i=0;i<n;i++){
  V a=pt(i,0),b=pt(i+1,0);
  for(int j=1;j<=n/2;j++){
   V c=pt(i+1,j),d=pt(i,j);
   float moss=ease(.28,.71,fb(d.x*.54,d.z*.53+d.y*.052,4))*ease(.26,.87,2.f*j/n);
   quad(a,b,c,d,M(mix(rgb(color),rgb(0x434e33),moss),ROCK));
   a=d;b=c;
  }
 }
}

// All branches use a swept, shared cross-section along an arched taper.
void bough(V p,V v,float r,int depth,int hue,bool close){
 V tip=p+v,side=v.cross(disk(v.y)).unit();
 V bend=(side*R(-1.2,1.2)-Y*.92+disk(tip.x)*.83)*r;
 auto knot=[&](float t){return p+v*t+bend*(4*t*(1-t))+side*(r*.23*sin(2*PI*t));};
 V last[14];
 int segs=depth?9:4,n=depth?12:6;
 for(int i=0;i<=segs;i++){
  float t=float(i)/segs;
  V a=knot(t),axis=(knot(t+.01)-knot(t-.01)).unit(),b=side.cross(axis).unit(),c=axis.cross(b);
  V left,prev;
  for(int j=0;j<=n;j++){
   float angle=TAU*(j%n)/n;
   V q=a+(b*cos(angle)+c*sin(angle))*r*(1-.54*t+.42*powf(1-t,7))*(1+.074*sin(5*angle+t*1.62));
   if(j&&i)quad(prev,last[j],q,left,old.scale(.29+.19*hash2(j,depth)));
   if(j&&i==segs)tri(left,q,a,old.scale(.29));
   prev=last[j];left=q;last[j]=q;
  }
 }
 if(!depth){
  for(int i=0;i<(close?34:22);i++){
   V core=tip+disk(i*2.4)*R(.02,.48)*v.len()+Y*v.len()*R(-.16,.21);
   V e=knot(R(.54,1));pipe(e,core,r*.17,old,3,.002,false);
   M col=M(hue,LEAF).scale(R(.31,1.12));
   for(int j=0;j<(close?19:11);j++){
    V q=mix(e,core,R(.34,1)),a=disk(j*2.4+i)*min(r*R(1.61,5.21),close?.154f:(p.z<-1080?4.5f:.88f))+Y*r*R(-1.69,2.68),w=a.cross(Y)*R(.18,.46);
    quad(q,q+a*.52+w,q+a,q+a*.62-w,col.scale(R(.61,1.33)));
   }
  }
  return;
 }
 float start=R(0,6.28);
 for(int i=0;i<3;i++){
  V b=disk(start+i*2.4)*v.len()*R(.39,.76)+v*.31+Y*v.len()*R(.01,.35);
  bough(knot(i==0?.65f:.92f),b,r*R(.48,.68),depth-1,hue,close);
 }
}
void cypress(V p,float h,int hue){
 for(int i=0;i<7;i++){
  V v=disk(i*2.4)*h;
  curve(p+Y*h*.09,p+v*.06,p+v*.16-Y*h*.03,p+v*.28-Y*h*.17,h*.032,old.scale(.38),9);
 }
 bough(p,Y*.43*h+X*h*R(-.13,.13),.042*h,3,hue,p.z>-180);
}
void spur(V origin,float radius,float ht,int steps=48){
 // Fracture planes run into the ground, with ledges and small piles of broken stone.
 float az=R(0,10);
 if(origin.z>-165)steps=max(steps,118);
 else if(radius<20)steps=max(steps,45);
 int nx=steps,ny=steps;
 bool middle=origin.z<-164&&origin.z>-810&&abs(origin.x)<320;
 if(middle&&radius>18){nx=max(nx,int(min(299.f,radius*3.07f)));ny=max(ny,124);}
 if(radius>32&&!middle){nx=max(nx,97);ny=max(ny,65);}
 // Spend most of the vertical resolution on the exposed upper half.
 auto sample=[&](float a,float b){
   V n=disk(a);
   float y=(1-b)*ht;
   float g=fb(n.x*2.1+az,n.z*2.1+b*.87,4);
   float w=fb(n.z*4.5+b*2,n.x*4.5+az,5);
   float cap=1-ease(.954-.044*g-.037*w,1,b);
   float h=fb(n.x*13+az+b*3,n.z*13+b*7,4);
   float u=fb(n.x*18+b*11+az,n.z*18+b*12,4);
   float bedding=.5*sin(y*.98+g*4.3+az)+.5*sin(y*1.51+g*5.1);
   float grooves=powf(sat(1-abs(h-.51)*3.6),2);
   float l=(.64+.42*g+.25*w+.082*grooves+.108*u+.021*bedding)*(1-.255*b);
   float edge=powf(cap,.29f);
   float r=radius*l*edge;
   float shelf=.39*fb(n.x*5*edge+az,n.z*5*edge+b*8,4)-.18;
   float lip=ease(.72,.94,b)*ease(1,.945,b);
   return origin+n*r-Y*(y+radius*(cap*(.125*(w-.51)+.04*(u-.51))+lip*shelf*.65))+
      disk(az)*radius*(.064*sin(4*b+.41)*cap);
 };
 int begin=cliffNormals.size();
 vector<V> field(nx*(ny+1));
 auto at=[&](int x,int y){return y*nx+(x+nx)%nx;};
 for(int j=0;j<=ny;j++)for(int i=0;i<nx;i++){
   float b=1-powf(1-j/float(ny),1.53f);
   field[at(i,j)]=sample(TAU*i/nx,b);
 }
 for(int j=0;j<=ny;j++)for(int i=0;i<nx;i++){
   V dx=field[at(i+1,j)]-field[at(i-1,j)];
   V dy=field[at(i,min(ny,j+1))]-field[at(i,max(0,j-1))];
   cliffNormals.push_back(j==ny?Y:dy.cross(dx).unit());
 }
 if(cliffNormals.size()>=16777216)abort();
 auto face=[&](int a,int b,int c){
   tri(field[a],field[b],field[c],M(V(begin+a,begin+b,begin+c),50));
 };
 for(int j=0;j<ny;j++)for(int i=0;i<nx;i++){
   int a=at(i,j),b=at(i+1,j),c=at(i+1,j+1),d=at(i,j+1);
   face(a,b,c);if(j+1<ny)face(c,d,a);
 }
 // Keep anchor sampling independent of tessellation.

 for(int j=0;j<=steps;j++){

  for(int i=0;i<=steps;i++){
   float a=(i%steps)*TAU/steps,b=j/float(steps);V n=disk(a);
   V q=sample(a,b);
   if(radius>32&&b>.17){
    float v=fb(n.x*13+b*9+az,n.z*16+b*14,5);

    // Ledges and tree lines cluster in the folds. Isolate this random stream
    // so adding vegetation doesn't move all of the next mountains.
    if(j>0&&i>0&&b<.98&&v>.49&&origin.z<-180&&abs(origin.x)<510){
     unsigned prevSeed=seed;
     seed=297743u*(j+1)+45007u*i+int(az*912.8f);
     if(R()<(b>.79?.062:.016))mountainPine(q-Y*2,R(4,16));
     seed=prevSeed;
    }
   }
   if(i&&j){
    if(b>.68&&b<.99&&R()<.013)mountainPine(q-Y*.55,R(2,6));
    if(origin.z>-165&&b>.6&&R()<.044){
      for(int k=0;k<7;k++){
       V a=q+n*.11+disk(k*2.4)*R(.02,.33);
       V d=(disk(k*2.4)*.42+Y*R(-.41,.52))*R(.51,1.23);
       V w=d.cross(Y)*.12;
       M shade=M(0x486032,LEAF).scale(R(.34,1.19));
       for(int j=-2;j<=2;j++){
        V leaf=d*(.81+.16*cos(i+j*3))+w*j*1.36;
        quad(a,a+leaf*.42+w*.44,a+leaf,a+leaf*.61-w*.48,shade.scale(.82+.16*cos(j+2*k)));
       }
      }
    }
   }

  }
 }
}
void fall(V a,float length,float width){
 if(a.z>-150)a=a+Z*(.49*width)-X*copysignf(width*.21,a.x);
 unsigned keep=seed;
 // Rim boulders overlap the water at different depths, hiding the emitter.
 for(int i=-12;i<=12;i++){
  float u=i/24.f,h=R(.023,.091)*width;
  if(abs(i)>8)h*=2.1;
  V p=a+V(width*u,-h*.59-width*(.094*N(u*9,a.z)+.06*cos(19*u)),width*R(-.105,.061));
  if(i%4!=1)buttress(p+Y*h*.83,h*1.24,h*4,51+i);
  if(i%3)for(int k=0;k<12;k++){
   V b=p+disk(k*2.4)*h*.72;
   V d=disk(k*2.4)*h*.68+Y*h*hash2(i,k),w=d.cross(Y)*.12;
   quad(b,b+d*.53+w,b+d,b+d*.43-w,M(0x44552b,LEAF));
  }
 }
 // Continuous sheet attached to a spillway, plus disrupted foam at the edges.
 V row[129];
 for(int j=0;j<=56;j++){
  float v=j/56.f;
  V l,prev;
  for(int i=0;i<=128;i++){
   float x=i/128.f-.5f,n=fb(x*8+a.z*.024,v*2.84,4);
   V p=a+V(width*(x*(1+.28*v)+.114*v*v*(n+1)),
    -v*v*length*(.98+.084*n)-width*(.094*N(x*9,a.z)+.06*cos(19*x)),width*((1.25+n*.51)*v-.17+.096*n));
   float flow=fb(x*12+a.z,v*.62,3);
   if(i&&j&&flow>.259+.12*v+.14*abs(x))quad(prev,row[i],p,l,M(0xcadce0,25).scale(.23+.41*n));
   prev=row[i];l=p;row[i]=p;
  }
 }
 for(int i=0;i<192;i++){
  float x=R(-.49,.49)*width,z=R(-.13,.13),w=width*R(.002,.012),a0=R(.77,1.1),v0=R(1.22,1.81);
  if(N(x*2.2,a.z)<.41)continue;
  auto track=[&](float u){return a+V(x*(1+.28*u)+u*R(-.11,.11)+width*.21*u*u,-length*u*u*a0,z+width*(u*v0-.12));};
  V p=track(.05);
  for(int j=1;j<=28;j++){
   V q=track(.05+.95*j/28.f);quad(p,p+X*w,q+X*w*R(.21,1.2),q,M(0xc6d9de,25).scale(R(.36,.85)));p=q;
  }
 }
 seed=keep;
}
void wildGarden(V p,float s){
 for(int n=0;n<23;n++){
  V o=p+disk(2.4*n)*R(.04,1.7)*s;
  float h=R(.32,1.46)*s;
  for(int i=0;i<9;i++){
   float arc=R(.54,1.31);V u=disk(i*2.4+n),side=u.cross(Y);
   auto blade=[&](float f,float x){
    return o+(u*f*.71+Y*(arc*f-.85*f*f-.019*abs(x))+side*x*.068*sin(PI*f))*h;
   };
   M m=M(n%3?0x4d6b31:0x284b39,LEAF).scale(R(.4,1.3));
   for(int j:{-1,1})for(int k=0;k<7;k++){
    float a=k/7.f,b=(k+1)/7.f;
    quad(blade(a,0),blade(b,0),blade(b,j),blade(a,j),m.scale(1+j*.15));
   }
  }
  if(n%4==1){
   V top=o+Y*h*.76;pipe(o,top,h*.012,old,6);
   for(int k=0;k<18;k++){
    V v=disk(k*2.4),u=v.cross(Y),tip=top+(v*.21+Y*(.046+.013*k))*h;
    quad(top,mix(top,tip,.6f)+u*.056*h,tip,mix(top,tip,.6f)-u*.056*h,M(0xe9afaa,LEAF).scale(R(.65,1.12)));
   }
   oval(top+Y*h*.09,V(.047*h),ember,8);
  }
 }
}

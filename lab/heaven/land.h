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
 vector<V> last(steps+1);
 for(int j=0;j<=steps;j++){
  V left,oldleft;
  for(int i=0;i<=steps;i++){
   float a=(i%steps)*TAU/steps,b=j/float(steps);V n=disk(a);
   float g=fb(n.x*4+az,n.z*4+b*2,5),o=fb(n.z*12+b*3,n.x*12+b*5+az,4);
   float fracture=1-abs(2*g-1);
   float l=(.69+.38*g+.18*o+.19*fracture*fracture+.017*sin(b*52+g*5)+.094*(o-.51)*sin(b*59+g*7))*(1-.26*b);
   float top=1-ease(.88,1,b);
   V q=origin+n*(radius*l*sqrtf(top))-Y*ht*(1-b)+Y*(g-.5)*radius*top;
   if(radius>32&&b>.17){
    float v=fb(n.x*13+b*9+az,n.z*16+b*14,5);
    q=q+(n+Y*.24)*radius*(v-.48)*.29;
    // Ledges and tree lines cluster in the folds. Isolate this random stream
    // so adding vegetation doesn't move all of the next mountains.
    if(j>0&&i>0&&b<.98&&v>.49&&origin.z<-180&&abs(origin.x)<510){
     unsigned prevSeed=seed;
     seed=297743u*(j+1)+45007u*i+int(az*912.8f);
     if(R()<(b>.79?.062:.016))pine(q-Y*2,R(4,16));
     seed=prevSeed;
    }
   }
   if(i&&j){
    float moss=ease(.51,.84,g*.7+o*.3+.28*b);
    V base=mix(rgb(0x605551),rgb(0x43543a),moss)*(.57+.58*g+.25*o);
    quad(oldleft,last[i],q,left,M(base,ROCK));
    if(b>.68&&b<.99&&R()<.013)pine(q-Y*.55,R(2,6));
    if(origin.z>-165&&b>.6&&R()<.044){
      for(int k=0;k<7;k++){
       V a=q+n*.11+disk(k*2.4)*R(.02,.33);
       V d=(disk(k*2.4)*.42+Y*R(-.41,.52))*R(.51,1.23);
       V w=d.cross(Y)*.12;
       quad(a,a+d*.62+w,a+d,a+d*.63-w,M(0x486032,LEAF).scale(R(.34,1.19)));
      }
    }
   }
   oldleft=last[i];left=q;last[i]=q;
  }
 }
}
void fall(V a,float length,float width){
 unsigned keep=seed;
 // Continuous sheet attached to a spillway, plus disrupted foam at the edges.
 V row[129];
 for(int j=0;j<=56;j++){
  float v=j/56.f;
  V l,prev;
  for(int i=0;i<=128;i++){
   float x=i/128.f-.5f,n=fb(x*8+a.z*.024,v*2.84,4);
   V p=a+V(width*(x*(1+.28*v)+.114*v*v*(n+1)),
    -v*v*length*(.98+.084*n),width*((1.25+n*.51)*v-.17+.096*n));
   if(i&&j)quad(prev,row[i],p,l,M(0xcadce0,25).scale(.33+.45*n));
   prev=row[i];l=p;row[i]=p;
  }
 }
 for(int i=0;i<192;i++){
  float x=R(-.48,.48)*width,z=R(-.13,.13),w=width*R(.002,.012),a0=R(.77,1.1),v0=R(1.22,1.81);
  auto track=[&](float u){return a+V(x*(1+.28*u)+u*R(-.11,.11)+width*.21*u*u,-length*u*u*a0,z+width*(u*v0-.12));};
  V p=track(0);
  for(int j=1;j<=28;j++){
   V q=track(j/28.f);quad(p,p+X*w,q+X*w*R(.21,1.2),q,M(0xc6d9de,25).scale(R(.36,.85)));p=q;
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

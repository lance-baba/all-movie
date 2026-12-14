// Components follow the local wall frame. Positive Z is outside.
M lime(0xc9b99f,STUCCO),tar(0x3a3733,TAR),jade(0x35554c,BOARD),walnut(0x62422e,BOARD);
void opening(V at,float w,float h,int div,M trim,bool active,int mode){
 Tag category(2);
 Frame old=place(at);
 box({0,0,-.05},{w+.14,h+.14,.18},coal);
 for(int s:{1,-1}){
  box({s*w*.5,0,.041},{.082,h+.17,.17},trim);
  box({0,s*h*.5,.061},{w,.079,.16},trim);
  box({0,s*h*.5,.136},{w+.091,.026,.05},trim);
 }
 box({0,-.5*h-.092,.053},{w+.34,.091,.36},cement);
 float pitch=w/div;
 for(int i=0;i<div;i++){
  float x=(i+.5)*pitch-w*.5;
  box({x-pitch*.5,0,.093},{.041,h,.091},trim);
  float bar=mode==1?.26f:.02f;
  box({x,bar*h,.094},{pitch,.034,.093},trim);
  V tint=mode==1?V(.52,.634,.574):V(.81,.541,.28);
  panel({x,0,.054},X*pitch,Y*h,active?M(tint*R(.39,1.96),LIGHT):M(0x445459,MIRROR));
  if(active&&i%3){
   float panelH=h*R(.22,.67);
   for(int k=0;k<9;k++)
    box({x+pitch*(k-4)/9,h*.5-panelH*.5,.085},{pitch/9,panelH,.026},trim.scale(R(.58,1.02)));
  }
 }
 if(mode==2)for(int s:{-1,1}){
  Frame f=place({s*(w*.5+.084),0,.118},disk(s*R(.045,.278)),Y,disk(s*.144).cross(Y));
  float a=w*.467;
  box({s*.5*a,0,0},{a,h,.039},trim);
  for(int j=0;j<26;j++)box3({s*.5*a,h*((j+.5)/26-.5),.033},X*(a-.145),Y*(h/27)-Z*.019,Z*.022,trim.scale(R(.76,1.09)));
  for(float y:{-.39f,.39f})box({s*.5*a,y*h,.047},{a,.055,.024},iron);
  F=f;
 }
 F=old;
}
void downpipe(float x,float top,float z,float r,M m){
 Tag category(4);
 V p(x,.11,z);
 pipe(p,p+Y*top,r,m,18);
 for(float h=.33;h<top;h+=R(1.42,2.05)){
  V q=p+Y*h;
  pipe(q,q+Y*.127,r+.009,m,18);
  ring(q+Y*.035,X,Z,r+.01,.008,iron,20);
  beam(q,q-Z*z,.076,.048,iron);
 }
}
void wire(V a,V b,int count,float sag){
 Tag category(4);
 for(int i=0;i<count;i++){
  V offset(.025*i,.049*i,.036*i);
  rope(a+offset,b+offset,V(.071,-sag*R(.73,1.24),.034),R(.005,.016),seal,24);
 }
}
void pot(V p,float k,bool flowers){
 Tag category(3);
 M clay(0x995333,STUCCO);
 V q=p+Y*(.291*k);
 pipe(p,q,.118*k,clay,26,.186*k);ring(q,X,Z,.185*k,.017*k,clay);
 pipe(q,q+Y*.006,.164*k,coal,21);
 for(int i=0;i<82;i++){
  V dir=disk(R(0,TAU)),base=q+dir*R(.014,.101)*k;
  V mid=base+(Y*R(.15,.43)+dir*R(.046,.191))*k;
  V end=mid+(Y*R(-.23,.229)+dir*R(.09,.23))*k;
  V n=dir.cross(Y)*R(.014,.053)*k;
  M leaf=M(0x3e5621,LEAF).scale(R(.42,1.52));
  V tip=(mid+end)*.5+Y*.022*k;
  V ridge=mid+Y*.021*k;
  for(int s:{-1,1}){
   tri(base,ridge,mid+n*s,leaf);
   quad(mid+n*s,ridge,tip,tip+n*(.69*s),leaf);
   tri(end,tip+n*(.69*s),tip,leaf);
  }
  if(flowers&&i%4==0)pipe(mid,mid+Y*.124*k,.0022*k,leaf,5);
  if(flowers&&i%4==0)for(int j=0;j<6;j++){
   V a=mid+ball()*.053*k+Y*.125*k;
   tri(a,a+ball()*.045*k,a+ball()*.047*k,M(0xba2440,LEAF).scale(R(.42,1.33)));
  }
 }
}
void scraps(float radius,int n){
 Tag category(3);
 for(int i=0;i<n;i++){
  V p=disk(R(0,TAU))*R(1.12,radius);
  float r=R(.008,.054);
  V a=disk(R(0,TAU))*r,b=a.cross(Y)*R(.21,.64);
  M old=M(0x987035,BOARD).scale(R(.13,1.21));
  p.y=.0017;V m=p+Y*r*.26;
  tri(p-a,m+b,m,old);tri(p-a,m-b,m,old);tri(p+a,m+b,m,old);tri(p+a,m-b,m,old);
 }
}
void reel(V p,float r,M material,int count){
 Tag category(3);
 for(int j=0;j<count;j++){
  float k=R(.916,1.04);
  cord(46,.012,material,[&](float u){
   float a=u*TAU;
   return p+V(r*k*cosf(a),r*k*1.51*sinf(a),.017*j+.013*sinf(3*a));
  });
 }
 V tip=p+X*r+Z*.043;
 rope(tip,p+V(.28,-.756,.037),V(.17,-.02,.05),.014,material);
}

void creeper(V root,float length,float fall){
 // Leaves emerge in alternating pairs from the bending stem.
 float phase=R(0,TAU),size=R(.72,1.3);
 auto line=[&](float u){
  return root+V(length*u+.071f*sin(9*u+phase),-.092*sinf(14*u)-fall*u*u,.066*cosf(u*11)+.107*u);
 };
 cord(28,.008,walnut,line);
 for(int i=0;i<47;i++){
  V a=line(i/47.f);
  V b=a+V(R(.04,.114)*(i%2?1:-1),R(-.114,.073),R(.013,.153));
  pipe(a,b,.003,jade,4);
  for(int j=0;j<3;j++){
   V axis=(ball()-Y*.51+Z*.43).unit(),w=axis.cross(X+ball()*.8).unit()*R(.019,.047)*size;
   V mid=b+axis*R(.04,.103)*size;
   V end=mid+axis*R(.039,.079)-Y*.039;
   M m=M(R()<.22?0x96902c:0x4a6025,LEAF).scale(R(.33,1.488));
   tri(b,mid+w,mid,m);tri(b,mid-w,mid,m);tri(end,mid+w,mid,m);tri(end,mid-w,mid,m);
  }
 }
}

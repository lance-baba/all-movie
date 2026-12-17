// Stilted double gallery. Local X follows the ledge, +Z faces the valley.
const M copperGreen(0x315553,METAL),plaster(0xd4be99,CONCRETE),basalt(0x605b55,ROCK);
void gallery(V p,float angle,int bays,float pitch,float h,bool tall){
 V u=disk(angle);
 Frame g=place(p,u,Y,u.cross(Y));
 float width=bays*pitch,depth=.64*pitch;
 for(int i=0;i<=bays;i++){
  V a(i*pitch-width*.5,0,0);
  for(int j:{-1,1}){
   V c=a+Z*depth*.73*j;
   pipe(c-Y*(tall?122:4),c,.57,basalt,10,.49);
   pipe(c,c+Y*h,.32,vermilion,12);
   for(int s:{-1,1}){
    if((!i&&s<0)||(i==bays&&s>0))continue;
    beam(c-Y*5,c+X*s*pitch*.43,.43,.43,old);
    beam(c+Y*h*.7,c+Y*(h-.52)+X*s*pitch*.29,.32,.31,old);
   }
   for(int k=0;k<4;k++)
    box(c+Y*(h-.85+k*.33),V(1.33+k*.68,.35,1.73+k*.87),k%2?old:copperGreen);
   if(j>0&&i%3==1)lantern(c+Z*1.39+Y*(h-2),.48);
  }
  if(i==bays)break;
  V b=a+X*pitch*.5;
  box(b-Y*.55,{pitch,1.1,depth*2},basalt);
  box(b+Y*h,{pitch+.02,.72,depth*2.22},vermilion);
  for(int j:{-1,1}){
   for(float t:{.26f,1.38f})box(b+Z*j*depth*.91+Y*t,{pitch,.19,.19},chalk);
   for(int k=0;k<8;k++)box(a+X*k*pitch*.125+Z*j*depth*.91+Y*.7,{.129,1.55,.129},stone);
   auto node=[&](float x,float t){
    float curl=ease(.76,1,abs(x*2/width));
    return V(x*(1+t*1.8/width),h+.53+depth*(.84*(1-t)*(1-t)+.52*curl*t*t),depth*1.22*t*j);};
   for(int m=0;m<17;m++){
    float l=a.x+pitch*m/17,r=l+pitch/17;
    for(int k=0;k<5;k++){
     float q=k*.2;
     quad(node(l,q),node(r,q),node(r,q+.2),node(l,q+.2),blacktile.scale(.61+.92*hash2(i,m)));
     if(m%2==0)pipe(node(l,q),node(l,q+.2),.09,blacktile,5,-1,false);
    }
    beam(node(l,1),node(r,1),.24,.33,bronze);
   }
  }
 }
 F=g;
}
// Mouth flares below the bronze waist. Interior is hollow and the lip is closed.
void bell(V p,float s){
 Frame f=place(p,X*s,Y*s,Z*s);
 const int n=80;
 auto point=[&](float a,float v,int side){
  float r=4.17+2.16*powf(1-v,5)-1.68*powf(v,6)+side*.21;
  return disk(a)*r+Y*(v*10.78+.29*cosf(6*a)*powf(1-v,4));};
 for(int i=0;i<n;i++){
  float a=i*TAU/n,b=a+TAU/n;
  for(int j:{-1,1})for(int k=0;k<24;k++){
   float v=k/24.f,w=(k+1)/24.f;
   quad(point(a,v,j),point(b,v,j),point(b,w,j),point(a,w,j),bronze.scale(j==1?1:.39));
   if(k==0||k==4||k==19||k==22)pipe(point(a,v,1),point(b,v,1),.115,gold,6,-1,false);
  }
  quad(point(a,0,-1),point(b,0,-1),point(b,0,1),point(a,0,1),gold);
  if(i%2==0)for(int k=0;k<4;k++)oval(point(a,.51+.063*k,1),V(.216),gold,8);
 }
 pipe(Y*10.55,Y*11,3.13,bronze,40,1.3);
 ring(Y*11.86,X,Y,1.33,.46,gold,40);
 pipe(Y*12.86,Y*19.3,.24,ebony,10);
 pipe(Y*3.25,Y*10.7,.21,ebony);
 oval(Y*2.34,V(1.41),ebony,24);
 F=f;
}
void belfry(V p){
 Frame f=place(p);
 pipe(-Y*18,Y,28,basalt,12,25);
 for(int i=0;i<12;i++){
  V a=disk(i*TAU/12)*20,b=disk((i+1)*TAU/12)*20;
  pipe(a,a+Y*42,1.06,vermilion,20,.84);
  for(float y:{1.f,2.f,31.f,36.f,39.f})pipe(a+Y*y,a+Y*(y+.59),1.28,gold,16);
  beam(a+Y*27,b+Y*39,1.05,1,old);
  beam(a+Y*39,b+Y*27,1.05,1,old);
  for(int k=0;k<6;k++){
   float t=k/6.f;
   V v=mix(a,b,t);
   pipe(v,v+Y*3.4,.24,stone);
   box(a+Y*(38+k*1.02),{4+k*1.16,1,5+k*.71},k%2?old:copperGreen);
  }
  beam(a+Y*3,b+Y*3,.37,.44,stone);
  beam(a+Y*41,b+Y*41,3,2,old);
  if(i%3==0)beam(a+Y*41,-a+Y*41,1.2,1.83,old);
 }
 bell(Y*6,1.87);
 roof(Y*42,34,12,8,true);
 pipe(Y*47,Y*59,15,vermilion,12,12);
 roof(Y*57,27,25,8,true);
 pipe(Y*80,Y*94,1.6,gold,12,.04);
 for(int j=0;j<6;j++)ring(Y*(82+1.32*j),X,Z,3-.43*j,.28,gold);
 F=f;
}
// The mountaintop observatory is a single spatial landmark, visible through its own rings.
void observatory(V p,float rad){
 Frame f=place(p,X*rad,Y*rad,Z*rad);
 for(int i=0;i<4;i++){
  float a=.37+i*PI*.5;
  V u=disk(a);
  pipe(u*.66-Y*1.48,u*.66-Y*.63,.14,basalt,14,.079);
  curve(u*.66-Y*.67,u*.69-Y*.51,u*.97-Y*.42,u-Y*.21,.089,copperGreen,15,.044);
 }
 ring(-Y*.216,X,Z,.999,.038,copperGreen,192);
 ring(-Y*.181,X,Z,.986,.011,gold,192);
 for(int k=0;k<48;k++){
   V a=disk(k*TAU/48);
   pipe(a*.994-Y*.234,a*.994-Y*.172,.014,gold,8);
 }
 pipe(-Y*1.6,-Y*1.32,.97,basalt,16,.83);
 for(int i=0;i<6;i++)pipe(-Y*(1.32-.023*i),-Y*(1.29-.023*i),.89-.049*i,i%2?bronze:stone,32);
 pipe(-Y*1.21,-Y,.14,bronze,20,.29);
 for(int i=0;i<4;i++){
  V u=i==0?X:disk(i*1.282);
  float tilt=i==0?.13:i==1?1.34:i==2?.79:-.32;
  V v=Y*cos(tilt)+u.cross(Y)*sin(tilt),w=u.cross(v);
  float radius=1-i*.076;
  for(int j:{-1,1})ring(w*.019*j,u,v,radius,.012,gold,180);
  for(int k=0;k<180;k++){
   V n=u*cos(k*TAU/180)+v*sin(k*TAU/180);
   box3(n*radius,n*(k%5?.022:.068),n.cross(w)*.016,w*.042,k%5?copperGreen:gold);
  }
 }
 V axis=V(.4,1,.13).unit();
 pipe(-axis*.86,axis*1.17,.018,bronze,16);
 oval({},V(.19),gold,48);oval(axis*1.145,V(.041),ember,16);
 F=f;
}
// Inhabited shelf, different silhouette and roof pitch from the imperial sanctuary.
void hamlet(V p,float turn,int n,float s){
 V u=disk(turn);
 Frame f=place(p,u*s,Y*s,u.cross(Y)*s);
 for(int i=0;i<n;i++){
  int row=i/5;
  float w=R(4.2,6),d=R(3,5),h=R(3.6,7.2);
  V a((i%5-2)*14+R(-1,1),row*4,-row*13+R(-1.2,1.2));
  box(a-Y*14,{14.1,28,13.9},basalt);
  box(a+Y*h*.5,{2*w,h,2*d},i%3?plaster:old);
  for(int k:{-1,1}){
   for(int j=-2;j<=2;j++){
    V b=a+V(j*w*.435,h*.56,k*(d+.05));
    box(b,{1.38,h*.42,.14},ebony);
    if(hash2(i,j)>.57)box(b+Z*k*.11,{.97,h*.31,.11},glow({.47,.184,.054}));
   }
   for(int j=0;j<4;j++){
    auto pt=[&](float v,int sign){return a+V(sign*(w+1),h+d*.76*(1-v)*(1-v),k*v*(d+1));};
    quad(pt(.25*j,1),pt(.25*j,-1),pt(.25*j+.25,-1),pt(.25*j+.25,1),blacktile.scale(.78+hash2(i,row)));
   }
   beam(a+V(-w-1,h,k*(d+1)),a+V(w+1,h,k*(d+1)),.33,.4,vermilion);
   tri(a+V(k*w,h,-d),a+V(k*w,h,d),a+V(k*w,h+d*.75,0),old);
  }
  if(i%3==0)mountainPine(a+X*(w+.73)+Z*d,R(6,16));
 }
 F=f;
}
// An open lookout has a crane-shaped plan and a parapet. No roof or posts.
void lookout(V p,float angle,float scale){
 V u=disk(angle);
 Frame g=place(p,u*scale,Y*scale,u.cross(Y)*scale);
 for(int i=0;i<5;i++){
  float r=27-i*3.1;
  pipe(-Y*(i*4.2+5),-Y*(i*4.2),r-3,basalt,32,r);
  pipe(-Y*(i*4.2+.7),-Y*(i*4.2),r+.46,stone,32);
 }
 for(int k=0;k<48;k++){
  if(k>32&&k<40)continue;
  V a=disk(k*TAU/48)*26,b=disk((k+1)*TAU/48)*26;
  pipe(a,a+Y*2.19,.26,stone,8);
  beam(a+Y*1.6,b+Y*1.6,.24,.28,stone);
  beam(a+Y*.7,b+Y*.7,.19,1.27,basalt);
  if(k%4==0)oval(a+Y*2.21,V(.39),gold,10);
 }
 for(int k=0;k<3;k++)ring(Y*.1,X,Z,5.f+k*5,.11,bronze,80);
 F=g;
}
// A single rising stone stair with newel posts and a landing at the top.
void pilgrimSteps(V start,V end,float w){
 V v=end-start,h=V(v.x,0,v.z),forward=h.unit(),across=Y.cross(forward);
 int n=max(8,int(max(abs(v.y)/.29f,h.len()/.73f)));
 for(int i=0;i<n;i++){
  V a=start+v*(float(i)/n);
  box3(a-Y*.48,across*w,Y*.99,h*(1.06/n),i%4?basalt:rock);
  if(i%5)continue;
  box3(a-Y*4,across*(w+.52),Y*5.9,h*(5.2/n),basalt);
  for(int j:{-1,1}){
   V b=a+across*(w*.49*j);
   pipe(b-Y*1.12,b+Y*1.65,.24,chalk,8);
   beam(b+Y*1.4,b+v*(5.f/n)+Y*1.4,.26,.26,stone);
   if(i%25==0)oval(b+Y*1.83,V(.39),bronze,10);
  }
  if(i%25==0)box3(a-Y*43,across*w*.74,Y*82,forward*3.5,basalt);
 }
}
// Courtyard enclosed by lime plaster. Circular gate cut directly into the wall.
void moonGarden(V p,float turn,float size){
 V u=disk(turn);
 Frame g=place(p,u*size,Y*size,u.cross(Y)*size);
 box(-Y*7,{51,14,33},rock);
 box(Y*.08,{50,.25,32},stone);
 V center(0,4,15);
 for(int j:{-1,1}){
  box({j*24.f,4,0},{.84,8,31},plaster);
  box({j*14.15f,4,15},{20.31,8,.87},plaster);
  if(j==1)for(int k=0;k<32;k++){
   auto pt=[&](int n){return center+V(j*4*cos(n*PI/32),4*sin(n*PI/32),0);};
   V a=pt(k),b=pt(k+1);
   quad(a,b,V(b.x,8,15),V(a.x,8,15),plaster);
   V c={a.x,8-a.y,15},d={b.x,8-b.y,15};
   quad(c,d,V(d.x,0,15),V(c.x,0,15),plaster);beam(c,d,.48,1.2,blacktile);
   beam(a,b,.48,1.2,blacktile);
  }
  pipe({j*21.f,0,-10},{j*21.f,9,-10},.56,vermilion,10);
 }
 box({0,8.17,15},{51,.69,2.15},blacktile);
 box({0,4,-15},{48,8,.93},plaster);
 for(int i=0;i<11;i++)mountainPine({(i%2?-1.f:1.f)*R(7,21),0,R(-12,9)},R(7,17));
 F=g;
}

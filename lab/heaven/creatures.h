// A swept section, transported along the guide. Roots are buried in the skin.
// Taper the curved silhouettes, not just their pixel brightness.
void lockOfHair(V a,V b,V c,V d,float w,M color,int count=11,float thin=.64){
 auto loc=[&](float t){float v=1-t;return a*v*v*v+b*3*v*v*t+c*3*v*t*t+d*t*t*t;};
 V start=loc(.018)-a,n=ortho(start.unit()),last[10];
 int sides=thin>.9?9:5;
 for(int k=0;k<=count;k++){
  float t=k/(float)count;
  V p=loc(t),dir=(loc(t+.003)-loc(t-.003)).unit();
  V side=dir.cross(n).unit();n=side.cross(dir);
  float r=w*powf(1.001-t,.73f)*(.78+.25*sin(3.5*t));
  V prev,left;
  for(int j=0;j<=sides;j++){
   float ang=(j%sides)*TAU/sides;
   V q=p+(n*cosf(ang)+side*thin*sinf(ang))*r;
   if(j&&k)quad(prev,last[j],q,left,color.scale(.61+.65*t+.13*cosf(ang*2)));
   prev=last[j];left=q;last[j]=q;
  }
 }
}
// The dragon follows a single travelling curve. Sections share vertices at joins.
V spineAt(float t,float distance){
  float x=-32*(t-9.4);
  float a=(x+distance);
  return V(a,59+9*sin(a*.057-.93*t+8.9)+.43*distance+5*sin(.61*t),-256+8*sin(a*.041+.86*t));
}
void riverDragon(float t){
 hideCorners.clear();
 auto center=[&](float s){return spineAt(t,s);};
 auto axis=[&](float s){return (center(s+.14)-center(s-.14)).unit();};
 auto point=[&](float s,float theta,float factor){
  V v=axis(s),u=Y.cross(v).unit(),w=v.cross(u);
  float r=(3.83+.16*sin(s*.26))*powf(max(0.f,1-s/182),.74)*factor;
  // A broader scapula, narrower waist and paired bands of neck muscle.
  float scap=pulse(15.4,4.6,s)+.83*pulse(68.6,4.7,s);
  float mass=.16*pulse(5.1,5.4,s)+.25*scap-.072*pulse(27,6,s);
  float tendon=pulse(-.28+.23*sin(s*.35),.31,sin(theta));
  float flex=sin(t*2.3+.057*s+cos(theta));
  return center(s)+u*(cos(theta)*r*(1+mass*(.57+.63*tendon)+.041*flex*scap))
    +w*(sin(theta)*r*(1+.42*mass)-r*.076*scap);
 };
 const M ivory(0xbfa978,53),jadeM(0x25575c,54),whisker(0xe7be73,55);
 // One manifold control net: excise four windows and use their vertex IDs
 // as the first ring of each arm. No shoulder cap or internal torso wall.
 constexpr int around=38, endRow=259;
 struct Panel {int a,b,c,d,row,col,branch;};
 vector<V> skin;
 vector<Panel> cells;
 auto vertex=[&](V p){skin.push_back(p);return int(skin.size())-1;};
 auto id=[](int i,int j){return i*around+(j+around)%around;};
 struct Arm {V a,b,c;};
 Arm limb[4];
 vector<V> normals;
 auto shape=[&](float time){
 float original=t;t=time;
 cells.clear();skin.clear();
 for(int i=0;i<=endRow;i++)for(int j=0;j<around;j++)
  vertex(point(i*.7f,j*TAU/around,1));
 for(int i=0;i<endRow;i++)for(int j=0;j<around;j++){
  bool cut=(i>=18&&i<26)||(i>=94&&i<102);
  if(cut&&((j>=around-5||j<1)||(j>=18&&j<24)))continue;
  cells.push_back({id(i,j),id(i,j+1),id(i+1,j+1),id(i+1,j),i,j,0});
 }
 for(int station:{22,98})for(int sign:{1,-1}){
  int number=(station==22?0:2)+(sign<0),j=sign>0?-2:21;
  int loop[28],next[28],m=0;
  for(int k=-3;k<3;k++)loop[m++]=id(station-4,j+k);
  for(int k=-4;k<4;k++)loop[m++]=id(station+k,j+3);
  for(int k=3;k>-3;k--)loop[m++]=id(station+4,j+k);
  for(int k=4;k>-4;k--)loop[m++]=id(station+k,j-3);
  float s=station*.7f;
  V v=axis(s),side=Y.cross(v).unit()*sign,up=v.cross(side)*sign;
  float bend=sin(2.3*t+sign+.057*s),swing=station==22?1:-1;
  V a=point(s,j*TAU/around,.97);
  V b=a+v*(swing*2.25f)-up*(3.42+.47*bend)+side*2.42;
  V c=b-v*(swing*2.91f)-up*(3.05+.53*bend)+side*1.33;
  limb[number]={a,b,c};
  // Rounded olecranon: approach and leave the elbow with the same tangent.
  auto path=[&](float f){
   float k=.44;
   V left=mix(a,b,1-k),right=mix(b,c,k);
   if(f<1-k)return mix(a,b,f);
   if(f>1+k)return mix(b,c,f-1);
   float x=(f-1+k)/(2*k);
   return mix(mix(left,b,x),mix(b,right,x),x);
  };
  V radial=-v;
  for(int row=1;row<=27;row++){
   float f=row/11.5f;
   V p=path(f),tangent=(path(f+.012)-path(f-.012)).unit();
   radial=(radial-tangent*radial.dot(tangent)).unit();
   V bin=tangent.cross(radial);
   float radius=.47+.61*ease(2,.92,f)+.88*ease(.94,0,f)
             +.15*pulse(1.33,.27,f)-.24*pulse(1,.28,f);
   for(int k=0;k<28;k++){
    float h=(k-3)*TAU/28;
    float sweep=sin(h*2+.58*f+.32*bend);
    V offset=radial*(cosf(h)*(1+.09*sweep))+bin*(sinf(h)*(.88+.12*f));
    // The carpus fans sideways into the palm, with no stacked pads.
    float palm=ease(1.76,2.22,f);
    offset=offset+side*(side.dot(offset)*palm*.62);
    float extension=max(0.f,f-2);
    next[k]=vertex(p+offset*(radius*(1-.28*ease(2.17,2.38,f)))
                   -v*(extension*.58)+up*(extension*extension*4.6));
   }
   for(int k=0;k<28;k++){
    int l=(k+1)%28;
    cells.push_back({loop[k],loop[l],next[l],next[k],row,k,number+1});
   }
   copy(next,next+28,loop);
  }
  V palmCenter;
  for(int index:loop)palmCenter=palmCenter+skin[index]/28.f;
  int cap=vertex(palmCenter+((c-b).unit()-v*.45+up*.54).unit()*.24);
  for(int k=0;k<28;k++)cells.push_back({loop[k],loop[(k+1)%28],cap,cap,28,k,number+1});
 }
 // Smooth the junction in the shared graph. Both sides see identical normals.
 vector<V> sums(skin.size());normals.assign(skin.size(),V());
 vector<int> degree(skin.size());
 vector<float> weight(skin.size());
 for(auto q:cells)for(int i:{q.a,q.b,q.c,q.d}){
  float w=q.branch?.26+.39*ease(8,0,q.row):
     .5*max(pulse(22,5,q.row),pulse(98,5,q.row));
  weight[i]=max(weight[i],w);
 }
 for(int pass=0;pass<12;pass++){
  fill(sums.begin(),sums.end(),V());fill(degree.begin(),degree.end(),0);
  for(auto q:cells){
   int v[]={q.a,q.b,q.c,q.d};
   for(int k=0;k<4;k++){
    int a=v[k],b=v[(k+1)%4];if(a==b)continue;
    sums[a]=sums[a]+skin[b];degree[a]++;
   }
  }
  for(size_t i=0;i<skin.size();i++)if(degree[i])
   skin[i]=mix(skin[i],sums[i]/degree[i],weight[i]);
 }
 for(auto q:cells){
  V n=(skin[q.c]-skin[q.a]).cross(skin[q.d]-skin[q.b]);
  for(int i:{q.a,q.b,q.c,q.d})normals[i]=normals[i]+n;
 }
 for(V &n:normals)n=n.unit();
 t=original;
 };
 // Sample a fixed rest pose once. Separation is a chord on the rest skin.
 // The spatial hash is only an acceleration structure; collisions check distance.
 struct Root {int panel;float u,w,gap;V rest;int prev;};
 static thread_local vector<Root> roots;
 if(roots.empty()){
  shape(221/24.f);
  vector<int> bins(65536,-1);
  auto key=[](int x,int y,int z){return (x*1187+y*8513+z*3571)&65535;};
  // Pin the layout to material coordinates. Stagger adjacent lanes by
  // half a pitch, then admit smaller irregular scales only near the hinges.
  int panel[259][38];
  for(auto& row:panel)fill(row,row+38,-1);
  for(int f=0;f<int(cells.size());f++){
   auto q=cells[f];if(!q.branch)panel[q.row][q.col]=f;
  }
  auto plant=[&](int f,float u,float w,float gap){
   if(f<0)return;
   auto q=cells[f];
   V r=mix(mix(skin[q.a],skin[q.b],u),mix(skin[q.d],skin[q.c],u),w);
   int x=floor(r.x*2),y=floor(r.y*2),z=floor(r.z*2);
   bool clear=true;
   for(int a=x-1;a<=x+1&&clear;a++)for(int b=y-1;b<=y+1&&clear;b++)
    for(int c=z-1;c<=z+1&&clear;c++)
     for(int h=bins[key(a,b,c)];h>=0;h=roots[h].prev){
      V delta=r-roots[h].rest;
      float test=.5*(gap+roots[h].gap);
      if(delta.dot(delta)<test*test){clear=false;break;}
     }
   if(clear){int &slot=bins[key(x,y,z)];roots.push_back({f,u,w,gap,r,slot});slot=roots.size()-1;}
  };
  constexpr int lanes=48;
  for(int lane=0;lane<lanes;lane++){
   float angle=TAU*lane/lanes;
   for(int k=0;k<360;k++){
    float row=.88f*(k+.5f*(lane&1))+.045*(hash2(lane,k)-.5)+.12*sin(3*angle+k*.072);
    if(row<0||row>=259)continue;
    float shoulder=max(pulse(22,11,row),pulse(98,11,row));
    float drift=.15*sin(.085*row+2*angle)+.54*shoulder*cos(angle)*pulse(-.26,.55,sin(angle));
    float col=around*(lane+.5f)/lanes+drift+.042*(hash2(k,lane)-.5);
    if(col<0)col+=around;
    if(col>=around)col-=around;
    float gap=.405f*(1-.18*shoulder)*(.39+.61*ease(259,70,row));
    plant(panel[int(row)][int(col)],col-int(col),row-int(row),gap);
   }
  }
  for(int pass=0;pass<11;pass++)for(int f=0;f<int(cells.size());f++){
   auto q=cells[f];if(q.c==q.d)continue;
   float u=hash2(f+83,pass+657),w=hash2(f+93,pass+111);
   float shoulder=max(pulse(22,8,q.row+w),pulse(98,8,q.row+w));
   if(!q.branch && (shoulder<.18 || abs(sinf(TAU*(q.col+u)/around)+.32)>.57))continue;
   float gap=q.branch?.145+.195*ease(11,0,q.row+w)+.062*pulse(14,6,q.row+w):.38;
   plant(f,u,w,gap*(.95+.1*hash2(f,pass+3)));
  }
 }
 shape(t);
#ifdef DRAGON_CAGE
 saveCage(skin,cells);
#endif
 for(size_t i=0;i<skin.size();i++)hideCorners.push_back({F.vec(normals[i]),rgb(0x27535a)});
 for(const Panel &q:cells){
  V a=skin[q.a],b=skin[q.b],c=skin[q.c],d=skin[q.d];
  tri(a,b,c,M(V(q.a,q.b,q.c),57));
  if(q.c==q.d)continue;
  tri(c,d,a,M(V(q.c,q.d,q.a),57));
 }
 // Average the flow on both sides of each shared shoulder edge.
 vector<V> flowField(skin.size());
 for(auto q:cells){
  V longitudinal=(skin[q.c]+skin[q.d]-skin[q.a]-skin[q.b]).unit();
  for(int id:{q.a,q.b,q.c,q.d})flowField[id]=flowField[id]+longitudinal;
 }
 for(int pass=0;pass<4;pass++){
  vector<V> field=flowField;
  for(auto q:cells){
   V mean=(flowField[q.a]+flowField[q.b]+flowField[q.c]+flowField[q.d]).unit();
   for(int id:{q.a,q.b,q.c,q.d})field[id]=field[id]+mean;
  }
  for(size_t k=0;k<field.size();k++)flowField[k]=field[k].unit();
 }
 Keratin::reset(hideCorners.size());
 int number=0;
 for(auto root:roots){
  const auto &q=cells[root.panel];
  V a=skin[q.a],b=skin[q.b],c=skin[q.c],d=skin[q.d];
  int i=q.row,j=q.col;
  float u=root.u,w=root.w;
  float seedA=hash2(number,51),seedB=hash2(number,42);
  ++number;
  auto interp=[&](const vector<V>& field){
   return mix(mix(field[q.a],field[q.b],u),mix(field[q.d],field[q.c],u),w);
  };
  V p=interp(skin),n=interp(normals).unit();
  V ds=mix(d-a,c-b,u),du=mix(b-a,c-d,w);
  float belly=0;
  V flow=interp(flowField).unit();
  if(!q.branch){
   float theta=TAU*(j+u)/around;
   float span=max(pulse(22,6,i),pulse(98,6,i));
   float lean=span*pulse(-.33,.46,sinf(theta));
   flow=flow+du.unit()*.45*(.18*sin(theta*2+i*.16)-.84*lean*cosf(theta));
   belly=ease(-.57,-.93,sinf(theta)+.11*(seedA-.5));
  }else flow=flow+du.unit()*.45*(.51*sin(j*.44+i*.26+q.branch));
  V tangent=(flow-n*n.dot(flow)).unit(),across=tangent.cross(n);
  // A thin plate following local curvature, raised only at the free edge.
  // Trunk pitch is measured in deformed material coordinates, not world X.
  float along=q.branch?1.24f*root.gap:.88f*ds.len();
  float cross=q.branch?1.12f*root.gap:du.len()*(38.f/48);
  along=min(along,root.gap*3.f);
  cross=min(cross,root.gap*2.3f);
  float len=along*(.75+.055*seedA),width=cross*(.65+.09*seedB+.055*belly);
  // The curved junction needs shorter reach, fuller flanks and a softer rim.
  float joint=q.branch?1.f:max(pulse(22,9,i+w),pulse(98,9,i+w))*pulse(-.31,.71,sinf(TAU*(j+u)/around));
  width=mix(width,.875f*root.gap,joint);
  len=mix(len,1.08f*root.gap,joint);
  float lift=min(width,len)*(.18+.04*seedB);
  float band=fb((i+w)*.095+q.branch*4,cosf(TAU*(j+u)/around)*2.1+1.3*sinf(TAU*(j+u)/around),4);
  V tone=mix(rgb(0x153746),rgb(0x43867a),sat(1.28*band-.12+.10*seedB));
  tone=mix(tone,mix(rgb(0x536255),rgb(0xb39d70),band),belly);
  tone=tone*(.88+.23*seedA);
  V dn=mix(normals[q.b]-normals[q.a],normals[q.c]-normals[q.d],w);
  float curve=clamp(dn.dot(du.unit()),0.f,.42f);
  int first=hideCorners.size();
  Keratin::bind(F.vec(tangent),TAU*(j+u)/around,i+w+q.branch*31,belly,number);
  V samples[5][3];
  const float Xs[]={-.71f,-.12f,.54f,.91f,1.f};
  const float Ws[]={.54f,1.f,.92f,.52f,.14f};
  for(int r=0;r<5;r++)for(int z=0;z<3;z++){
   float x=Xs[r],y=(z-1)*Ws[r]*(1+.09*joint);
   if(z!=1)x-=.085f*ease(.2,1,x);
   float keel=(z==1?.18f:0.f)*(1-.59f*belly);
   float height=lift*(.46+.58*x+keel-.22*y*y-(r==4?.16:0)+joint*(.36-.28*x*x))
                 -.5f*curve*y*y*width*width/max(.01f,du.len());
   V v=p+tangent*(len*x)+across*(width*y)+n*height;
   samples[r][z]=v;
   float stria=.067*(hash2(number+z,r)-.5);
   V normal=(n+across*(y*(.224+.45*curve)+stria)+tangent*(r==4?.28:.16*x-.075+stria)).unit();
   float luma=(.63+.41*ease(-.7,.56,x))*(1+.43*keel-.205*y*y+stria);
   V color=tone*luma;
   if(r==4)color=mix(color,rgb(0x86a993),.085+.075*seedB);
   hideCorners.push_back({F.vec(normal),color});
  }
  for(int r=0;r<4;r++)for(int z=0;z<2;z++){
   int k=first+r*3+z;
   V a=samples[r][z],b=samples[r][z+1],c=samples[r+1][z+1],d=samples[r+1][z];
   tri(a,b,c,M(V(k,k+1,k+4),57));tri(c,d,a,M(V(k+4,k+3,k),57));
  }
 }
 for(int i=0;i<260;i++){
  float s=i*.7;
  float power=1-s/182;
  if(i%2==0){
   // Clumps share a bend but have independent flyaways and tip lengths.
   for(int j:{1,-1})for(int k=0;k<7;k++){
    float clump=hash2(i/6,7+j),g=hash2(i,3*k+j),wave=.31*s-2.66*t+1.9*clump;
    float gust=sin(.53*s-2.2*t+j)+.42*cos(.73*s-3*t+k*.51);
    float length=(3.4+6*clump+3.8*g)*power;
    float lift=(.6+1.78*clump+.84*sin(wave)+.44*g)*power;
    V side=Y.cross(axis(s)).unit()*j;
    float rootS=s+.97*(hash2(i,j+871)-.5)+.54*(g-.5);
    V a=point(rootS,PI*.5-j*(.04+k*.052+.13*(g-.5)),.927);
    V b=a+axis(s)*length*.22+Y*(lift+.54*power)+side*(.26+g)*power;
    V c=point(s+length*.63,PI*.5-j*.17,1.03)+Y*(lift+.62*cos(wave)+gust*.64)+side*(.88+g)*power;
    V e=point(s+length,PI*.5-j*(.23+.32*g),1.03)+Y*(lift*.46+power*(1.34*sin(wave-.91)+gust*.72))+side*(.71+g)*power;
    M tone=M(k==4&&clump>.61?0xc08843:0x245058,55).scale(.43+.99*g);
    V split=side*((g-.5)*1.3)+Y*(.65*sin(9*g+wave));
    b=b+split*(.42*power);c=c-split*power;
    e=e+(split+axis(s)*(2.4*g-1.2))*power;
    lockOfHair(a,b,c,e,(.046+.097*g)*power,tone,15,.74);
    float fly=hash2(i+23,k+j*31);
    V drift=(side*(fly-.5)+Y*(.52-g))*power;
    lockOfHair(a,b+drift*.36,c+drift*.9,e+drift*3.6,.032*power,tone.scale(.78+fly),15,.75);
    if(k%3==1)lockOfHair(a,b+Y*.19,c+side*(.6-g)+drift,e+axis(s)*power*(1+2*g)+Y*(g-.5)*2,.044*power,tone.scale(1.31),12);
   }
  }
  if(i==22||i==98)for(int j:{-1,1}){
   // Articulate in the travelling spine frame. Left stays left through the turn.
   V v=axis(s),side=Y.cross(v).unit()*j,up=v.cross(side)*j;
   float curl=sin(t*2.3+j+.057*s);
   auto [a,b,c]=limb[(i==22?0:2)+(j<0)];
   auto joint=[&](V a,V b,float w,float r,M tone){
    V n=(b-a).unit(),x=n.cross(side).unit(),y=n.cross(x);
    auto radius=[&](float f){return mix(w,r,f)*(1+.16*sin(PI*f*1.32));};
    V last[21];
    for(int k=0;k<=16;k++){
     float f=k/16.f;
     V p=mix(a,b,f)+side*(.42*sin(PI*f));
     float size=radius(f);
     V prev,left;
     for(int m=0;m<=20;m++){
      float phi=m*TAU/20;
      V q=p+(x*cos(phi)+y*sin(phi))*size;
      if(k&&m)quad(prev,last[m],q,left,tone.scale(.76+.28*N(k*.36,m*.32)));
      prev=last[m];left=q;last[m]=q;
     }
    }
   };
   for(int l=0;l<14;l++){
    V p=mix(a,b,.72f)+side*.32;
    lockOfHair(p,p+side*.53,p+v*(1.3+l*.079)+side*1.32,p+v*(1.7+l*.097)+up*(.51*sin(l)+.81*curl)+side*(.7+.074*l),.16,M(0xb09a68,55));
   }
   for(int k=-1;k<=1;k++){
    V q=c-v*(1.52-.28*abs(k))-up*(.47+.26*k)+side*(1.08*k);
    joint(c,q,.39,.185,M(0x465849,54));
    for(int m=0;m<6;m++){
     float f=(m+.32)/6;
     V node=mix(c,q,f)+side*(.42*sin(PI*f));
     oval(node,V(.36-.14*f),M(m%2?0x3b564d:0x4c5e49,54),13);
    }
    lockOfHair(q+v*.21,q-v*.57,q-v*.53-up*.78,q+v*.14-up*1.16,.20,M(0xb9a478,53),12,.98);
   }
   lockOfHair(c,c+v*1.28,c+v*1.5-up*.34,c+v*.77-up*1.16,.32,ivory,13,.96);
  }
 }
 V z=axis(0),u=Y.cross(z).unit();
 Frame prev=place(center(0),u,z.cross(u),z);
 // Continuous transverse sections. The lower jaw opens about the back molar.
 float gape=.57+1.91*pulse(9.43,.82,t);
 auto muzzle=[&](int lower,float f,float a){
  float s=f*12.8f,g=ease(2,7,s),nose=pulse(10.84,1.47,s);
  float w=(4.08-.92*g+.33*nose+.24*pulse(4,1.63,s))*sqrtf(max(.00001f,1-powf(f,lower?13.f:9.f)));
  float line=-1.91+.39*nose-.22*pulse(6.7,1.51,s);
  float h=lower?(1.01+.37*(1-g)+.12*nose+.036*sin(2*s)):(3.01-1.96*g+.38*nose);
  float opening=gape*sat((s-3.1f)/9.7f);
  float y=lower?line-.14-h-opening+.43*ease(10.4,12.8,s):line+h;
  float b=sin(a),x=cos(a);
  return V((lower?.88:1)*w*copysign(powf(abs(x),.87),x),
    y+h*copysign(powf(abs(b),.73),b)*sqrtf(max(.00001f,1-powf(f,lower?19.f:12.f))),-s+(lower?.68f:0.f)*ease(9,12.8,s));
 };
 // Sample both sides of the seam with the same angular coordinate.
 for(int lower:{0,1}){
  int first=hideCorners.size();
  auto idx=[&](int i,int j){return first+i*80+j%80;};
  for(int i=0;i<=104;i++)for(int j=0;j<80;j++){
   float angle=TAU*j/80,f=i/104.f;
   auto pt=[&](float u,float v){return muzzle(lower,u,v);};
   V along=pt(min(1.f,f+.003f),angle)-pt(max(0.f,f-.003f),angle);
   V around=pt(f,angle+.022)-pt(f,angle-.022);
   V n=along.cross(around).unit(),p=pt(f,angle);
   float lip=sin(angle)*(lower?1:-1)*ease(1,.93,f);
   float fleck=fb(p.x*3.5+p.z*1.8,p.y*4.1-p.z,4);
   float fold=fb(p.x*.86+p.z*.54,p.y*.95,3);
   V tint=lower?mix(rgb(0x2a4a43),rgb(0x9a8356),sat(.23-.39*lip+.29*fold)):
       mix(rgb(0x153538),rgb(0x41726c),sat(.22+.74*fold));
   tint=mix(tint,rgb(0x946f46),ease(.24,.63,lip)*.64);
   tint=mix(tint,rgb(0x4a241d),ease(.64,.89,lip));
   V micro=V(fleck-.46,fold-.47,0)*.24;
   hideCorners.push_back({F.vec((n+micro).unit()),tint*(.63+.83*fleck)});
  }
  for(int i=0;i<104;i++)for(int j=0;j<80;j++){
   float a=TAU*j/80,b=TAU*((j+1)%80)/80,f=i/104.f,h=(i+1)/104.f;
   V l=muzzle(lower,f,a),r=muzzle(lower,h,a),u=muzzle(lower,h,b),v=muzzle(lower,f,b);
   int A=idx(i,j),B=idx(i+1,j),C=idx(i+1,j+1),D=idx(i,j+1);
   tri(l,r,u,M(V(A,B,C),57));tri(u,v,l,M(V(C,D,A),57));
  }
 }
 // Floor of mouth and tongue follow the mandible. The commissure
 // joins both gum lines, so the throat never opens onto the background.
 oval({0,-2.31,-4.12},{3.08,1.14,2.43},M(0x331b1c),32);
 auto tongue=[&](float f,float x){
   V q=muzzle(1,f,PI*.5);
   float dome=sin(PI*(f-.26)/.637);
   return q+V(x*(1.64+.19*dome)*sqrtf(sat(dome)),(.16+.36*dome)*(1-x*x)-.079*pulse(0,.16,x)-.13,0);
 };
 for(int i=0;i<42;i++)for(int k=0;k<22;k++){
   float f=.26+.637*i/42,h=f+.637/42,x=k/11.f-1,y=x+1/11.f;
   quad(tongue(f,x),tongue(h,x),tongue(h,y),tongue(f,y),M(0x843e40,53).scale(.75+.38*N(i*.3,k*.41)));
 }
 for(int side:{-1,1}){
   auto gum=[&](int lower,float f){
    float a=lower?.85:-.84;
    return muzzle(lower,f,side>0?a:PI-a);
   };
   for(int i=0;i<44;i++){
    float f=.247+.694*i/44,h=f+.694/44;
    for(int l:{0,1})pipe(gum(l,f),gum(l,h),.143,M(0x653435,53),9,.14,false);
    if(f<.55){
     V a=gum(0,f),b=gum(1,f),c=gum(1,h),d=gum(0,h);
     V crease=X*side*(.14+.12*sin(f*60));
     quad(a,d,(c+d)*.5+crease,(a+b)*.5+crease,M(0x452429));
     quad((a+b)*.5+crease,(c+d)*.5+crease,c,b,M(0x6b3831));
    }
   }
   for(int i=0;i<9;i++){
    float f=.56+.039*i;
    V a=gum(1,f)-X*side*.24-Y*.07;
    float len=.17+.13*hash2(i,12)+.18*pulse(6,.88,i);
    lockOfHair(a,a+Y*len*.52,a+Y*len+Z*.07,a+Y*len+Z*.19,.105,ivory,9,.94);
   }
 }
 for(int j:{-1,1}){
  V nose=muzzle(0,.851,j==1?.93:PI-.93)+V(.04*j,-.26,0);
  oval(nose,{.86,.39,.88},M(0x235255,54),24);
  oval(nose+V(j*.19,.27,-.17),{.45,.126,.48},M(0x17161a),20);
  for(int l=0;l<13;l++)for(int k=0;k<8;k++){
   float a=.17*k-.61;
   float f=.49+.032*l+.016*(k%2);
   V p=muzzle(0,f,j==1?a:PI-a);
   V q=p+V(j*.046,a*.071,.12),b=p+Z*.36+Y*.04;
   M shade=M(0x386368,54).scale(.66+.58*hash2(k,l));
   tri(p-Y*.139,q,b,shade.scale(.77));tri(p+Y*.139,b,q,shade);
  }
  V eyeSide(j*3.91,.46,-4.37);
  oval(eyeSide,{.62,.78,1.19},M(0x122328),30);
  oval(eyeSide+X*j*.31,{.53,.56,.87},M(0x9d490d,54),32);
  oval(eyeSide+X*j*.54-Z*.13,{.38,.426,.59},M(0xd48d35,54),24);
  oval(eyeSide+X*j*.91-Z*.22,{.079,.38,.16},M(0x120e09),20);
  oval(eyeSide+V(j*.971,.17,-.31),V(.071),glow({1.9,1.86,1.61}),10);
  for(int i:{-1,1}){
   V base=eyeSide+V(j*.26,-.13,-1.43);
   lockOfHair(base,eyeSide+V(.99*j,.61*i,-.55),eyeSide+V(.81*j,.74*i,1.1),eyeSide+V(j*.39,.63,2.35),
       i>0?.33:.19,M(i>0?0x264845:0x527668,53),22,.94);
  }
  // Small supraorbital plates recede into the brow.
  for(int i=0;i<19;i++){
   float f=i/18.f;
   V p=eyeSide+V(j*(.44+.23*sin(f*PI)),.64+.21*sin(f*PI),-1.27+2.54*f);
   oval(p,{.18,.13+.08*hash2(i,72),.145},M(i%5?0x385853:0x9f7942,54),9);
  }
  for(int i=0;i<10;i++){
   float m=hash2(i,j);
   V a=muzzle(0,.523+.039*i,j==1?-.76:PI+.76);
   float l=.25+.27*m+.64*pulse(7,.64,i);
   lockOfHair(a,a-Y*l*.53,a-Y*l+Z*.16,a-Y*l+Z*.42,.13+.077*m,ivory,10,.97);
  }
  // The mandible carries a darker lip, scalloped scales and a fringe at the chin.
  for(int i=0;i<31;i++){
   float f=.044+.028*i,df=.028;
   float fade=ease(.91,.72,f);
   auto chin=[&](float s,float a){return muzzle(1,s,j>0?a:PI-a);};
   V root=chin(f,.4);
   pipe(root,chin(f+df,.4),.078*fade,M(0x48312c),7,.078*ease(.91,.72,f+df),false);
   for(int k=0;k<5;k++){
    float a=.32-.257*k,s=f+.014*(k%2);
    V c=chin(s,a)+V(.072*j,.073*a,0)*fade;
    if(fade<.038)continue;
    V tint=mix(rgb(0x355650),rgb(0xaa9767),sat(.28-.39*sinf(a)+.33*N(f*7.912,(a<0?TAU+a:a)*1.324)));
    M tone=M(mix(tint,mix(rgb(0x254b49),rgb(0xb59b64),.091*k+.46*hash2(i,k)),fade),54);
    for(int m=0;m<8;m++){
     auto edge=[&](float phi){return chin(s+.020*cosf(phi)*fade,a+.178*sinf(phi)*fade);};
     tri(c,edge(m*TAU/8),edge((m+1)*TAU/8),tone.scale(.84+.22*cosf(m*TAU/8)));
    }
   }
   if(i<24){
    V b=chin(f,-.78);
    float length=.49+1.56*hash2(i,13);
    lockOfHair(b,b+V(.15*j,-.43,.44),b+V(.31*j,-length,1.32),
      b+V(.48*j,-length*.92,2.4+length),.126,M(i%3?0x567a6b:0xc49c55,55),11);
   }
  }
  // Tear-drop cheek scales and a dark line at the corner of the mouth.
  for(int i=0;i<15;i++)for(int k=0;k<9;k++){
   float s=.016+.024*i+.009*(k%2),theta=-.74+.14*k;
   if(s>.217&&theta>-.4)continue;
   V a=muzzle(0,s,j==1?theta:PI-theta);
   V h=V(j,theta*.7,0).unit(),b=a+h*.119;
   V end=b+Z*.42+Y*.13;
   M m=M(k%4?0x27696b:0x5b8b7c,54).scale(.62+.62*hash2(i,k));
   quad(a-Y*.22,a-Z*.18,a+Y*.22,b,m);
   tri(a-Y*.22,b,end,m.scale(.81));tri(a+Y*.22,b,end,m.scale(1.12));
  }
  // Separate clumps at the ear and cheek have different axes of growth.
  for(int i=0;i<185;i++){
   float w=hash2(i,84),h=hash2(i,15),s=hash2(i,241),wind=sin(.91*i+4*t);
   V p(j*(2.89+.76*w),-2.48+5.18*s,-3.08+2.91*h);
   V b=p+V(j*(1.86+w),2.05*(s-.57),.66+h);
   V e(j*(4.27+2.16*w),-2.3+7.94*s+1.53*wind,2+6.1*h+2.7*s+3.7*hash2(int(s*8),j)+2*wind);
   V mid=p+V(j*(4.76+1.45*h),5.6*(s-.57)+1.14*cos(int(s*8)*2+t)+.47*cos(i*8+t),3.6);
   M tone=M(i%7==0?0xd2a761:s>.53?0x246063:0x91b7a5,55).scale(.5+.82*w);
   V flick=V(j*(w-.5),wind*.75,hash2(i,j)-.5);
   lockOfHair(p,b+flick*.26,mid-flick*.65,e+flick,.051+.162*h,tone,18,.62);
   lockOfHair(p+Y*.08,b+Y*.16,mid+flick*.8,e+V(j*.33,wind,.66)-flick,.035,tone.scale(.91),17);
  }
  for(int i=0;i<64;i++){
   float f=hash2(i,8),g=hash2(i,42),w=sin(4*t+i*.3);
   V p(j*(1.72+1.38*f),1.14+1.32*g,-6.29+g);
   V end(j*(4.8+1.4*f),3.56+3.51*g+w,-.3+7.7*f);
   lockOfHair(p,p+V(j*2.04,.6+g,-.21),p+V(j*2.8,2.39+g,4),end,
              .123+.21*f,M(i%6?0xd79c4d:0x734121,55).scale(.66+.69*g),18);
  }
  V a(1.96*j,2.05,-2.8),b(3.81*j,6.81,-.85),c(4.52*j,6.84,7.3),e(5.32*j,12.11,10.8);
  M bone(0xb59460,53);
  lockOfHair(a,b,c,e,1.11,bone,42,1);
  for(float h:{.23f,.61f,.77f}){
   float f=1-h;
   V start=a*f*f*f+b*3*f*f*h+c*3*f*h*h+e*h*h*h;
   V end=start+V(j*(2.67-h*1.8),3.4+.68*sin(h*10),h*2.8-1.52);
   lockOfHair(start,start+V(j,.6,.1),end-Y*1.4-Z*.6,end,.53-h*.29,bone,21,1);
  }
  for(int k=0;k<49;k++){
   float v=hash2(k,5),r=hash2(k,29);
   V p=muzzle(1,.766-.44*v,j==1?-.64:PI+.64);
   float group=hash2(int(v*8),j+31),bend=sin(4*group+2.1*t);
   float wisp=hash2(k,319),sweep=1.15+5*group+2.8*r,drop=.83+2.9*group+1.29*wisp;
   V b=p+V(j*(.21+.77*r),-drop*(.32+.4*wisp),.19+.93*r);
   V mid=p+V(j*(.24+group+1.6*bend),-drop*(.58+.84*wisp),(.43+.31*r)*sweep);
   V tip=p+V(j*(.8+group+.5*bend),-drop*(.13+.84*r)+1.14*bend,sweep);
   M color=M(k%5?0xcbbd8d:0x7b6647,55).scale(.46+.51*r);
   mid=mid+V(j*.39*bend,-.84*sin(v*26+t*2),.46*r);
   tip=tip+V(.38*j*r,.49*cos(11*v+3*t),.55*bend);
   lockOfHair(p,b,mid,tip,.052+.11*v,color,18,.53);
   lockOfHair(p,b+Y*.12,mid-X*j*.14,tip+V(j*.18,.45*r,.78),.041,color.scale(1.41),16);
  }
  V mouth=muzzle(0,.79,j==1?-.236:PI+.236);
  float gust=sin(t*1.9+.64*j);
  V root=mouth+V(4.8*j,-1.16+.63*gust,4.1);
  V bow=V(12*j,1.3*cos(t+.42*j)-1.9,10.8);
  V end=V(9*j,4.7*sin(t+.86*j),22+2*gust);
  lockOfHair(mouth,root,bow,end,.096,M(0xb1915d,55),48,1);
 }
 F=prev;
}
void crane(V p,float h,float phase,V d){
 d=d.unit();V a=Y.cross(d).unit();
 Frame backup=place(p,a*h,d.cross(a)*h,d*h);
 M feather(0xe7e4d6,56),tip(0x292b32,56);
 oval(V(0),{.135,.153,.52},feather,12);
 curve(-Z*.31,{0,.22,-.61},{0,.06,-.84},{0,.12,-1.03},.058,feather,7,.67);
 oval({0,.127,-1.05},{.071,.085,.14},tip,12);oval({0,.184,-1.09},V(.059),vermilion,10);
 pipe({0,.12,-1.11},{0,.086,-1.46},.041,bronze,6,.002);
 for(int j:{-1,1}){
  pipe({j*.053,-.047,.36},{j*.074,-.18,1.16},.018,tip,4);
  auto node=[&](float u,float w){
   float beta=.61*sin(phase-.58*u)+.34*ease(.39,.91,u)*sin(phase-1.8);
   return V(j*(u*1.42*cos(beta)),1.46*u*sin(beta)+.19*sin(u*PI),
      -.23+.12*u+.67*powf(u,4)+w*(.63-.28*u));
  };
  for(int i=0;i<17;i++){
   float u=i/17.f,v=u+.061;
   quad(node(u,0),node(v,0),node(v,.94),node(u,.94),i>10?tip:feather);
   float reach=1.11+.41*ease(.56,.91,u)+.095*sin(11*i);
   V a=node(u,.33),b=node(v,.33),end=node(v+.069*u,reach);
   V mid=mix(a,end,.66)+Y*.021;
   M ink=(i>8?tip:feather).scale(.7+.36*hash2(i,89));
   quad(a,b,mid+(b-a)*.91,mid,ink);
   tri(mid,mid+(b-a)*.91,end,ink.scale(1.12));
  }
 }
 F=backup;
}
V craneAt(float t,int i){
  int flock=i/17;float s=t-(1.55+flock*3.98),j=i%17-8;
  float sign=flock%2?-1:1;
  V a=journey(1.55+flock*3.98);
  return a+V(sign*(s*14+j*2.9),9.2+(flock==2?4.2:0)+3*sin(i*3.71)+1.25*cos(s*.62),-14+abs(j)*2.41-6*s);
}
void beasts(float t){
 riverDragon(t);
 for(int i=0;i<102;i++){
  float sign=i/17%2?-1:1,j=i%17-8;
  V p=craneAt(t,i);
  crane(p,.46+.39*hash2(i,1),5*t+.61*j,V(-sign*14,0,6));
 }
 // Distant shoals follow separate thermal currents.
 for(int i=0;i<172;i++){
  float a=i*.74+t*.15,r=16+18*hash2(i,2);
  V p(i%2?95:-108,62+92*hash2(i,7),-310-248*hash2(i,9));
  crane(p+disk(a)*r,1.6,t*2.17+i,disk(a-PI*.5));
 }
}

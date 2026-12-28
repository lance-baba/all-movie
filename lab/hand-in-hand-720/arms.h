V body(bool girl){
 float closer=go(173,193);
 return girl?V(.318-.076*closer,-.096,.82+.012*closer):V(-.29+.046*closer,0,.80);
}
V shoulder(bool girl,int s){return body(girl)+V(s*(girl?.161:.185),1.427,.008);}
V elbowAt(bool girl,int s,V wrist,float lean=0){
 V a=shoulder(girl,s),axis=(wrist-a).unit();
 V rest(s*(.68f+lean),-.19,-.92);
 if((girl&&s==-1||!girl&&s==1)&&shot>=173)rest.x*=1.f-1.87f*go(173,185);
 V outward=(rest-axis*axis.dot(rest)).unit();
 float len=(wrist-a).len();
 V elbow=(a+wrist)*.5+outward*sqrtf(max(.0001f,(girl?.295f:.326f)*(girl?.295f:.326f)-len*len));
 return elbow;
}
void arm(bool girl,int s,V wrist,float lean=0){
 V a=shoulder(girl,s),axis=(wrist-a).unit(),elbow=elbowAt(girl,s,wrist,lean);
 V dir=(wrist-elbow).unit(),cuff=wrist-dir*.046;
 V guide=ortho(axis);M m=girl?knit:denim;
 form({a+Y*.055,a,a*.53+elbow*.47,elbow,elbow*.61+cuff*.39,cuff-dir*.04,cuff},
      {.027,.077,.066,.056,.058,.05,.038},m,guide,1,48,56,.0021);
 form({cuff-dir*.017,cuff,cuff+dir*.025},{.045,.043,.037},m.scale(.67),guide,1,24,9,.0008);
 for(int i=0;i<4;i++){
  V q=cuff+dir*(.004*i);
  pipe(q,q+dir*.0017,.042-i*.0013,m.scale(.86),24);
 }
}
// Continuous loft from the forearm through the wrist into the palm, all dimensions in metres.
void bridge(bool girl,int side,V w,vector<V> knots,vector<float> width,vector<float> thickness,V sense,M skin){
 V axis=(F.pt(w)-elbowAt(girl,side,F.pt(w))).unit();
 V dir(axis.dot(F.x),axis.dot(F.y),axis.dot(F.z));
 vector<V> path={w-dir*.050f,w-dir*.019f,w};
 path.insert(path.end(),knots.begin(),knots.end());
 width.insert(width.begin(),{.031f,.0275f,.0265f});
 thickness.insert(thickness.begin(),{.028f,.024f,.021f});
 int n=44,m=48;vector<V> edge(n),next(n);
 for(int i=0;i<=m;i++){
   float a=float(i)/m;
   V p=spline(path,a),d=(spline(path,a+.003f)-spline(path,a-.003f)).unit();
   V v=d.cross(sense).unit(),u=v.cross(d).unit();
   for(int j=0;j<n;j++){
     float theta=TAU*j/n;
     next[j]=p+u*(spline(width,a)*cosf(theta))+v*(spline(thickness,a)*sinf(theta));
   }
   for(int j=0;j<n;j++){
    int k=(j+1)%n;
    if(i)quad(edge[j],edge[k],next[k],next[j],skin);
    if(i==m)tri(p,next[j],next[k],skin);
   }
   edge.swap(next);
 }
}
void outfit(bool girl){
 M cloth=girl?knit:denim;
 V pos=body(girl);Frame f=place(pos);
 vector<float> w=girl?vector<float>{.176,.17,.145,.138,.155,.163,.173,.157,.067}:
     vector<float>{.179,.176,.168,.169,.183,.19,.196,.19,.07};
 auto pt=[&](float u,float v){
  float a=u*TAU,x=spline(w,v)*sin(a),z=(girl?.111:.126)*cos(a)+.014*cos(a)*gauss(v*7.f);
  z+=.009*sin(13*a+3*v)*(.42+.51*cos(v*22+4*a));
  return V(x,.822+v*.689,z);
 };
 grid(pt,cloth,82,42);
 grid([&](float u,float v){return pt(u,v*.093)*V(1.02,1,1.025);},cloth.scale(.72),80,5);
 pipe({0,1.43,.025},{0,1.612,.044},.062,flesh,36,.051);
 pipe({0,1.439,.024},{0,1.524,.032},.102,cloth.scale(.80),66,.080);
 if(girl) {
  for(int j=0;j<4;j++)ring({0,1.48f+.012f*j,.029f},X,Z,.090f-.003f*j,.00135,cloth.scale(.84),64);
 }
 ring({0,1.524,.032},X,Z,.080,.0022,cloth,52);
 if(!girl){
  for(int i=0;i<50;i++){
   V a=pt(0,i/50.f)+Z*.003,b=pt(0,(i+1)/50.f)+Z*.003;
   pipe(a,b,.0042,ink,8);
   pipe(a-X*.005,b-X*.005,.0016,0x6b9696,8);
  }
  V p=pt(0,.879)+Z*.005;
  ring(p,X,Y,.008,.0022,brass);pipe(p+Y*.006,p-Y*.018,.004,brass,12);
  for(int s:{-1,1}){
   pipe({s*.11,1.10,.109},{s*.068,.95,.125},.006,ink,12);
   pipe({s*.112,1.10,.113},{s*.071,.95,.129},.002,0x627d7c,8);
  }
 }else{
  form({{-.124,1.48,-.02},{-.136,1.465,.08},{-.088,1.378,.121},{.016,1.211,.129},{.016,1.106,.149}},
       {.014,.014,.014,.014,.017},cork,X,.27,16,32);
 }
 for(int s:{-1,1}){
  float foot=girl?.096:0;
  form({{s*.078,.932,-.006},{s*.082,.787,-.002},{s*.101,.494,.014},{s*.11,.35,0},{s*.119,.078+foot,0}},
       {.079,.082,.066,.067,.052},girl?M(0x783e33,WOOL):ink,X,1.12,28,42,.0036);
  oval({s*.119,.053+foot,.036},{.056,.05,.128},ivory,30);
 }
 if(shot<36 || shot>=55&&shot<66 || shot>=131 || shot>=66&&shot<86)player(girl?2:0);
 F=f;
}
// Four different phalanx lengths, a rounded pad and an opposing thumb.
void nail(V p,V dir,V normal,float r,bool girl){
 V u=dir.unit(),v=(normal-u*normal.dot(u)).unit(),w=u.cross(v);
 auto save=place(p,u,v,w);
 M pink(girl?0xf4a698:0xe39178,SKIN);
 oval({},V(.0075f*r,.00185f*r,.0052f*r),pink,24);
 oval({.0038f*r,.00015f*r,0},V(.0031f*r,.00145f*r,.00465f*r),girl?M(0xffdcc3):M(0xffc3a1),22);
 F=save;
}
void segment(V base,V prox,V mid,V end,V tip,V axis,float r,M mat,bool nails,bool girl){
 form({base,prox,mid,end,tip},{1.075f*r,1.055f*r,.98f*r,.914f*r,.796f*r},mat,axis,.975,21,22);
 oval(tip,.807f*r,mat,20);
 if(nails){
  V dir=(tip-end).unit(),n=axis.cross(dir).unit();
  if(n.y<0)n=-n;
  nail(tip-dir*.003+n*(.0081f*(r/.01f)),dir,n,r/.01f,girl);
 }
}
V fist(V p,bool girl,int s,float release=0,float slender=0){
 float load=1-release;
 float sc=girl?.866:1;
 float rad=.014-.008f*slender;
 float tilt=slender?(.064+.068*bump(7,3))*(1-go(78,87)):0;
 auto save=place(p,V(s*cosf(tilt),sinf(tilt),0),V(-s*sinf(tilt),cosf(tilt),0),Z);
 V w(.012,.064+rad*.50,-.044);
 M m=handtone(girl);
 bridge(girl,girl?-1:s,w,{{.008,.049,-.030},{.003,.034,-.014},{0,rad+.0195f,.001},{0,rad+.014f,.009},{0,rad+.010f,.014}},
       {.035f*sc,.0415f*sc,.041f*sc,.038f*sc,.031f*sc},{.017,.017,.016,.012,.005},X,m);
 for(int i=0;i<4;i++){
  float x=(i-1.5f)*.0197*sc;
  float r=([&](){float l[]={.0104f,.0104f,.00988f,.00863f};return l[i];})()*sc;
  float knuckle= (i==3?.0052f:i==1?-.0019f:0.f);
  float ang=.14f*i-.115f;
  float k=sat(release*1.17-.06*i);
  float squeeze=slender*(.002f*bump(8,2.7)+.002f*bump(92+14*(s>0),3));
  float a=rad+r+.0015f;
  V root(x,.022f+knuckle,-.002);
  V q(x+.0006,rad+.010f+knuckle,.013f+.014f*k),
    e(x+.0012f,.001f+knuckle+.007*k,a+.026*k-squeeze),
    f(x-.0007f, -a*.87f+knuckle+.007*k,.010f+.049f*k),
    g(x-.002f, -a*(.88f-.13f*ang)+.005*k,-a*(.63f-.34f*ang)+.074f*k);
  oval(q+V(0,.003,-.003),V(r*1.04,r*1.21,r),m,22);
  segment(root,q,e,f,g,X,r,m,false,girl);
  for(int j:{-1,1}){
   V t=e+V(0,.0017*j,r*.953);
   stroke3(t+X*.004,t+Z*.00065-Y*.0006,t-X*.004,.00034,m.scale(.79),.00012,6);
  }
 }
 float b=rad+.018;
 V p0(-.016,.043,-.019),p1(-.035*sc,.028,-.010),
   p2(-.038*sc-.003*release,.014,.014),
   p3(-.030*sc-.007*release,.009,b+.001),
   p4(-.014*sc-.017*release,.005+.014*release,b+.002f);
 form({p0,p1,p2,p3,p4},{.0175f,.0155f,.0121f,.0109f,.009f},m,Y,.97,24,28);
 oval(p4,.0091,m,22);
 nail(p4-X*.004+Z*.0081,p4-p3,Z,1.03*sc,girl);
 V a=F.pt(w);F=save;return a;
}
// At contact his palm faces up. Her fingers cross his palm diagonally and
// descend around its near edge. His thumb closes last.
V palm(V p,bool girl,float curl,float slope,float reverse=1){
 bool pair=shot>=176&&(!girl||reverse<0);float land=pair?go(179,189):0;
 float gather=pair?go(188,196):0;
 float d=girl?-1:1;
 float roll=pair?.33f*land:0;
 float a=pair?(.65f*land):0;
 V across(cosf(a),0,-sinf(a)),side(sinf(a),0,cosf(a));
 V along=(across*cosf(slope)*d+Y*sinf(slope)),up=(Y*cosf(slope)-across*sinf(slope)*d)*reverse;
 auto turnHand=[&](V x){return V(x.x,x.y*cosf(roll)-x.z*sinf(roll),x.y*sinf(roll)+x.z*cosf(roll));};
 // His fingers turn away from camera, her fingers towards it.
 auto save=place(p,turnHand(along),turnHand(up),turnHand(side));
 float sc=girl?.903f:1;
 M m=handtone(girl);
 V w(-.063,.021f*reverse,-.025f);
 if(pair)w=mix(w,V(-.063f,.013f*reverse,girl?-.040f:-.046f),land);
 bridge(girl,girl?(p.x>.40f?1:-1):1,w,{{-.038,.004f*reverse,-.01},{-.017,.000f,0},{.011,0,0},{.028,.002f,0},{.038,.002f,0}},
      {.034f,.041f*sc,.0436f*sc,.040f*sc,.024f*sc},{.017f,.018f,.018f,.0145f,.008f},Z,m);
 for(int j=0;j<4;j++){
  float v=(j-1.5)*.0196*sc,r=(.0103f-.00036f*abs(j-1)-.0009f*(j==3))*sc;
  float l=(.078f-.005f*(j-1)*(j-1))*sc;
  float c=pair?gather:curl*.52f;
  float splay=(1.11f-c*.11f);
  V root(.023f,.002f,v*.89f),a(.039f,.005f,v),b(.026f+.43f*l,.005f+.005f*c,v*splay),
    e(.026f+.732f*l-.003f*c,.007f+.012f*c,v*(splay+.07f)),
    f(.026f+l-.009f*c,.009f+.021f*c,v*(splay+.145f));
  if(pair){
   a.y-=.0028f*land;b.y-=.005f*land;e.y-=.010*land;f.y-=.009f*land;
   e.z-=d*.004f*gather;f.z-=d*.008f*gather;
   f.y-=.002f*gather;
  }
  segment(root,a,b,e,f,Z,r,m,false,girl);
  V nailDir=(f-e).unit();V nn=nailDir.cross(Z).unit();
  nail(f-nailDir*.0038f+nn*(r*.797f),nailDir,nn,.89f*sc,girl);
  if(j==2){
   V axis=(b-a).unit();
   V vtx=axis.cross(Z).unit();
   ring(mix(a,b,.34f),Z,vtx,r*1.086f,.00158f,brass,42);
  }
 }
 float f=girl?-1:1;
 if(girl&&!pair)f=1;
 float clasp=girl?gather:go(189,196)*land;
 V b0(-.035,.004,.021*f),b1(-.017,.011,.039*f),
   b2(.003,.023,.050*f),b3(.023,.034,.054*f),b4(.04,.040,.047*f);
 if(pair){
   b2=mix(b2,V(.003,.027,.055*f),land);
   b3=mix(b3,V(.023,.050,.053*f),land);
   b4=mix(b4,V(.044,.064,.050*f),land);
   b3=mix(b3,V(.023,.051,.040*f),clasp);
   b4=mix(b4,V(.039,.061,.019*f),clasp);
 }
 form({b0,b1,b2,b3,b4},{.017,.016,.012,.011,.009},m,Y,.95,22,27);
 oval(b4,.009,m,22);
 nail(b4+V(-.005,.0068,.0045*f),b4-b3,V(0,1,.68*f),sc,girl);
 auto world=F.pt(w);F=save;return world;
}

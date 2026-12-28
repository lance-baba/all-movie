V body(bool girl){
 float closer=go(173,193);
 return girl?V(.318-.076*closer,-.096,.82+.012*closer):V(-.29+.046*closer,0,.80);
}
V shoulder(bool girl,int s){return body(girl)+V(s*(girl?.161:.185),1.427,.008);}
void arm(bool girl,int s,V wrist,float lean=0){
 V a=shoulder(girl,s),axis=(wrist-a).unit();
 V rest(s*(.68f+lean),-.19,-.92);
 if((girl&&s==-1||!girl&&s==1)&&shot>=173)rest.x*=1.f-1.87f*go(173,185);
 V outward=(rest-axis*axis.dot(rest)).unit();
 float len=(wrist-a).len();
 V elbow=(a+wrist)*.5+outward*sqrtf(max(.0001f,(girl?.295f:.326f)*(girl?.295f:.326f)-len*len));
 V dir=(wrist-elbow).unit(),cuff=wrist-dir*.035;
 V guide=ortho(axis);M m=girl?knit:denim;
 form({a+Y*.055,a,a*.53+elbow*.47,elbow,elbow*.61+cuff*.39,cuff-dir*.04,cuff},
      {.027,.077,.066,.056,.058,.05,.038},m,guide,1,48,56,.0021);
 form({cuff-dir*.017,cuff,cuff+dir*.025},{.045,.043,.037},m.scale(.67),guide,1,24,9,.0008);
 for(int i=0;i<4;i++){
  V q=cuff+dir*(.004*i);
  pipe(q,q+dir*.0017,.042-i*.0013,m.scale(.86),24);
 }
 pipe(cuff,wrist,.031,handtone(girl),20,.026);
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
// Grip axis in X. The four knuckles articulate toward a horizontal bar.
// The thumb opposes at the side. Return the wrist pivot for the two-link arm.
V fist(V p,bool girl,int s,float release=0,float slender=0){
 auto save=place(p,X*s,Y,Z);
 float sc=girl?.785:.963;
 V w(.024,.065,-.044);
 M m=handtone(girl);
 form({w,{.017,.049,-.028},{.003,.032,-.006},{0,.024,.012}},
   {.025f,.032f*sc,.044f*sc,.042f*sc},m,X,.56,24,20);
 for(int i=0;i<4;i++){
  float a=(i-1.5)*.020*sc;
  float r=(.0101-.00048*abs(i-1))*sc;
  float h=.004*abs(i-1);
  float z=.024-.009*slender;
  V b(a,.025,.009),c(a,.012,z+.032*release),
    d(a,-.013+h,z*.88+.053*release),e(a,-.024+h+.009*slender,-.004+.062*release),
    g(a,-.01+h+.007*slender,-z*.8+.066*release);
  form({b,c,d,e,g},{r*1.12f,r*1.042f,r,.96f*r,.74f*r},m,X,.985,14,19);
  oval(g,r*.76,m,14);
  pipe(c+V(-r*.53,-.004,r*.88),c+V(r*.53,-.004,r*.88),.00047,m.scale(.75),6);
 }
 form({{-.023,.041,-.02},{-.039,.023,-.012},{-.043,.011,.008},{-.038,.003,.025},{-.023,.002,.032}},
      {.0155,.014,.012,.011,.0085},m,Y,1,16,18);
 oval({-.025,.003,.04},{.007,.005,.0016},0xffd1b1,16);
 F=save;return p+V(w.x*s,w.y,w.z);
}
// Palm lies along X, with the thumb on the far side of the offered hand.
V palm(V p,bool girl,float curl,float slope,float reverse=1){
 float d=girl?-1:1;
 V along(d*cosf(slope),sinf(slope),0),up(-d*sinf(slope)*reverse,cosf(slope)*reverse,0);
 auto save=place(p,along,up,Z);
 float sc=girl?.908:1;
 M m=handtone(girl);
 V w(-.069,.021*reverse,-.018);
 form({w,{-.040,.01*reverse,-.009},{-.006,0,0},{.021,.002,0},{.035,.004,0}},
      {.025,.034,.043f*sc,.043f*sc,.032},m,Z,.463,26,22);
 for(int j=0;j<4;j++){
  float a=(j-1.5)*.02*sc,r=.0098-.00053*abs(j-1);
  curl=clamp(curl,0.f,.15f);
  float l=(.081-.004*(j-1)*(j-1))*sc;
  V base(.024,.004,a),mid(.024+.42*l,.004+.012*curl,a*1.08),
    end(.024+.72*l-.012*curl,.007+.031*curl,a*1.12),
    tip(.024+l-.039*curl,.01+.044*curl,a*1.14);
  form({base,mid,end,tip},{r*1.14f,r,.92f*r,r*.78f},m,Z,1,16,16);
  oval(tip,r*.78,m,14);
  if(girl)oval(tip+V(-.003,-.007,.001),{.006,.0014,.005},0xffc2b4,14);
  if(j==2)ring(mix(base,mid,.46f),Y,Z,r*1.08,.0017,brass,30);
 }
 float f=girl?-1:1;
 form({{-.036,.004,.021*f},{-.015,.011,.039*f},{.007,.024,.047*f},{.022,.044,.047*f},{.040,.054,.035*f}},
      {.018,.016,.012,.011,.009},m,Y,.9,16,19);
 oval({.040,.054,.035*f},.0089,m,16);
 auto world=F.pt(w);F=save;return world;
}

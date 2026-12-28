namespace suv {
float lowerZ(float y){return -.80f*smooth(sat((y-1.10f)/.6f));}
float back(float y){return .368-.143f*max(0.f,y-.75f)-.5f*max(0.f,y-1.136f);}
float front(float y){return -3.58+.224f*smooth(sat((y-.72f)*3.7f))+.62*smooth(sat((y-.895f)*5.6f))+1.055*max(0.f,y-1.078f);}
V flank(float s,float y,float z,float out=0){return {s*(halfX(y,z)+out),y,z};}
V corner(float s,float y,float f,float offset=0){
 float q=PI*.5*f,zw=zface(w(y),y);
 return {s*(w(y)+(halfX(y,back(y))-w(y))*cosf(q)+offset*cosf(q)),y,
 back(y)+(zw-back(y))*sinf(q)+offset*sinf(q)};
}
void trim(int s){
 for(float z0:{-.119f,-2.901f}){
  rim(s,z0);
  auto at=[&](float f,float r,float out){
    float y=.35+r*sinf(f*PI),z=z0+r*cosf(f*PI);return flank(s,y,z,out);};
  grid([&](float f,float t){return at(f,.379+.061*t,.008+.009*sin(t*PI));},plastic,156,9);
  grid([&](float f,float t){return at(f,.38,.01-.265*t);},black,112,3);
  grid([&](float f,float t){V p=at(f,.439,.007-t*.011);return p;},edge,128,1);
  trace([&](float f){return at(f,.388,.015);},.004,edge,96);
  for(float dir:{-1.f,1.f}){
   grid([&](float f,float t){return flank(s,.229+.122*f,z0+dir*(.379+.061*t),.012);},plastic,8,8);
   box({s*.794,.289,z0+dir*.397},{.29,.122,.032},black);
  }
  pipe({s*.656,.353,z0},{s*.68,.353,z0},.342,black,96);
 }
 {
  for(auto p:vector<pair<float,float>>{{-3.58,-3.28},{-2.521,-.498},{.26,.369}}){
   grid([&](float u,float v){return flank(s,.206+.146*v,mix(p.first,p.second,u),.003+.009*sin(v*PI));},plastic,40,9);
  }
 }
 trace([&](float u){return flank(s,.26,-2.44+1.85*u,.016);},.014,silver,90);
 for(int j=0;j<3;j++){
  float z=j==0?-2.477:j==1?-1.518:-.373;
  auto seam=[&](float t){float y=j==2?.74+t*.38:.338+t*.764;
    return flank(s,y,z+(j==2?.093*(y-1.12):.027*sin(t*4)),.002);};
  trace(seam,.0044,black,56);
 }
 for(float z:{-1.68f,-.551f}){
   V p=flank(s,.996,z,.013);
   oval(p,{.024,.034,.113},plastic,32);soft(p+X*(.024*s),{.027,.033,.185},.013,body);
   soft(p+X*(.039*s)+Y*.003,{.003,.008,.127},.001,silver);
 }
 // Blade on the quarter panel, front marker, shoulder crease and fuel flap
 for(int j=0;j<5;j++){
  float h[]={1.022,1.038,1.093,1.119,1.167,1.188};
  M m[]={onyx,crimson,onyx,crimson,onyx};
  grid([&](float u,float v){
    float y=mix(1.116f+.01f*v,mix(h[j],h[j+1],v),u);
    return flank(s,y,mix(.045f,back(y),u),.011);},m[j],42,8);
 }
 for(float h:{1.06f,1.14f}) trace([&](float u){float y=mix(1.121f,h,u);return flank(s,y,mix(.045f,back(y),u),.016);},.0065,red,48);
  grid([&](float u,float v){float y=.807+.027*u+.085*v*(1-.81*u);return flank(s,y,front(y)+.401*u,.011);},onyx,42,12);
 trace([&](float u){float y=.867-.013*u;return flank(s,y,front(y)+.32*u,.016);},.009,iv,32);
 trace([&](float u){float y=.336+.015*u;return flank(s,y,-2.46+1.92*u,.009);},.009,onyx,72);
 if(s==-1)trace([&](float u){float y=.896+.074*powr(sin(TAU*u),.43);float z=-.019+.098*powr(cos(TAU*u),.43);return flank(s,y,z,.002);},.0029,edge,120);
 // Beltline, bright window surround, B and C pillars
 auto pane=[&](float a,float b,float f,float v,float off){
  float z=mix(a,b,f);
  float y=mix(1.096f+.038f*curve((z+1.974f)/2.f),1.543f+.035f*sinf((z+2.624)*1.25),v);
  float k=smooth(sat((-z-1.77f)/.849f));
  z+=.561f*k*v-.091*v*smooth(sat((z+.445f)*2.06f));
  return flank(s,y,z,off);
 };
 for(auto tuple:vector<pair<float,float>>{{-2.596,-1.571},{-1.483,-.451},{-.395,.148}}){
  float a=tuple.first,b=tuple.second;
  grid([&](float u,float v){return pane(a,b,u,v,.0053);},tint,58,21);
  for(float h:{0.f,1.f}){
   trace([&](float t){return pane(a,b,t,h,.008);},.012,onyx,62);
   trace([&](float t){return pane(a,b,h,t,.008);},.012,onyx,42);
   trace([&](float t){return pane(a,b,t,h,.019);},.0057,silver,62);
  }
 }
 for(auto pair:vector<pair<float,float>>{{-1.571,-1.483},{-.451,-.395}})
   grid([&](float t,float v){return pane(pair.first,pair.second,t,v,.008);},onyx,7,22);
 grid([&](float u,float v){
  float y=1.087+.063*v,z=mix(-2.62f,back(y),u);return flank(s,y,z,.002f);},body,132,8);
 grid([&](float u,float v){
  auto a=pane(-2.596,-1.571,0,v,.003);return flank(s,a.y,mix(front(a.y),a.z,u));},body,18,48);
 grid([&](float u,float v){
  auto a=pane(-.395,.148,1,v,.003);return flank(s,a.y,mix(a.z,back(a.y),u));},body,24,48);
 grid([&](float u,float v){
  float y=1.543+.095f*v;
  return flank(s,y,mix(front(y),back(y),u));},body,92,20);
 for(float dz:{-1.831f,-.063f})soft({s*.685,1.695,dz},{.079,.062,.273},.027,onyx);
 form({{s*.687,1.685,-1.97},{s*.687,1.74,-1.806},{s*.687,1.754,-1.13},{s*.687,1.74,-.076},{s*.687,1.674,.087}},{.017,.032,.034,.03,.015},silver,X,.6,22,60);
 pipe({s*.902,1.117,-2.404},{s*1.032,1.205,-2.347},.026,black,20);
 oval({s*1.038,1.218,-2.356},{.126,.069,.083},onyx,48);
 oval({s*1.044,1.235,-2.364},{.124,.059,.08},body,48);
 oval({s*1.045,1.211,-2.296},{.095,.047,.025},M(0x9db3b7,MIRROR),42);
}
void tailbase(){
 // The moulded sill projects beyond the hatch. Recessed lower diffuser.
 auto surf=[](float s,float y,float u,float add){
  float h=smooth(sat((y-.37f)*11));
  float z=.726+.08*h+.009*sin(y*59);
  if(y>.53)z-=.077*smooth(sat((y-.53)/.129));
  float q=u*PI*.5f;return V(s*halfX(y,back(y))*powf(max(0.f,sinf(q)),.575f),y,
    back(y)+(z-back(y))*powf(max(0.f,cosf(q)),.575f)+add);};
 for(int s:{-1,1}){
  auto segment=[&](float a,float b,M color){grid([&](float u,float v){return surf(s,mix(a,b,v),u,0);},color,128,24);};
  segment(.225,.416,plastic);segment(.416,.432,onyx);segment(.432,.668,body);
  grid([&](float u,float v){V a=surf(s,.668,u,0);return mix(a,V(a.x,.668,.291),v);},edge,96,1);
  for(float y:{.33f,.353f,.381f}){
    trace([&](float t){return surf(s,y,.455*t,.002);},.0045,onyx,46);
  }
  for(float t:{.129f,.492f}){
   V p=surf(s,.485,t,.003);
   V dir=(Y.cross(surf(s,.485,t-.001,0)-p+Z*.003)).unit()*s;
   pipe(p-dir*.004,p+dir*.007,.015,black,32);
   pipe(p+dir*.007,p+dir*.008,.0117,body,28);
  }
  for(int j=0;j<3;j++)trace([&](float t){return surf(s,.39f-.01*j,.507+.167*t,.006);},.006,j==1?red:crimson,36);
  trace([&](float t){return surf(s,.295,.447*t,.009);},.015,silver,60);
  for(int j=0;j<2;j++){
   float a=j?.656:.715,b=j?.715:1.637;
   grid([&](float u,float v){return corner(s,mix(a,b,v),u);},body,84,j?9:114);
  }
  grid([&](float u,float v){
    float y=.219+.188*u;
    return flank(s,y,back(y)-.048*v,.003);},plastic,42,6);
  // Optical blocks on the stationary quarter panels
  for(int j=0;j<5;j++){
    float a[]={.954,.97,1.025,1.051,1.099,1.12};
    M m[]={onyx,crimson,onyx,crimson,onyx};
    grid([&](float u,float v){float y=mix(a[j],a[j+1],v);return corner(s,y+(1-u)*.068,u,.009);},m[j],68,8);
  }
  for(float a:{.992f,1.072f})trace([&](float t){return corner(s,a+(1-t)*.068,t,.016);},.009,red,57);
  for(int j=1;j<=14;j++){
   float f=j/15.f;trace([&](float t){return corner(s,.976+(1-f)*.068+.036*t,f+.028*t,.014);},.0036,M(0xfb5942),5);
  }
 }
}
void shell(){
 box({0,.281,-1.49},{1.61,.201,4.32},black);
 box({0,.472,-1.525},{1.285,.353,4.285},black);
 for(int s:{-1,1}){
  // Side panel with true cut-outs over the wheels.
  grid([&](float u,float v){
   float z=mix(-3.58f,.369f,u),d=arch(z);
   float lo=d<.38?.35+sqrtf(.38*.38-d*d):.205;
   float y=mix(lo,1.103f,v);
   z=clamp(z,front(y),back(y));
   return flank(s,y,z);
  },body,512,106);
  trim(s);
 }
 grid([](float u,float v){
  float y=1.638+.052*sin(v*PI*.96)+.025*sinf(PI*u);
  float z=mix(front(1.638),back(1.638),v);
  return V(halfX(1.638,z)*(u*2-1),y,z);},body,80,84);
 soft({0,1.626,-.993},{1.448,.078,2.285},.035,lining);
 // Hood and raked windshield only need to play as far shapes from the rear.
 grid([](float u,float v){
  float y=.19+.901*v;float x=(2*u-1)*halfX(y,front(y));
  return V(x,y,front(y)-(.218+.27*smooth(sat((y-.727)*3.5)))*(1-powf(abs(2*u-1),7)));},body,96,64);
 grid([](float u,float v){float y=1.091+.547*v;return V((2*u-1)*halfX(y,front(y)),y,front(y)-.485*(1-curve(v))*(1-powf(abs(2*u-1),7)));},tint,80,56);
 tailbase();
}
}

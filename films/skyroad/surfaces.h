// Low relief and bevels on paving and stairs. Preserve seed of surrounding scenery.
void paving(V p,float w,float l,M mat){
 float b=.014;
 box(p-Y*.058,{w,.097,l},mat);
 for(int j:{-1,1}){
 V a=p+X*(w/2-b)*j+Z*(l/2-b),c=a-Z*(l-2*b);
 quad(a,c,c+X*j*b-Z*b-Y*.011,a+X*j*b+Z*b-Y*.011,mat);
 a=p+Z*(l/2-b)*j+X*(w/2-b);c=a-X*(w-2*b);
 quad(a,c,c+Z*j*b-X*b-Y*.011,a+Z*j*b+X*b-Y*.011,mat);}
 panel(p,X*(w-2*b),Z*(l-2*b),mat);}
void court(){
 auto saved=seed;
 for(int row=0;row<42;row++){
 float z=-258-.72-row*1.44;
 for(int i=-14;i<=14;i++){
 float x=(i+.5*(row%2))*2.15;
 paving({x,8+R(-.005,.004),z},2.14,1.427,M(0x888880,35).scale(R(.7,1.16)));
 }}
 for(int j:{-1,1}){
 for(int k=0;k<11;k++)for(int i=0;i<23;i++){
 V a(j*(4.9+2.6*i),8.43+k*.91,-317.34);
 box(a,{2.57,.881,2.92},M(0x827c71,CONCRETE).scale(R(.77,1.13)));}
 for(int i=0;i<34;i++){
 V a(j*3.74,8.21+.343*i,-306-1.18*i);
 box(a,{.74,.83,1.211},rock);
 box(a+Y*.43,{.85,.149,1.209},stone.scale(.62));
 if(i%3==0){
 box(a+Y*1.19,{.435,1.61,.435},stone.scale(.57));
 box(a+Y*1.96,{.59,.162,.59},rock);
 oval(a+Y*2.21,V(.237),stone.scale(.66),16);}
 if(i<33)beam(a+Y*1.54,a+Y*1.883-Z*1.18,.19,.22,stone.scale(.72));}
 for(int i=0;i<6;i++){
 V a(j*7.6,8,-267-7*i);
 for(int l=0;l<5;l++)box(a+Y*(l*.129),V(1.31-.122*l,.14,1.31-.122*l),rock);
 pipe(a+Y*.55,a+Y*1.8,.345,stone.scale(.46),8,.279);
 for(float v:{.71f,1.53f,1.76f,2.64f})pipe(a+Y*v,a+Y*(v+.12),.47,bronze,8);
 pipe(a+Y*1.88,a+Y*2.66,.345,glow({.72,.32,.104}),8);
 for(int k=0;k<8;k++){
 V u=a+disk(k*PI/4)*.35;pipe(u+Y*1.86,u+Y*2.71,.023,ebony,6);}
 roof(a+Y*2.77,.81,.54,6,false);oval(a+Y*3.43,V(.146),bronze);}
 for(int i=0;i<3300;i++){
 V p(j*R(.5,16),8.01,-R(264,309));
 if(abs(p.x)<4&&i%10)continue;
 V d=disk(R(0,TAU))*R(.035,.116),u=Y.cross(d)*.34;
 quad(p-d,p+u+Y*.007,p+d,p-u,M(i%3?0x853b1a:0x9e6326,LEAF));}}
 seed=saved;}
void doorstep(){
 auto saved=seed;
 for(int j:{-1,1}){
 for(float h:{.16f,.27f,2.06f})box({0,h,.1},{1.47,.084,.12},old);
 for(float h:{1.18f,1.98f,2.11f})box({j*1.56f,h,.13},{1.16,.079,.11},old);
 for(float h:{.51f,1.55f})box({j*.312f,h,.089},{.62,.113,.06},old);
 oval({j*.12f,.98,.106},{.039,.039,.016},band);
 for(int i=0;i<5;i++){
 V p(j*(.89+.276*i),.026,.374);
 box(p,{.267,.17,.54},rock.scale(.76));}
 }
 box({0,.084,.23},{1.7,.174,.61},stone.scale(.41));
 for(int k=0;k<3;k++){
 V p(1.16+.46*k,.115,.389);float r=R(.166,.232);
 auto ringPt=[&](float t,float a){return p+Y*t*r*2.36+disk(a)*r*(.67+.39*sin(PI*t)-.32*ease(.68,.9,t)+.23*ease(.91,.95,t));};
 for(int i=0;i<24;i++)for(int j=0;j<14;j++){
 float a=i*TAU/24,b=a+TAU/24,v=j/14.f,u=v+1/14.f;
 quad(ringPt(v,a),ringPt(v,b),ringPt(u,b),ringPt(u,a),M(k?0x5d3e2b:0x41312a,ROCK));}
 pipe(p+Y*r*2,p+Y*r*2.04,.43*r,ebony,24);}
 seed=saved;}
void trackDust(){
 auto saved=seed;
 for(int i=0;i<13700;i++){
 V a((i%2?1:-1)*R(.17,2.13),.003,-R(-4,101));
 if(abs(a.x)<.89&&i%5>1)continue;
 float w=R(.003,.019);
 if(i%4)oval(a,V(w,w*.36,w*.79),M(i%2?0x897458:0xa79876),8,.17);
 else{V u=disk(R(0,TAU));quad(a-u*w,a+Y.cross(u)*.005,a+u*w*4,a+Y*.009,M(0x997849));}
 }
 seed=saved;}

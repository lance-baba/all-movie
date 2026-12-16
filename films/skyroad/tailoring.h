// Pattern coordinates follow the cloth so the dye does not swim when the figure turns.
const M braid(0x292220,34),threadM(0xb0844f,33),band(0x302a26,33);
template<class Point,class Dye>
void weave(int around,int rows,Point pt,Dye dye){
 vector<V> last(around+1);
 for(int j=0;j<=rows;j++){
 float v=j/float(rows);V prev,old;
 for(int i=0;i<=around;i++){
 float u=i*TAU/around;V p=pt(u,v);
 if(i&&j)quad(old,last[i],p,prev,dye(u,v).scale(.9+.17*hash2(i,j)+.09*sin(u*13+v*2)));
 old=last[i];last[i]=prev=p;}}
}
void sleeve(V p,V elbow,V hand,int j,float open,M cloth,int grade){
 V a=(elbow-p).unit(),b=(hand-elbow).unit();
 V edge=a.cross(b);if(edge.len()<.01)edge=ortho(a);
 edge=edge.unit();
 weave(48,64,[&](float u,float v){
 V axis=mix(a,b,ease(.32,.68,v)).unit(),up=edge.cross(axis);
 V c=v<.5?mix(p,elbow,v*2):mix(elbow,hand,(v-.5)*1.78);
 float width=.079+.008*cos(v*6)+.008*pulse(.2,.16,v)-.031*ease(.73,1,v)+open*.078*ease(.57,.93,v);
 float r=width+.007*sin(9*u+3*v)+.003*sin(15*u-7*v)+.005*sinf(42*v+3*sin(2*u+v))*pulse(.53,.187,v);
 return c+(edge*cos(u)+up*sin(u))*r-Y*(.014+.066*open)*v;
 },[&](float u,float v){return v>.93?band:grade&&v>.91?threadM:cloth;});
 // Close the top of the sleeve with a sloped shoulder seam.
 weave(48,12,[&](float u,float v){
 V lift=-X*j*.082+Y*.062;
 float width=(.087+.008*pulse(.2,.16,0)+.007*sin(9*u)+.003*sin(15*u)+.005*sinf(3*sin(2*u))*pulse(.53,.187,0));
 return p+lift*v+(edge*cos(u)+edge.cross(a)*sin(u))*(width*sqrtf(sat(1-v*v)));
 },[&](float,float){return cloth;});
 oval(hand,V(.039,.05,.042),skin,16);
 for(int i=0;i<4;i++){
 V o=hand+V(j*.006,-.012,(i-1.5)*.017);
 curve(o,o+b*.047,o+b*.062-X*j*.017,o+b*.057-X*j*.041,.011,skin,7,.66);}
 oval(hand-X*j*.029-Z*.017,{.019,.034,.022},skin,12);
}
void tailor(V waist,V sh,V head,float run,float spread,int grade,float lean,float phase){
 M cloth(grade==2?0xdfd6bf:grade?0x73908b:0x677378,33),trim(grade?0x233638:0x373332,33),red(0x852c21,33);
 float sway=.061*run*sin(phase);
 auto coat=[&](float a,float v){
 V o=mix(waist,sh,v);
 float r=.164+.051*ease(.04,.77,v)-.117*ease(.91,1.08,v);
 float f=(.009*sin(12*a+3*v)+.005*sin(21*a-6*v)+.009*sin(38*v+4*sin(a*2+v))*pulse(.24,.22,v))*(1-.56*v);
 return o+V((r+f)*cos(a),.04*v-.054*powf(abs(cos(a)),4)*v*v,(.113+.028*sin(v*PI)+f)*sin(a)-sway*v*cos(a));};
 weave(96,62,coat,[&](float a,float v){return v>.965?trim:cloth;});
 for(int j:{-1,1}){
 float a=PI*.5+j*.42;
 for(int i=0;i<36;i++){
 float v=i/36.f,b=v+1/36.f;
 pipe(coat(a,v),coat(a,b),.0024,trim,4,-1,false);}
 }
 weave(104,54,[&](float a,float v){
 float x=cos(a),z=sin(a),back=ease(-.68,.92,z);
 float f=(.013+.023*v)*sin(13*a+.67*sin(7*v-5*T)*v)+.009*sin(23*a-2*v);
 float r=.175+.095*v+f;
 float l=(grade?.685:.382)*(.73+.27*back)+.033*cos(a*3);
 return waist+V(r*x+v*v*(.059*sin(T*5+a)+.11*lean),-.014-l*v+v*v*(.05*sin(4*a+4*T)+.07*run),r*z+v*v*(.095+.39*spread+.115*run+.055*sin(5*T+a))+sway*v*x);
 },[&](float a,float v){return v>.952?trim:grade&&(v>.94||abs(a-1.57)<.04)?threadM:cloth;});
 weave(80,18,[&](float a,float v){
 float r=.188+.006*sin(v*16+sin(a*3)*2);
 return waist+V(cos(a)*r,v*.114-.045+.018*cos(a),sin(a)*r*.802);
 },[&](float a,float v){return grade&&(v<.09||v>.94)?threadM:band;});
 for(int i=0;i<3;i++){
 V a=waist+V(-.124+i*.014,.034,.127);
 curve(a,a+Z*.11-Y*.12,a+X*.19+Z*.17-Y*.23,waist+V(.113,.038,.12),.004,grade?threadM:hideM,22,.97);}
 for(int i=0;i<6;i++)pipe(sh+Y*(.025+i*.012),sh+Y*(.055+i*.012),.111+.012*sin(i*.91),red.scale(.62+i*.08),32);
 for(int j:{-1,1}){
 auto scarf=[&](float v,float w){
 float h=v*9-5*T+j;
 return sh+V(-.068-v*(j*.131+.27*lean+.147)+v*.105*sin(h)+.026*w*cos(h),.063+v*(.080*sin(h+1.4)-.14-.105*run)+.034*w+.008*cos(5*w+h),.118+v*(.77+.19*j+.21*spread)+.03*w*sin(h));};
 for(int i=0;i<44;i++)for(int k=0;k<9;k++){
 float v=i/44.f,b=v+1/44.f,w=k/4.5f-1,u=w+1/4.5f;
 quad(scarf(v,w),scarf(v,u),scarf(b,u),scarf(b,w),red.scale(k==0?2:1.3));}}
 // The head is primarily seen in profile during the leap.
 // Continuous jaw, cheeks, brow, nose and lips on one surface.
 auto face=[&](float a,float v){
 float y=.242*v-.124;
 float jaw=.72+.28*ease(-.113,-.028,y);
 float x=.093*cos(a)*jaw*sqrtf(sat(1-powf(abs(2*v-1),4)));
 float depth=.095*sqrtf(sat(1-powf(abs(2*v-1),3)));
 float z=depth*sin(a)-.018-.022*ease(-.038,-.12,y);
 if(sin(a)<0){
 float u=abs(x);
 z+=.005*pulse(.035,.021,u)*pulse(.006,.012,y)
 -.006*pulse(.036,.025,u)*pulse(.024,.012,y)
 -.008*pulse(.042,.026,u)*pulse(-.023,.023,y)
 -.013*pulse(0,.013,u)*pulse(-.005,.034,y)
 -.01*pulse(0,.014,u)*pulse(-.023,.009,y)
 -.006*pulse(0,.025,u)*pulse(-.056,.01,y)
 -.009*pulse(0,.023,u)*pulse(-.096,.017,y);
 }
 return head+V(x,y,z);};
 weave(144,86,face,[&](float a,float v){return skin;});
 for(int j:{-1,1}){
 V eyeCorner=head+V(j*.036,.007,-.099);
 oval(eyeCorner,{.014,.003,.004},braid,16);
 V brow=eyeCorner+Y*.014-Z*.011;
 curve(brow-X*j*.018,brow+Y*.003,brow+X*j*.019+Y*.012,brow+X*j*.038+Z*.035,.0037,braid,9,.36);
 oval(head+X*j*.092-Y*.012-Z*.026,{.013,.026,.017},skin,14);}
 curve(head-X*.021-Z*.113-Y*.055,head-Z*.125-Y*.054,head-Z*.125-Y*.054,head+X*.021-Z*.113-Y*.055,.002,M(0x7f4133),9,.58);
 V cap=head+V(0,.038,.032);
 oval(cap,{.107,.122,.111},braid,38);
 for(int j:{-1,1})for(int i=0;i<14;i++){
 float u=i/14.f;
 V start=cap+V(.071*j,.066,-.063);
 curve(start,start+V(j*.041,-.067,-.047),head+V(.104*j,-.13,-.086+u*.055),head+V(j*(.101+.028*u),-.177-.09*u,.049+.14*run+.021*sin(T*6+u)),.0032,braid,15);}
 V tie=cap+V(0,.086,.09);
 for(int i=0;i<145;i++){
 float a=i*2.4;V d=disk(a);
 V o=cap+V(.105*d.x,-.041-.059*d.z,.109*d.z);
 curve(o,o+d*.024+Y*.092,cap+d*.069+Y*.151,tie+d*.035,.005,braid.scale(.56+hash2(i,1)),9,.71);}
 oval(tie+Y*.04,{.052,.067,.051},braid,26);
 for(int i=0;i<5;i++)pipe(tie+Y*.009*i,tie+Y*(.009*i+.009),.058,i==2?threadM:grade?bronze:red,24);
 if(grade)pipe(tie-X*.127+Y*.035,tie+X*.122+Y*.068,.005,gold,10);
 for(int i=0;i<160;i++){
 float f=hash2(i,31),x=.029*sin(2.4*i),h=.028*cos(i*2.4);
 V o=tie+V(x,.018+h,.015);
 V end=V(x*(i%5?1.64:3.86)+.074*sin(T*4+f*1.3)+.16*lean,-.42-.17*f+.061*sin(T*4.7+f)+h,.223+.11*run+.19*spread+.178*f);
 curve(o,o+V(x,.042,.136),tie+end*.69+V(.03*sin(5*T),.12,.061),tie+end,i%5?.0041:.0011,braid.scale(.48+1.53*hash2(i,17)),19,.046);}
}

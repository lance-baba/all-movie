// Actors use the series' metre scale. Each grip is relative to its moving object.
M jumper(int i){return i==0?knit:i==1?cinnamon:golden;}
Frame chest[3];V sh[3][2];bool used[3][2];
float height(int i){return i==0?1.f:i==1?.965f:.954f;}
V faceCenter(int i){return chest[i].pt({0,1.59,.05});}
void legs(int i,float stride){
 auto a=actors[i];V fw=turn(a.turn),rt=Y.cross(fw);float h=height(i);
 for(int s:{-1,1}){
  V hip=a.p+rt*(.084*s)+Y*(.888*h);
  V foot=a.p+rt*(.116*s)+Y*(lobby?.086:.102)+fw*.015;
  float step=0;
  if(cue("Sold")){
   float start=s>0?18.84f:19.48f;
   float q=S(start,start+.71),ext=s>0?S(20.17,20.99):0;
   step=sin(q*PI)+sin(ext*PI);
   V a0=V(.325,.103,-.475)+Y.cross(turn(-.31))*(.119*s);
   V a1=V(s>0?.624:.731,.103,s>0?-.322:.073);
   foot=mix(a0,a1,q)+V(.44,.0,.312)*ext+Y*.075*step;
  }else if(stride){
   float progress=s<0?S(51.74,52.52):S(52.19,53.14);
   float extra=s<0?S(52.89,53.54):S(53.1,53.78);
   step=sin(progress*PI)+sin(extra*PI);
   foot.z=stride+.53f*progress+.33f*extra+(s>0?-.048:.04);
   foot.y+=.079f*step;
  }
  V d=(foot-hip).unit(),pole=(fw-d*fw.dot(d)).unit();
  float l=.402*h;
  V knee=(hip+foot)*.5+pole*sqrtf(max(.001f,l*l-.25f*(foot-hip).dot(foot-hip)));
  form({hip+Y*.046,hip,mix(hip,knee,.56),knee,mix(knee,foot,.39),foot},{.091,.103,.085,.073,.068,.052},M(i==1?0x633b39:0x29364a,WOOL),rt,.93,18,22,.002);
  auto b=pose(foot,a.turn+.12*s,.11*step);
  oval({0,-.026,.037},{.066,.054,.133},i?ivory:dark,22);
  oval({0,-.066,.041},{.069,.019,.135},M(0xe0cbb3),22);
  for(int k=0;k<3;k++)pipe({-.037,.015-k*.006,.046+k*.014},{.036,.015-k*.006,.046+k*.014},.003,i?cinnamon:ivory);
  F=b;
 }
}
void actor(int id,V at,float yaw,float gaze,float pitch,float smile,float lean=0,float roll=0,float base=0){
 role=id;
 used[id][0]=used[id][1]=false;
 float speak=syllable[id];
 float sw=.007*pulse(3.8,id*2.3);
 float h=height(id);
 V p=at+Y*(.003*sin(t*3+id)+.004*speak);
 auto &a=actors[id];a={p,yaw,gaze,pitch,lean+.014f*speak,roll+sw,smile};
 M cloth=jumper(id);
 legs(id,base);
 Frame prev=pose(p+Y*(.954*h),a.turn,a.lean,a.roll);
 place(-Y*(.954*h),X*h,Y*h,Z*h);
 chest[id]=F;
 form({Y*1.41,Y*1.462,Y*1.51,Y*1.538+Z*.012,Y*1.604+Z*.022},{.09,.072,.052,.053,.061},flesh,X,.94,24,12);
 form({Y*.836,Y*.958,Y*1.11,Y*1.29,Y*1.378,Y*1.421,Y*1.453},{.213,.192,.167,.192,.211,.178,.083},cloth,X,.69,32,33,.004);
 form({Y*.826,Y*.835,Y*.856,Y*.86},{.204,.212,.214,.21},cloth.scale(.92),X,.70,32,9,.002);
 for(int k=0;k<5;k++)pipe(Y*(1.431+.013*k),Y*(1.448+.013*k),.087-k*.0011,id==0?band:id==1?ivory:dark,32);
 for(int j=0;j<3;j++)ring(Y*(1.448+.019*j),X,Z,.086-j*.0018,.00185,id?gilt:knit,38);
 if(id==2){
   for(int k=0;k<3;k++)oval({0,1.266-.085*k,.123-.004*k},.0105,walnut,12);
 }
 for(int s:{-1,1}){
  V joint(.172*s,1.375+.006*speak,.009);
  oval(joint,{.065,.064,.073},cloth,20);
  sh[id][(s+1)/2]=F.pt(joint);
 }
 player(id?2:0);F=prev;
}
enum Gesture {REST,FLAT,GRAB,PINCH,CUP,HOOK,PHONE,POINT,EDGE};
// Local frame in metres, finger curves in millimetres. The positive Y axis points into the palm.
void hand(int id,int side,V w,V f,V b,int mode,float weight=1){
 f=f.unit();b=(b-f*f.dot(b)).unit();V r=b.cross(f)*(-side);
 auto last=place(w,r*.001,b*.001,f*.001);
 form({Z*(-4),Z*14,Z*38,Z*57,Z*73,Z*83,Z*88},{21,28,36,40,38,29,12},flesh,X,.44,22,17);
 oval({-19,7,38},{19,14,30},flesh,18);
 for(int j=0;j<5;j++){
  float sz=j==0?10.9:j==4?7.65:8.94;
  float length=j==4?.745:j==3?.927:j==1?.946:1;
  V q[4];
  for(int k=0;k<4;k++){
    V a=relaxQ[j*4+k];
    float d=(j-2.48f)*(19.72f+.92f*k),l=j==4?68:j==3?73:j==1?75:78;
    const float z[]={0,36,60,76},y[]={1,6,19,33};
    V base=j?V(d,y[k]*length,l+z[k]*length):V(-12-10*k,10+7*k,13+22*k);
    base.x=mix(base.x,a.x,.105f);
    V target=base;
    if(mode==FLAT||mode==CUP||mode==PHONE||(mode==POINT&&j==1)){
     float bow=mode==FLAT?1:mode==PHONE?.32:2.1;
     const float depth[]={1,6,10,13};
     target=j?V(d,depth[k]*bow+.8*sin(t*3+j)*k/3,l+z[k]*length):V(-12-k*13,8+2*k,14+20*k);
     if(mode==PHONE){
       float dz[]={0,30,48,57}, curl[]={2,7,16,30};
       target=j?V(d*.87,curl[k]+k*(j-2)*.82,l+dz[k]*length-(j-1)*4):V(-12-9*k,8+10*k,18+18*k);
     }
    }
    if(mode==GRAB||mode==HOOK||(mode==POINT&&j>1)){
      const V thumb[]={{-12,9,16},{-31,25,37},{-30,53,57},{-16,57,79}};
      const float dy[]={1,10,38,59},dz[]={78,106,111,91};
      V goal=j?V((j-2.45f)*19,dy[k]-(j==4?k*1.8:0),dz[k]-(1-length)*39):thumb[k];
      target=mix(goal,gripQ[4*j+k],.04f);
      if(mode==HOOK&&j)target.y*=.68;
    }
    if(mode==PINCH){
      const V thumb[]={{-12,9,20},{-25,36,53},{-28,38,92},{-28,24,130}};
      if(!j)target=thumb[k];
      if(j==1)target=V(-27,1+2*k,75+z[k]*.85);
    }
    if(mode==GRAB){
      // Cylindrical power grip, 16 mm radius. Stagger the knuckles around the bar.
      float curl=1-.065*abs(j-2);
      const float py[]={4,17,43,58},pz[]={77,104,107,87};
      const V thumb[]={{-13,9,12},{-33,25,32},{-41,48,56},{-32,58,80}};
      target=j?V((j-2.45)*19.1,py[k]+(j-2)*.55*k,pz[k]-(1-length)*27+(curl-1)*k*2):thumb[k];
    }
    if(mode==EDGE){
      const float py[]={0,8,29,48},pz[]={76,105,123,131};
      const V thumb[]={{-11,8,17},{-33,16,28},{-48,26,44},{-54,34,59}};
      target=j?V(d,py[k]*length,pz[k]-(1-length)*58):thumb[k];
    }
    q[k]=mix(base,target,weight);
  }
  V tip=(q[3]-q[2]).unit();
  V root=!j?V(-11,5,22):q[0]-Z*14;
  form({root,q[0],q[1],q[2],q[3],q[3]+tip*(sz*.52),q[3]+tip*(sz*.81)},{sz*1.27f,sz*1.1f,sz,sz*.89f,sz*.84f,sz*.63f,.6},flesh,X,1,12,16);
  if(j>0){
    V n=tip.cross(X).unit();
    auto restore=place(q[3]-tip*3-n*(sz*.81),X,n,tip);
    oval({},{4.85,1.2,5.45},M(0xf1b39a,SKIN),10);F=restore;
  }
 }
 F=last;
}
void reach(int id,int side,V w,V f,V b,int mode=REST,float weight=1,V override=V()){
 V shoulder=sh[id][(side+1)/2];used[id][(side+1)/2]=true;
 V rt=chest[id].x.unit(),fw=chest[id].z.unit();
 V dir=(w-shoulder).unit();float d=(w-shoulder).len();
 V pole=rt*(side*.65)-Y*1.07-fw*.56;
 if(override.len()>.01)pole=override;
 V normal=(pole-dir*dir.dot(pole)).unit();
 V elbow=(w+shoulder)*.5+normal*sqrtf(max(.00044f,.301f*.301f-.25f*d*d));
 V fore=(w-elbow).unit(),up=(elbow-shoulder).unit();
 M fabric=jumper(id);
 form({shoulder,mix(shoulder,elbow,.55),elbow-up*.04,elbow,elbow+fore*.046,mix(elbow,w,.54),w-fore*.024},{.066,.064,.056,.055,.053,.046,.037},fabric,Z,.96,20,26,.0022);
 pipe(w-fore*.079,w-fore*.016,.043,fabric.scale(.82),24,.034);
 for(int j=0;j<5;j++)pipe(w-fore*(.066-j*.009),w-fore*(.064-j*.009),.042-j*.0012,fabric.scale(.98),20);
 form({w-fore*.042,w-fore*.013,w,w+f.unit()*.018,w+f.unit()*.037},{.029,.026,.024,.026,.028},flesh,rt,.84,14,14);
 hand(id,side,w,f,b,mode,weight);
 if(getenv("RIG"))fprintf(stderr,"arm %d %d %d %d %.4f\n",frame,id,side,mode,d);
}
void idle(int i){
 for(int s:{-1,1})if(!used[i][(s+1)/2]){
  auto&c=chest[i];V x=c.x.unit(),z=c.z.unit();
  float gesture=syllable[i]*.022+.014*sin(3*t+s);
  V w=sh[i][(s+1)/2]+x*(.066*s)+z*(.103+gesture)-Y*(.555-.24*gesture);
  reach(i,s,w,(-Y+z*.23-x*(.098*s)).unit(),-x*s);
 }
}
void propGrip(int id,int side,V center,V finger=Z,V into=-Y){
 if(cue("Sold")||cue("Offer")||cue("Deal")||cue("Proud")||cue("Try")){
   float a=id==0?.03+.1*S(1.92,2.86):.16+.721*S(18.75,20.97);
   float tilt=id==0?.63+.24*S(1.85,2.64):.88+.32*S(18.32,19.47);
   finger=turn(a)*cosf(tilt)-Y*sinf(tilt);
   into=-Y*cosf(tilt)-turn(a)*sinf(tilt);
 }
 V w=center-finger*.081-into*.035;
 reach(id,side,w,finger,into,GRAB,.98);
}
void insert(int id,int side,V w,V f,V b,int g,V from,float weight=1){
 V dir=from.unit();M cloth=jumper(id);
 pipe(w+dir*.018,w+dir*.44,.035,cloth,28,.064);
 for(int j=0;j<5;j++)pipe(w+dir*(.022+j*.01),w+dir*(.024+j*.01),.037+j*.00057,cloth.scale(.77),24);
 form({w+dir*.05,w+dir*.012,w,w+f*.017,w+f*.035},{.03,.025,.025,.027,.03},flesh,X,.83,16,16);
 hand(id,side,w,f,b,g,weight);
}

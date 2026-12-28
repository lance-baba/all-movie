struct Goal {
 V center,local;
 float w=0,angle=0;
 const V* digits=relaxQ;
 int mode=0;
 void reach(float a,float b,V c,int m,float theta=0,float pad=.79){
    float u=span(a,b,pad);
    if(u<=w)return;
    center=c;angle=theta;w=u;mode=m;
    if(m==1){local={0,52,87};digits=gripQ;}
    if(m==2){local={-4,58,96};digits=lidQ;}
    if(m==3){local={-26,89,113};digits=pickQ;}
    if(m==4){local={-29,42,166};digits=relaxQ;}
 }
};
void arm(V sh,int side,int id,M fabric){
 float sign=id?1:-1,inner=(side==-sign);
 Goal goal;
 auto flask=[&](float a,float b,int j){goal.reach(a,b,jar(j)+Y*.061,1,-.23*sign);};
 auto top=[&](float a,float b,int j,float angle=0){goal.reach(a,b,cover(j),2,angle-.48*sign);};
 auto point=[&](float a,float b,V p,float pad=.66){goal.reach(a,b,p,4,-.55*sign,pad);};
 if(!id&&inner){
    flask(-2,1,1);flask(2.93,10.68,1);
    point(42,48,cover(1)+Y*.033);flask(79,80.84,1);flask(81,88.4,0);
    flask(98,111,0);flask(117.6,130.9,0);flask(172,179,0);flask(184,187,0);
    flask(204.9,212,0);flask(227,229.7,0);flask(235,242.35,0);flask(243,244.7,1);
    flask(286.6,301.65,0);flask(310,315.5,1);flask(319,325.2,1);flask(344,348.2,1);
    flask(351.8,355.1,1);
    flask(382.6,388,1);flask(395,398,1);point(415,418,jar(0)+V(-.044,.038,.007));flask(436.3,442,1);
    point(495.7,499.1,cover(1)+Y*.046);
 }
 if(!id&&!inner){
    top(99,110.3,0,.39*twist());point(121.6,125.05,cover(0)+Y*.023);
    top(127.1,133.6,0);top(172.65,177.7,0);top(184.44,186.8,0);
    point(235.1,236.75,cover(0)+Y*.024);
    point(380.42,381.12,pump()+V(.006,-.009,.04));
 }
 if(id&&inner){
    point(6.1,8.95,cover(2)+Y*.045);
    goal.reach(59.23,65.13,cover(1),2,-.4);
    point(83.55,87.5,jar(0)+V(.048,.084,.016));
    point(114.7,118.66,cover(0)+Y*.031);
    goal.reach(141.07,154.4,chipPoint(),3,-.21,.77);
    point(160,163,jar(0)+Y*.133);
    point(179.96,182.4,cover(0)+Y*.044);
    for(float a:{210.f,355.45f,367.85f,385.2f})point(a-.04,a+.15,pump()+Y*.049,.51);
    point(264.8,268.2,V(-.074,.331,.018));
    point(293.5,298.85,jar(0)+V(.06,.094,.016));
    point(311.77,312.36,cover(1)+Y*.026,.5);
    goal.reach(313.47,317.75,cover(1),2,-.57,.48);
    goal.reach(344.65,347.9,cover(1),2,-.57);
    point(421.6,422.8,cover(1)+Y*.037);flask(422.99,427.5,2);
    point(504.1,506.1,cover(2)+Y*.043);
 }
 if(id&&!inner){
    for(auto x: {V(191.84,206.57,0),V(226.85,232.6,0),V(349,353.49,0),V(368.8,384.25,0),V(395.86,401.2,0)})
       goal.reach(x.x,x.y,pump()+Y*.008,2,-.47);
 }
 float w=goal.w;
 float wave=span(259.3,282.7,1.26)+span(288,299.5,.92)+span(529,538,.98);
 float crumb=!id&&inner?wave:0;
 float shrug=sat(.8*checkPartner()+.38*syllable[id])*(.32+.68*inner);
 float gesture=(.5+.5*pulse(4.58+.62*id,side*2.4))*shrug*(.4+syllable[id]);
 V homePose=V(sign*(inner?.24:.49)+.022*pulse(3.29,id+side),.094+.006*pulse(5.45,side),-.143+.014*pulse(4.9,id+side));
 homePose=homePose+V(-.053*sign,.225,-.053)*gesture;
 homePose=mix(homePose,V(-.118,.364,-.036)+V(.019*pulse(3.9,1),.027*pulse(2.5,0),0),sat(crumb));
 V forward=V(-sign*(inner?.23:.42),-.146+.57*gesture+.57*crumb,1).unit();
 V across=V(side,.18,side*(-forward.x/forward.z)).unit();
 V palm=forward.cross(across)*(-side);
 V gotZ=forward,gotY=palm,gotX=across;
 if(w>0){
   gotZ=V(-sign*cos(goal.angle),0,-sin(goal.angle)*sign).unit();
   if(goal.mode==1){
      gotZ=V(-sign*.965f,0,.26).unit();
      gotX=-Y;gotY=gotZ.cross(gotX)*(-side);
   }else{
      if(goal.mode==3){gotZ=V(-.81,.24,.53).unit();gotY=V(-.28,-.86,.35);}
      else {gotZ=V(-sign*.802,goal.mode==4?-.38:0,.599).unit();gotY=-Y;}
      gotX=gotY.cross(gotZ).unit()*(-side);
      gotY=gotZ.cross(gotX)*(-side);
      float phi=goal.mode==2?goal.angle+sign*.48:0;
      if(phi!=0){
        V f=gotZ;gotZ=f*cos(phi)+gotX*sin(phi);gotX=gotX*cos(phi)-f*sin(phi);
      }
   }
 }
 auto fw=[&](V a){return gotX*a.x+gotY*a.y+gotZ*a.z;};
 if(w>0 && id && !inner && goal.mode==2){
    float q=-1.04*hold(370.4,371.65,381,382.55);
    auto xrot=[&](V v){return V(v.x,v.y*cos(q)-v.z*sin(q),v.y*sin(q)+v.z*cos(q));};
    gotZ=xrot(gotZ);gotX=xrot(gotX);gotY=xrot(gotY);
 }
 V wrist=origin+mix(homePose,goal.center-fw(goal.local)*.001,w)+Y*(.087*4*w*(1-w));
 V f=mix(forward,gotZ,w).unit();
 V b=mix(palm,gotY,w);b=(b-f*f.dot(b)).unit();V r=b.cross(f)*(-side);
 V dir=(wrist-sh).unit();float d=(wrist-sh).len();
 V pole=V(side*.5,-1,-.58);V normal=(pole-dir*dir.dot(pole)).unit();
 float bend=sqrtf(max(.0007f,.307f*.307f-.25f*d*d));
 V elbow=(wrist+sh)*.5+normal*bend;
 elbow.y=max(elbow.y,.986f);
 V fore=(wrist-elbow).unit(),up=(elbow-sh).unit();
 form({sh,mix(sh,elbow,.55),elbow-up*.04,elbow,elbow+fore*.046,mix(elbow,wrist,.54),wrist-fore*.023},
  {.066,.064,.056,.055,.053,.046,.037},fabric,Z,.96,16,20,.0023);
 pipe(wrist-fore*.064,wrist-fore*.016,.041,fabric.scale(.84),20,.034);
 for(int n=0;n<4;n++)pipe(wrist-fore*(.057-n*.009),wrist-fore*(.055-n*.009),.041-n*.0012,fabric.scale(.94),18);
 form({wrist-fore*.042,wrist-fore*.013,wrist,wrist+f*.018,wrist+f*.037},{.029,.026,.025,.028,.029},flesh,r,.71,12,10);
 if(!id&&inner){
    V c=wrist-fore*.051+(Z-fore*fore.z).unit()*.041;
    oval(c,V(.011,.008,.008),meat,10);oval(c+X*.006,V(.005,.005,.005),redSkin,10);
    oval(c-X*.011+Y*.008,V(.004,.004,.003),shadeGold,8);
 }
 auto last=place(wrist,r*.001,b*.001,f*.001);
 form({Z*(-3),Z*12,Z*35,Z*57,Z*72,Z*84},{23,28,35,40,39,27},flesh,X,.47,16,12);
 oval(V(-18,9,39),V(19,16,32),flesh,12);
 for(int j=0;j<5;j++){
   V q[4];float sz=j==0?11.3:j==4?8.1:9.5;
   for(int n=0;n<4;n++){
      int m=4*j+n;
      V rest=relaxQ[m];
      if(j){
        float length=(j==4?.72f:j==3?.91f:j==1?.94f:1.f);
        const float along[]={0,41,63,77},bend[]={0,7,19,31};
        rest=relaxQ[4*j]+V((j-2)*n*1.1f,bend[n]*length+n*(j-1)*1.1f,along[n]*length);
      }
      if(!j)rest=V(-11-10*n,13+8*n,3+25*n);
      q[n]=mix(rest,goal.digits[m],w);
      if(!j&&goal.mode==4)q[n]=mix(q[n],V(-10-7*n,14+8*n,1+22*n),w);
      if(goal.mode==4&&j==1)q[n]=mix(q[n],V(-29,-4+46*n*n/9.f,81+28.3*n),w);
      if(goal.mode==4&&j>1)q[n]=mix(q[n],gripQ[m],w*.96f);
      if(j>0)q[n].y+=n*n*(1-w)*(.1+.19*pulse(4.62,j*.37)+.23*gesture);
   }
   V tip=(q[3]-q[2]).unit();
   V root=j==0?V(-12,5,27):q[0]-Z*15;
   form({root,q[0],q[1],q[2],q[3],q[3]+tip*(sz*.58),q[3]+tip*(sz*.76)},
       {sz*1.31f,sz*1.09f,sz,sz*.9f,sz*.82f,sz*.57f,.4},flesh,X,1,10,13);
   V nail=(tip.cross(X)).unit();
   if(j>0)oval(q[3]-tip*4-nail*(sz*.77),V(4,1.6,4.5),M(0xf4b39b,SKIN),8);
 }
 F=last;
}

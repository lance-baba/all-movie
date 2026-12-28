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
 Actor actor=actors[id];
 auto flask=[&](float a,float b,int j){goal.reach(a,b,jar(j)+Y*.061,1);};
 auto point=[&](float a,float b,V p,float pad=.57){goal.reach(a,b,p,4,-.55*sign,pad);};
 if(!lounge){
    if(!id&&inner){
       flask(35.73,41.62,1);
       point(49.78,51.62,cover(1)+Y*.026);
       flask(163,173,0);flask(191.42,194.68,0);flask(204.35,209.9,0);
       flask(215.82,218.8,0);flask(241.22,256.41,1);
    }
    if(!id&&!inner){
       goal.reach(161.4,166.48,cover(0),2);
       for(V x:{V(155.6,158.53,0),V(168.32,172.05,0),V(193.32,205.3,0),V(216.65,219.41,0)})goal.reach(x.x,x.y,pump(),2);
       for(float a:{175.36f,192.21f,206.55f})point(a-.08,a+.12,pump()+Y*.049,.46);
    }
    if(id&&inner){
       point(38.55,39.75,jar(1)+V(.061,.063,.005));
       point(60.87,62.88,jar(0)+V(.032,.157,0));
       point(199.68,200.52,pump()+V(.013,-.007,.048));
       point(220.1,221.25,cover(0)+Y*.032);
       point(247.4,249.12,jar(1)+V(.055,.011,0));
       point(254.68,255.43,cover(2)+Y*.028);
    }
 }else if(shot.loc!='D'&&!id){
    if(!inner){
       goal.reach(124.38,148.72,pump(),1,-.31);
       goal.reach(148.92,157.45,pump(),1,-.31);
    }
    if(inner){
       if(t<18||t>270)goal.reach(-1,t<18?3.1:274.72,chipPoint(),3);
       for(float a:{140.18f,142.61f,144.65f})point(a-.066,a+.099,pump()+Y*.049,.47);
    }
 }
 if(night && inner && !id && t>264.22&&t<269.18){
    float d=peelIndex()-taken();
    V q=nightSlice();
    if(d<.26)q=q+V(-.145,.163,-.062)*(1-smooth(sat(d/.26)));
    goal.reach(264.48,268.89,q,3,.02,.21);
 }
 float w=goal.w;
 if(!id&&inner&&t>271.6&&t<274.72){goal.w=w=1;goal.mode=3;goal.center=chipPoint();goal.local={-26,89,113};goal.digits=pickQ;}
 float gesture=(.42+.58*syllable[id])*(.51+.49*pulse(4.87+.38*id,side*.87))*(inner?1:.36);
 float seat=actor.seated,loose=lounge?1-seat:0;
 if(!lounge&&t>64&&t<92.59)loose=1;
 float swing=actor.gait*side*sin(actor.phase);
 V right=turn(actor.turn+PI*.5),front=turn(actor.turn);
 V homePose=actor.p+right*(side*(.217+.047*gesture))+front*(.326+.085*gesture)+Y*(1.05+.217*gesture);
 homePose=mix(homePose,actor.p+right*(side*.225)+front*(.083-.173*swing)+Y*(.827+.055*abs(swing)+.145*gesture),loose);
 if(seat>0){
    V v=actor.p+right*(side*.192)+front*(.379+.102*gesture)+Y*(1.082+.174*gesture);
    float reach=span(108.31,111,.92)+span(117,124,.68);
    if(!inner)v=mix(v,V(-.941+.061*sin(t*4),.643+.064*cos(t*4),-.978),reach);
    homePose=mix(homePose,v,seat);
 }
 if(!lounge&&inner)homePose.x+=sign*.048;
 if(seat>0 && !inner && t>154)homePose.y+=.1;
 V forward=(front*(1-.72*loose)+right*(-.16*side)+Y*(-.245+.41*gesture-.79*loose)).unit();
 V across=(right*side+Y*.12).unit();
 V palm=forward.cross(across)*(-side);
 V gotZ=forward,gotY=palm,gotX=across;
 if(w>0){
   gotZ=V(-sign*cos(goal.angle),0,-sin(goal.angle)*sign).unit();
   if(goal.mode==1){
      gotZ=V(-sign*.965f,0,.26).unit();
      gotX=-Y;gotY=gotZ.cross(gotX)*(-side);
   }else{
      if(goal.mode==3){gotZ=V(-.84,.1,.54).unit();gotY=V(-.25,-.91,.38);}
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
 if(w>0 && !id && !inner && goal.mode==2){
    float q=flipPump();
    auto xrot=[&](V v){return V(v.x,v.y*cos(q)-v.z*sin(q),v.y*sin(q)+v.z*cos(q));};
    gotZ=xrot(gotZ);gotX=xrot(gotX);gotY=xrot(gotY);
 }
 V wrist=mix(homePose,goal.center-fw(goal.local)*.001,w)+Y*(.087*4*w*(1-w));
 V f=mix(forward,gotZ,w).unit();
 V b=mix(palm,gotY,w);b=(b-f*f.dot(b)).unit();V r=b.cross(f)*(-side);
 V dir=(wrist-sh).unit();float d=(wrist-sh).len();
 V pole=right*(side*.59)-Y-front*.62;V normal=(pole-dir*dir.dot(pole)).unit();
 float bend=sqrtf(max(.0007f,.307f*.307f-.25f*d*d));
 V elbow=(wrist+sh)*.5+normal*bend;
 elbow.y=max(elbow.y,lounge?.51f:.86f);
 V fore=(wrist-elbow).unit(),up=(elbow-sh).unit();
 form({sh,mix(sh,elbow,.55),elbow-up*.04,elbow,elbow+fore*.046,mix(elbow,wrist,.54),wrist-fore*.023},
  {.066,.064,.056,.055,.053,.046,.037},fabric,Z,.96,16,20,.0023);
 pipe(wrist-fore*.064,wrist-fore*.016,.041,fabric.scale(.84),20,.034);
 for(int n=0;n<4;n++)pipe(wrist-fore*(.057-n*.009),wrist-fore*(.055-n*.009),.041-n*.0012,fabric.scale(.94),18);
 form({wrist-fore*.042,wrist-fore*.013,wrist,wrist+f*.018,wrist+f*.037},{.029,.026,.025,.028,.029},flesh,r,.71,12,10);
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
      if(!j&&goal.mode==4)q[n]=mix(q[n],V(-10-8*n,14+8*n,1+22*n),w);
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

struct Goal {
 V center{},local{};
 float w=0,angle=0;
 const V* digits=relaxQ;
 int mode=0;
 void reach(float a,float b,V c,int m,float theta=0,float pad=.79){
    float u=span(a,b,pad);
    if(u<=w)return;
    center=c;angle=theta;w=u;mode=m;
    if(m==1){local={-4,47,89};digits=gripQ;}
    if(m==2){local={-4,51,88};digits=lidQ;}
    if(m==3){local={-26,73,98};digits=pickQ;}
    if(m==4){local={-29,42,166};digits=relaxQ;}
    if(m==5){local={-4,33,87};digits=lidQ;}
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
       goal.reach(161.4,166.48,cover(0),5);
       for(V x:{V(155.6,158.53,0),V(168.32,172.05,0),V(193.32,205.3,0),V(216.65,219.41,0)})goal.reach(x.x,x.y,pump(),2);
       for(float a:{175.36f,192.21f,206.55f})point(a-.08,a+.12,pump()+Y*.049,.46);
    }
    if(id&&inner){

       point(60.87,62.88,jar(0)+V(.032,.157,0));
       point(199.68,200.52,pump()+V(.052-.059*S(199.61,200.31),
                .016-.046*S(199.76,200.52),.076-.017*S(199.61,199.93)+.009*S(200.28,200.52)));
       goal.reach(275.1,276.99,stolen(),3);
       point(220.1,221.25,cover(0)+Y*.032);
       point(247.4,249.12,jar(1)+V(.055,.011,0));
       point(254.68,255.43,cover(2)+Y*.028);
    }
 }else if(shot.loc!='D'&&!id&&!dance()){
    if(!inner){
       if(night)goal.reach(135.66,148.57,pump(),1,-.31,.57);
       else goal.reach(124.97,157.45,pump(),1,-.31,.81);
    }
    if(inner){
       if(t<18||t>270)goal.reach(-1,t<18?3.1:274.72,chipPoint(),3);
       for(float a:{140.18f,142.61f,144.65f})point(a-.066,a+.099,pump()+Y*.049,.47);
    }
 }
 if(night && inner && !id && t>263.55&&t<269.18){
    float d=peelIndex()-taken();
    V q=nightSlice();
    if(d<.23)q=q+V(-.046,.261,-.141)*(1-smooth(sat(d/.23)));
    goal.reach(264.48,269.3,q,3,.02,.81);
 }
 float w=goal.w;
 if(night&&!id&&inner&&t>271.6&&t<274.72){goal.w=w=1;goal.mode=3;goal.center=chipPoint();goal.local={-26,73,98};goal.digits=pickQ;}
 float gesture=(.17+.69*syllable[id])*(.53+.47*pulse(4.17+.41*id,side*.87))*(inner?1:.36);
 float seat=actor.seated,loose=lounge?1.f:0.f;
 if(!lounge&&t<93)loose=id?1-S(26.15,27.75):1-S(30.8,32.55)+hold(64,65.65,91.94,92.6);
 if(!id&&cue("WideK"))loose=S(88.06,88.87);
 float swing=actor.gait*side*sin(actor.phase)*(cue("WideK")?.58f:.86f);
 V right=turn(actor.turn+PI*.5),front=turn(actor.turn);
 V homePose=actor.p+right*(side*(.209+.036*gesture))+front*(.284+.096*gesture)+Y*(.994+.235*gesture);
 V hanging=actor.p+right*(side*.247)+front*(.073-.175*swing)+Y*(.816+.052*abs(swing)+.056*gesture);
 homePose=mix(homePose,hanging,loose);
 V forward=(front*(1-.53*loose)+right*(-.204*side)+Y*(-.234+.471*gesture-.96*loose)).unit();
 V palm=mix(-Y,-right*side,loose);
 if(!lounge&&inner)homePose.x+=sign*.048;
 if(!lounge&&!inner&&id)homePose.x+=.061;
 if(!lounge&&!inner&&!id)homePose.x-=.037;
 if(!lounge&&id&&inner&&t<62)homePose=mix(homePose,V(.291,1.016,-.025)+Y*.081*gesture,S(26.9,27.97));
 if(!lounge&&inner&&id&&t>156&&t<225){
    homePose=mix(homePose,V(.142,1.005,-.035)+V(.03,.121,.026)*gesture,1-S(222.5,224.55));
 }
 if(!lounge&&!id&&!inner){
    float ready=span(171.98,176.07,.71)+span(191.76,192.75,.65)+span(205.24,206.98,.78);
    homePose=mix(homePose,pump()+V(-.096,.119,-.062),sat(ready));
 }
 float brace=0,stroke=0;
 // The palm leads. Fingers lag the heel of the hand on contact and reversal.
 bool feel=lounge&&!night&&t>=115.96&&t<125.66&&!id&&!inner;
 float sweep=feel?hold(116,116.81,125.06,125.61):0;
 float touch=feel?hold(116.37,116.94,122.02,122.97):0;
 if(lounge&&!id&&shot.loc!='D'&&!dance()){
    float seated=night?1:hold(104.27,105.94,154.1,155.28);
    float palmDown=night?1:hold(103.99,105.79,154.35,155.2);
    float thigh=night?1:hold(106.4,107.31,153.46,154.1);
    if(inner)thigh=1;
    brace=palmDown;
    V lap(-.488+side*.115,.709-.019*seat,-1.047+.023*side);
    if(t>92.59f){
       lap=V(-.488+side*.111,inner?.646:.657,-1.067+.014*side);
       if(night&&t>257&&t<270)lap=V(-.35+side*.113,.64,-.769);
    }
    lap.y+=.001*searching();
    V support(-.711,.512-.009*beat(106.04,.16),-1.123);
    V reach=mix(support,lap,thigh);
    reach.y+=.063*4*thigh*(1-thigh);
    if(!inner){
       stroke=night?0:hold(115.21,116.89,125.37,126.4);
       float slide=S(117.02,118.42)-.56*S(118.74,119.63)+.65*S(120.32,121.66);
       float tip=S(122.07,124.31);
       V along(-.658-.08*slide-.012*tip,
               .505+.007*cos(3.8*t)*.32+.091*tip,
               -1.054-.057*slide-.107*tip);
       if(feel){
          along.x-=.021*slide*touch;
          along.y-=.014*S(122.16,123.91);
          along.y+=.004*beat(117.48,.37)-.002*beat(118.46,.36)+.009*beat(119.38,.26);
          along.z+=.016*beat(119.25,.44);
       }
       reach=mix(reach,along,stroke)+Y*(.055*4*stroke*(1-stroke));
    }
    V fwd=mix(V(.062*side,t>92.59f?(inner?-.291:-.211):-.097,1),V(-.94,.036,.23-.62*S(120.95,123.1)),stroke);
    fwd=mix(V(-.065,-.06,1),fwd,inner?1.f:max(thigh,stroke));
    forward=mix(forward,fwd,palmDown).unit();
    palm=mix(palm,-Y,palmDown);
    if(feel){
       forward.y-=.044*touch;
       forward=forward.unit();
       palm.z+=.10*touch*sin(3.1*t)+.22*S(122.5,124.11);
    }
    homePose=mix(homePose,reach,seated);
    homePose.y+=.048*4*seated*(1-seated);homePose.z+=.11*4*seated*(1-seated);
    if(inner)homePose.y+=.035*beat(154.35,.35);
 }
 float wing=0;
 if(dance()){
    float b=musicBeat(id),f=sin(.5*b+.38*side);
    float d=hold(291.79+.08*id,292.98+.15*id,id?296.85:299.84,id?297.75:300.64);
    float rise=(1-cos(b*.5))*.5f;
    float elevation=-.96+1.08*d+.779*d*f;
    V fan=(right*(side*cos(elevation))+Y*sin(elevation)+front*.22).unit();
    homePose=sh+fan*(.462+.108*rise);
    forward=(right*(side*.73)+front*.27+Y*(-.58+.56*cos(.5*b+.45))).unit();
    palm=-Y+front*.3;wing=d;
 }
 palm=(palm-forward*palm.dot(forward)).unit();
 V across=palm.cross(forward)*(-side);
 V gotZ=forward,gotY=palm,gotX=across;
 if(w>0){
   gotZ=V(-sign*cos(goal.angle),0,-sin(goal.angle)*sign).unit();
   if(goal.mode==1){
      if(lounge){
          float tuck=sat((pump().y-.534f)/.28f);
          gotZ=mix(V(.18,-.18,.966),V(.67,.046,.753),tuck).unit();
          if(feel){
             float q=S(125.04,125.64);
             float phi=-1.56f+.54f*S(124.1,125.0)+1.2f*q;
             gotZ=V(sin(phi),-.24f+.06f*q,cos(phi)).unit();
          }
      }
      else gotZ=V(-sign*.694,.016,.712).unit();
      gotX=-Y;gotY=gotZ.cross(gotX)*(-side);
      if(feel){gotY=gotY.unit();gotX=gotY.cross(gotZ).unit();}
   }else{
      if(goal.mode==3){
          gotZ=V(-side*.74,-.035,.68).unit();gotY=V(-side*.11,-.98,.192);
          if(!night||t<4||t>=270){gotZ=V(-side*.91,.42,-.218).unit();gotY=V(-side*.14,-.39,-.898);}
          if(night&&t>263&&t<270){gotZ=V(-.075,-.811,.58).unit();gotY=V(.025,-.62,-.71);}
      }
      else {gotZ=V(-sign*.802,goal.mode==4?-.51:0,.599).unit();gotY=-Y;}
      gotX=gotY.cross(gotZ).unit()*(-side);
      gotY=gotZ.cross(gotX)*(-side);
      float phi=goal.mode==2||goal.mode==5?goal.angle+sign*.29:0;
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
 V wrist=mix(homePose,goal.center-fw(goal.local)*.001+((goal.mode==3&&(t<18||t>270))?V(side*.026,-.013,.004):V()),w)+Y*((lounge?.044:.086)*4*w*(1-w));
 if(feel)wrist.y-=.018*4*w*(1-w);
 if(dance()) wrist=homePose;
 V f=mix(forward,gotZ,w).unit();
 V b=mix(palm,gotY,w);b=(b-f*f.dot(b)).unit();V r=b.cross(f)*(-side);
 V dir=(wrist-sh).unit();float d=(wrist-sh).len();
 V pole=right*(side*(.57-.3*seat))-Y*(1.21-.64*wing)-front*(.51+.341*seat);V normal=(pole-dir*dir.dot(pole)).unit();
 float bend=sqrtf(max(.0007f,.307f*.307f-.25f*d*d));
 V elbow=(wrist+sh)*.5+normal*bend;
 elbow.y=max(elbow.y,lounge?.591f:.86f);
 if(!lounge&&elbow.z>-.28f)elbow.y=max(elbow.y,1.004f);
 if(getenv("CONTACT"))fprintf(stderr,"IK %d %d %d %d %.4f %.5f %.5f %.5f %.5f %.5f %.5f\n",frame,id,side,goal.mode,w,d,wrist.x,wrist.y,wrist.z,(wrist-elbow).len(),(elbow-sh).len());
 V fore=(wrist-elbow).unit(),up=(elbow-sh).unit();
 form({sh,mix(sh,elbow,.55),elbow-up*.04,elbow,elbow+fore*.046,mix(elbow,wrist,.54),wrist-fore*.023},
  {.066,.064,.056,.055,.053,.046,.037},fabric,Z,.96,16,20,.0023);
 pipe(wrist-fore*.064,wrist-fore*.016,.041,fabric.scale(.84),20,.034);
 for(int n=0;n<4;n++)pipe(wrist-fore*(.057-n*.009),wrist-fore*(.055-n*.009),.041-n*.0012,fabric.scale(.94),18);
 form({wrist-fore*.042,wrist-fore*.013,wrist,wrist+f*.018,wrist+f*.037},{.029,.026,.025,.028,.029},flesh,r,.71,12,10);
 auto last=place(wrist,r*.001,b*.001,f*.001);
 if(feel)form({Z*(-6),Z*15,Z*37,Z*59,Z*69,Z*79,Z*86,Z*91},
        {23,30,36,40,39,35,26,.6},flesh,X,.414,24,23);
 else form({Z*(-3),Z*12,Z*35,Z*57,Z*72,Z*84},{23,28,35,40,39,27},flesh,X,.47,16,12);
 oval(V(-18,9,39),V(19,16,32),flesh,12);
 for(int j=0;j<5;j++){
   V q[4];float sz=j==0?10.68:j==4?7.7:8.86;
   for(int n=0;n<4;n++){
      int m=4*j+n;
      V rest=relaxQ[m];
      if(j){
        float length=(j==4?.72f:j==3?.91f:j==1?.94f:1.f);
        const float along[]={0,41,63,77},bend[]={0,7,19,31};
        rest=relaxQ[4*j]+V((j-2)*n*1.1f,bend[n]*length+n*(j-1)*1.1f,along[n]*length);
      }
      if(!j)rest=V(-11-10*n,13+8*n,3+25*n);
      if(brace>0){
          V press=j?V((j-2.46f)*(20.2f+1.28f*n),2.4+3.82*n,77+(j==4?18:j==2?27:24)*n):V(-12-n*11,6+3*n,17+n*24);
          if(feel){
             // Palm frame in mm. Separate metacarpals, curved knuckles,
             // and a shorter little finger that brushes the fabric last.
             if(j){
                const float len[5]={0,.936f,1.f,.917f,.74f};
                const float phalanx[4]={0,36,59,75};
                const float depth[4]={1,4,10,14};
                float bend=beat(116.56+.077*j,.27)+.45*beat(119.15+.09*j,.32)
                          +.68*beat(122.58+.076*j,.41);
                float spread=(j-2.48f)*(19.2f+(.94f+.54f*abs(j-2))*n)
                          + (j==1?-1.5f:j==4?1.1f:0.f)*n;
                float z=(j==4?67:j==3?74:j==1?76:79)+phalanx[n]*len[j];
                float y=depth[n]+n*(.71f*(j-2)+.98*sinf(t*4.27+.62*j));
                press=mix(press,V(spread,y-1.46*bend*n*n,z-.49*bend*n*n),sweep);
             }else{
                const V thumb[]={{-12,7,18},{-31,10,39},{-46,13,60},{-57,14,72}};
                press=mix(press,thumb[n]+V(-n*1.69f*sin(t*2.8f),0,0),sweep);
             }
          }
          rest=mix(rest,press,brace);
      }
      if(wing>0&&j)rest=mix(rest,V((j-2.5f)*(19.8+1.54*n),-4+1.3*n*n,79+(j==4?18:25)*n),wing);
      float curl=w;
      if(goal.mode==1||goal.mode==2||goal.mode==5)curl=smooth(sat((w-.49f-(j==0?.09f:.02f*j))/.37f));
      q[n]=mix(rest,goal.digits[m],curl);
      if(goal.mode==1 && !j && !lounge && (cue("Level")||cue("Bottom")||cue("Cap")||cue("Hold"))){
         // Oppose the fingers on the near side of the 76 mm jar.
         const V thumb[]={{-10,15,0},{-33,60,35},{-30,92,71},{-19,90,100}};
         q[n]=mix(q[n],thumb[n],curl);
      }
      if(goal.mode==1&&j&&n>0){
         const float bendY[4]={-3,5,26,48},lengthZ[4]={79,119,132,135};
         float shift=j==4?8:j==1?4:j==3?1:0;
         q[n]=mix(q[n],V((j-2.49f)*19.6f,bendY[n]+(j-2)*.45f,lengthZ[n]-shift),curl*.86f);
      }
      if(goal.mode==5&&n>0)q[n].y-=curl*(n==1?6:14);
      if(goal.mode==2&&j>0&&n>=2)q[n].z+=curl*(n==2?2:3);
      if(goal.mode==3&&j<2&&n==3)q[n]=mix(q[n],V(-26,j?64:82,98),w);

      if(!j&&goal.mode==4)q[n]=mix(q[n],V(-10-8*n,14+8*n,1+22*n),w);
      if(goal.mode==4&&j==1)q[n]=mix(q[n],V(-29,-4+46*n*n/9.f,81+28.3*n),w);
      if(goal.mode==4&&j>1)q[n]=mix(q[n],gripQ[m],w*.96f);
      if(j>0)q[n].y+=n*n*(1-brace)*(1-w)*(.1+.19*pulse(4.62,j*.37)+.23*gesture);
   }
   V tip=(q[3]-q[2]).unit();
   V root=j==0?V(-12,5,27):q[0]-Z*15;
   form({root,q[0],q[1],q[2],q[3],q[3]+tip*(sz*.58),q[3]+tip*(sz*.76)},
       {sz*1.31f,sz*1.09f,sz,sz*.9f,sz*.82f,sz*.57f,.4},flesh,X,1,14,17);
   V nail=(tip.cross(X)).unit();
   if(j>0)oval(q[3]-tip*4-nail*(sz*.77),V(4,1.6,4.5),M(0xf4b39b,SKIN),8);
 }
 F=last;
}

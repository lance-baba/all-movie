// Camera faces +Z-facing actors. side=-1 is the actor's right hand.
// A grip uses wrist, forward and dorsal axes. Width points to the thumb.
// Twist is measured from palm down through handshake to palm up.
enum Grip {Loose,Open,Index,Apple,Crank,Press,Pinch,Slice,Carry,Top,Base};
struct Pose {
 V wrist; float yaw,pitch,twist,curl;
 Grip mode=Loose;
 float weight=0;
};
struct Axes{
 V f,b,r;
 Axes(float yaw,float pitch,float twist,int side){
  V u=turn(yaw),across=Y.cross(u);
  f=u*cosf(pitch)+Y*sinf(pitch);
  b=(Y*cosf(pitch)-u*sinf(pitch))*cosf(twist)+across*(side*sinf(twist));
  r=b.cross(f)*(-side);
 }
};
// Pick up a disc from its left rim. Rotate the palm and the opposed
// fingertips together about the disc diameter, keeping the lengths fixed.
struct SliceGrip {
 float yaw,pitch,twist;
 V offset;
 SliceGrip(){
  float tilt=sampleTilt();
  V n=Y*cosf(tilt)+Z*sinf(tilt),z=Z*cosf(tilt)-Y*sinf(tilt);
  float a=tilt/1.24;
  V f=(X+z*mix(.73f,-.17f,a)+n*mix(-.19f,.53f,a)).unit();
  V r0=(f.cross(n)).unit(),b0=r0.cross(f);
  float roll=-.50*a;
  V b=b0*cosf(roll)+r0*sinf(roll),r=f.cross(b);
  yaw=atan2f(f.x,f.z);pitch=asinf(f.y);
  twist=atan2f(b.dot(Y.cross(turn(yaw))),b.y/cosf(pitch));
  offset=r*.030-b*.054+f*.115;
 }
};
float gripTime(){return on(59.13,59.98,62.85,63.56)+on(79.44,80.25,97.03,97.88)+on(100.53,101.27,102.47,102.95)+on(127.69,128.45,146.71,147.50);}
Pose targetHand(int id,int s,V shoulder){
 // Coordinates here are relative to the top of the island.
 bool inner=id?s<0:s>0;
 float k=id?.94:1.;
 float clear=(id&&s<0)?on(120,124,145.6,146.5)+on(167.3,168.3,174.4,174.7):0;
 float turnAside=id?on(147,148,168,170):on(119,121,124,126);
 V rest=V(id?(inner?.181:.487):(inner?-.129:-.495),.054,-.187);
 if(id&&s<0) rest.x+=.116*clear;
 if(id&&s>0) rest.x-=.08*turnAside;
 if(!id&&s>0) rest.x+=.012*on(152,154,168,169);
 if(!id&&s<0) rest.x-=.021*span(51,56);
 rest.z+=.008*pulse(5.8,id+s);
 if(!id&&s>0)rest.z-=.064*on(51.84,53.98,178.4,179.1);
 float drift=.5+.5*pulse(3.9,.7*id+s);
 Pose h{rest,-s*(.22+.08*drift),-.018f,.08f+.05f*drift,.13f};
 auto aim=[&](V w,float yaw,float pitch,float twist,float close,Grip mode,float a,float arc=.042){
  if(a<=0)return;
  a=sat(a);
  h.wrist=blend(h.wrist,w,a,arc);
  h.yaw=mix(h.yaw,yaw,a);h.pitch=mix(h.pitch,pitch,a);
  h.twist=mix(h.twist,twist,a);h.curl=mix(h.curl,close,a);
  h.mode=mode;h.weight=a;
 };
 auto hold=[&](V prop,float yaw,float pitch,float twist,Grip mode,float a,float back,float length,float radial=0,float arc=.065){
  Axes v(yaw,pitch,twist,s);
  aim(prop+v.b*back-v.f*length+v.r*radial,yaw,pitch,twist,.65,mode,a,arc);
 };
 auto ask=[&](float a,V w,float yaw,float pitch,float twist,float close=.18f){
  aim(w,yaw,pitch,twist,close,Open,a,.017);
 };
 auto point=[&](float a,V tip,float yaw,float pitch,float twist){
  Axes v(yaw,pitch,twist,s);
  aim(tip-v.f*(.168*k)-v.r*(.025*k),yaw,pitch,twist,.77,Index,a);
 };
 auto fruit=[&](V p,float a,float up,float mount,float yaw){
  float pitch=-.196+.62*up+.173*mount;
  float roll=1.23+1.70*up-.96*mount;
  // Clear the skin on the way in. Settle the heel before curling fingers.
  float open=4*a*(1-a);
  Axes ax(yaw,pitch,roll,s);
  hold(p+ax.b*(.077*open),yaw,pitch,roll,Apple,a,.061,.079*k,0,.081);
  if(a>0)h.wrist.y+=.047*mount*4*a*(1-a);
 };
 if(!id&&s>0){
  float grab=on(-1,-.01,6.53,7.08)+on(18.88,19.57,24.24,24.76)+on(28.12,28.71,36.52,37.15)+on(45.1,45.68,51.38,51.87)+on(117.56,118.51,124.49,125.09);
  float u=showRed(),m=S(118.62,119.59);
  fruit(redPos(),grab,u,m,-.12+.045*u+.24*m+.31*on(20.45,21.2,22.82,23.37));
  ask(on(11.22,11.88,12.56,13.23),{-.159,.224,-.112},.72,.42,2.76);
  ask(on(14.58,15.27,16.42,17.02),{-.243,.331,-.109},.17,1.207,1.24,.06);

  float pinch=on(37.42,38.04,43.05,43.55);
  if(pinch>0){
   SliceGrip grip;
   V seat=samplePos()-X*.029-grip.offset;
   aim(seat,grip.yaw,grip.pitch,grip.twist,.45,Slice,pinch,.052);
  }
  ask(on(55.04,55.65,56.62,57.31),{-.134,.235,-.08},.63,.29,2.58);
  hold(leverTip(),.0,-.37,.1,Press,on(64.47,65.14,65.94,66.62),.028,.114,0,.143);
  point(on(71.51,71.95,73.16,73.71),{-.104,.344,-.034},.48,.34,.81);
  ask(on(77.1,77.61,78.31,78.93),{-.199,.367,-.105},-.52,.94,1.06,.31);
  point(on(86.93,87.47,90.36,91.05),{-.048,.308,-.065},.5,.19,.97);
  point(on(108.39,109.01,110.56,111.19),{.006,.24,-.053},.84,-.42,.53);
  ask(on(147.09,147.7,148.56,149.27),{-.158,.246,-.104},.86,.31,2.68);
  ask(on(154.8,155.48,157.08,157.78)+on(161.49,162,163.06,163.58)+on(167.72,168.35,169.35,169.95),{-.115,.344,-.015},.47,.66,2.52,.22);
  point(on(170.54,171.53,174.3,175.01),spindle()+V(-.014,.043,.005),1.02,-.56,.28);
  float receive=on(177.00,178.045,181,182),tuck=S(178.11,178.72);
  hold(greenPos()-Y*(.17*4*receive*(1-receive)+.006*(1-tuck)),.10-.13*tuck,.065+.435*tuck,3.14-.16*tuck,Apple,receive,.062,.079,0,.017);
 }
 if(!id&&s<0){
  ask(on(2.77,3.54,4.17,5.04),{-.494,.182,-.112},.41,.37,2.49);
  ask(on(24.29,24.94,25.87,26.54),{-.488,.21,-.081},.48,.35,2.79);
  ask(on(30.19,30.62,31.14,31.78),{-.472,.315,-.068},.12,1.21,1.32,.07);
  ask(on(42.39,43,44.37,45.06),{-.449,.273,-.091},.6,.55,2.4);
  float grasp=gripTime();
  hold(gripLoc()-X*.004,0,.12+.14*cosf(rotation()),0,Crank,grasp,.030,.071,0,.088);
  ask(on(156.76,157.4,158.83,159.64),{-.456,.296,-.11},.68,.52,2.63);
 }
 if(id&&s<0){
  float grip=on(8.18,8.74,11.02,11.54)+on(12.67,13.24,17.54,18.12)+on(68.52,69.39,75.41,76.02)+on(97.88,98.7,100.3,100.97);
  float u=greenOffer(),m=on(69.47,70.36,99.55,100.23);
  float offer=on(14.19,14.97,16.17,16.75);
  fruit(greenPos(),grip,u,m,-.21+.13*u-.48*offer-.08*m);
  point(on(18.82,19.36,20.61,21.08)+on(22.68,23.19,24.24,24.81)+on(125.46,126.1,126.55,127.29),{.079,.465,-.069},-.21,1.25,1.39);
  ask(on(28.78,29.68,30.19,30.86),{.095,.334,-.055},-.93,.26,2.49);
  hold(carriage()+V(-.183,.18,0),-.12,.26,.17,Carry,on(49.66,50.39,54.32,55.21),.035,.073);
  point(on(63.03,63.54,64.26,64.87),{.015,.197,.018},-.68,-.67,.45);
  hold(tiltHandle(),-.51,-.36,.24,Pinch,on(104.89,105.98,107.43,108.28),.029,.109,0,.109);
  point(on(111.41,111.99,113.34,114.18),{.089,.175,.011},-.83,-.51,.58);
  ask(on(138.71,139.43,142.35,142.88),{.232,.343,-.139},-.24,1.24,1.4,.035);

  hold(ribbonCentre()-Y*(.053+.5*extension()),-.16,.08,3.10,Base,on(149.75,150.73,169.97,170.83),.017,.086,0,-.061);
  float raise=S(175.13,176.06),give=S(178.02,178.51);
  V offerPos=greenPos()+V(.132,.073,-.023)*give;
  hold(offerPos,-.25-.13*raise,-.13+.37*raise,1.24-1.22*raise,Apple,on(174.43,175.04,178.095,178.92),.061,.079*k,0,.038);
 }
 if(id&&s>0){
  ask(on(2.78,3.37,4.08,4.67)+on(34.85,35.65,36.85,37.6)+on(47.07,47.68,48.31,48.92),{.438,.208,-.131},-.6,.49,2.39);
  hold(carriage()+V(.055,.05,0),-.71,.12,.34,Carry,on(49.53,50.37,54.38,55.32),.031,.073);
  ask(on(75.78,76.41,77.04,77.65)+on(138.68,139.46,142.2,142.85),{.459,.318 ,-.095},-.21,1.26,1.45,.03);
  float lift=on(151.83,153.67,169.63,170.55);
  hold(ribbonCentre()+Y*(.049+.5*extension()),-1.09,.24+.36*lift,.12,Top,on(147.33,148.34,171.72,172.52),.016,.084,0,.095);
 }
 return h;
}
// Each finger is a separate tapered arc through MCP, PIP, DIP and pad.
// Keep the nail tangent to the last phalanx, including the opposed thumb.
struct Digits {
 V joint[5][4];
 float radius[5]={.009,.0093,.0088,.0078,.0115};
};
void thinGrip(Digits &d){
 // Blend directions, never joint positions. Use the neutral segment lengths.
 float closed=on(37.81,38.04,43.05,43.24);
 float thumb=on(38.10,38.31,42.79,42.99);
 float hold=on(37.47,38.04,43.05,43.48);
 float elev=sampleTilt();
 SliceGrip g;
 Axes axes(g.yaw,g.pitch,g.twist,1);
 V normal=Y*cosf(elev)+Z*sinf(elev);
 V n(axes.r.dot(normal),axes.b.dot(normal),axes.f.dot(normal));
 V center(.030,-.054,.115);
 for(int i=0;i<5;i++){
  V *v=d.joint[i];
  V base=v[0],j1=v[1],j2=v[2],j3=v[3];
  V q[4]={base,j1,j2,j3};
  auto solve=[&](V end,V guide){
   V axis=(end-q[1]).unit();
   V bend=(guide-axis*guide.dot(axis)).unit();
   float len=(end-q[1]).len(),l2=(j2-j1).len(),l3=(j3-j2).len();
   float u=(len*len+l2*l2-l3*l3)/(2*len);
   q[2]=q[1]+axis*u+bend*sqrtf(max(0.f,l2*l2-u*u));
   q[3]=end;
  };
  if(i==0){
   float a=.49f-.23f*(1-closed);
   q[1]=base+V(0,-sinf(a),cosf(a))*(j1-base).len();
   solve(center+n*(.0098+.015*(1-closed)),Z);
  }else if(i==4){
   V p(.031,-.020,.054);
   q[0]=p;
   v[0]=mix(base,p,hold);
   q[1]=p+V(.25,-.68,.73).unit()*(j1-base).len();
   V x(axes.r.x,axes.b.x,axes.f.x);
   solve(center-n*.012-x*(.024f*(1-thumb)),V(.67,-1,0));
  }else{
   float bend=.175*float(i-1)-.025f;
   float curl=.045*sinf((t-39.1)*4+i*.57)*on(39.1,39.6,41.5,42.05);
   float flex[]={(.51f+.41f*(1-elev/1.24f))+bend+curl,1.98f+.70f*bend+curl,2.90f+.64f*bend+curl};
   for(int k=0;k<3;k++)q[k+1]=q[k]+V(-.034*i,-sinf(flex[k]),cosf(flex[k]))*.028;
  }
  V prev=base;
  for(int j=1;j<4;j++){
   V old=v[j],link=old-prev;
   float a=i==4||i==0?hold:on(37.46+.035*i,37.91+.04*i,43.09-.012*i,43.38+.028*i);
   V dir=mix(link.unit(),(q[j]-q[j-1]).unit(),a).unit();
   v[j]=v[j-1]+dir*link.len();
   prev=old;
  }
 }
}
Digits fingers(Pose h,float k,int side){
 Digits d;
 float a=smooth(sat((h.weight-.28f)*1.38889f));
 if(h.mode==Crank)a=smooth(sat((h.weight-.53f)/.37f));
 bool hold=h.mode==Crank||h.mode==Carry;
 float curl=mix(.101f,h.mode==Open?h.curl:.16f,h.mode==Slice?0:a);
 for(int i=0;i<4;i++){
  float x=.027f-.018f*i,stagger=i==3?.010:i==2?.004:i==0?.002:0;
  float z=.088-stagger;
  float length=i==0?.075:i==1?.083:i==2?.078:.064;
  float b=curl+i*.037f;
  if(h.mode==Index)b=mix(b,i==0?.025f:1.06f+.013f*i,a);
  if(h.mode==Open)b+=.048f*gauss((i-2)*.94)*h.weight;
  V *v=d.joint[i];
  v[0]=V(x,-.002-i*.0006,z);
  v[1]=v[0]+V(.08*x,.003-.012*b,.0)+V(0,-sin(.8*b),cos(.8*b))*(length*.455);
  v[2]=v[1]+V(.084*x,-sin(1.91*b)*length*.30,cos(1.91*b)*length*.30);
  v[3]=v[2]+V(.049*x,-sin(2.59*b)*length*.245,cos(2.59*b)*length*.245);
  V target[4]={v[0],v[1],v[2],v[3]};
  if(h.mode==Apple){
   // Pads follow a round section of the fruit, with the pinkie closer in.
   float y=-.062/k,z0=.079,rad=sqrtf(.0615f*.0615f/(k*k)-x*x);
   for(int j=0;j<4;j++){
    float angle=.14f+.455*j-.042*i-(i==3?.145f:0.f)+.083*(i==1);
    angle-=.49f*(j/3.f)*on(174.81,175.81,178.18,178.83);
    target[j]=V(x*(1+.048*j),y+rad*cos(angle),z0+rad*sin(angle));
   }
  }
  if(hold){
   float r=(h.mode==Crank?.0256f:.029f)/k;
   float y=(h.mode==Crank?-.030f:-.035f)/k;
   float z0=(h.mode==Crank?.071f:.073f)/k;
   for(int j=0;j<4;j++){
    float closed=h.mode==Crank?smooth(sat((h.weight-.934f)/.066f)):1-(side<0)*on(54.13,54.34,54.68,55.21);
    float angle=.48f+j*1.04f-.042*i+.08*(i==1);
    if(h.mode==Crank||closed<1){
     // Approach with the pads in front of the wood, then wrap down and under.
     angle=mix(.41f+.471f*j,angle,closed);
     r=(h.mode==Crank?.0269f:r)+.009f*(1-closed)*j;
    }
    target[j]=V(x,y+r*cos(angle),z0+r*sin(angle));
   }
  }
  if(h.mode==Press||h.mode==Pinch){
   float offset=h.mode==Press?0:.006;
   target[1]=V(x,-.006,z+.031);
   target[2]=V(1.03*x,-.022,z+.051-offset);
   target[3]=V(1.04*x,-.042,z+.052-offset);
  }
  if(h.mode==Pinch){
   target[1]=V(x,-.004,z+.026);
   target[2]=V(x,-.018,.139-.003*i);
   target[3]=V(x,-.038,.141-.003*i);
  }
  if(h.mode==Top||h.mode==Base){
   float over=h.mode==Top?1:.55;
   target[1]=V(x,-.005,z+.033);
   target[2]=V(x*1.11,-.019*over,z+.052);
   target[3]=V(x*1.19,-.039*over,z+.062);
  }
  for(int j=0;j<4;j++)v[j]=mix(v[j],target[j],a);
 }
 V *v=d.joint[4];
 v[0]={.020,-.003,.024};
 v[1]={.038,-.009,.048};
 v[2]={.050,-.015,.071};
 v[3]={.057,-.021,.092};
 V p=v[1],q=v[2],r=v[3];
 if(h.mode==Open){q={.057,-.013,.066};r={.074,-.015,.081};}
 if(h.mode==Index){p={.043,-.019,.047};q={.039,-.036,.071};r={.017,-.046,.091};}
 if(h.mode==Apple){
  p={.043,-.022,.052};q=V(.058,-.044,.071)/k;r=V(.058,-.071,.092)/k;
  float pass=on(174.81,175.81,178.18,178.83);
  r=mix(r,V(.051,-.028,.094)/k,pass);q=mix(q,V(.052,-.021,.065)/k,pass);
 }else if(hold){
  p={.034,-.022,.036};q={.031,-.043,.045};r={.017,-.051,.055};
  if(h.mode==Carry&&side<0)r.z-=.024f*on(54.13,54.34,54.68,55.21);
  if(h.mode==Crank)r.z-=.016f*(1-smooth(sat((h.weight-.94f)/.06f)));
 }else if(h.mode==Pinch||h.mode==Press){
  p={.036,-.019,.051};q={.032,-.036,.072};r={.013,-.043,.098};
 }else if(h.mode==Top||h.mode==Base){
  p={.04,-.013,.044};q={.056,-.023,.068};r={.063,-.043,.088};
 }
 v[1]=mix(v[1],p,a);v[2]=mix(v[2],q,a);v[3]=mix(v[3],r,a);
 if(h.mode==Slice)thinGrip(d);
 return d;
}
void drawDigits(Digits& d){
 // Thenar mound and metacarpals join the palm before the fingers branch.
 form({{0,0,-.023},{0,0,.006},{0,.001,.033},{0,.001,.061},{0,0,.078},{0,-.002,.089}},
  {.025,.028,.034,.039,.038,.026},flesh,X,.477,22,18);
 oval({.018,-.009,.041},{.019,.014,.031},flesh,16);
 for(int i=0;i<5;i++){
  V *a=d.joint[i];float r=d.radius[i];
  V f=(a[3]-a[2]).unit(),fan=i==4?Y:X;
  V across=(fan-f*fan.dot(f)).unit(),out=f.cross(across);
  if(i==4&&out.x<0)out=-out;
  if(i==4&&a[0].z>.0241){
    form({V(.013,-.006,.023),mix(V(.016,-.011,.037),a[0],.56),a[0],mix(a[0],a[1],.4)},
      {.017,.016,.014,.011},flesh,X,1.f,14,10);
  }
  if(i<4){
    V p=V(a[0].x*.92,.0,.056);
    form({p,mix(p,a[0],.66),a[0]}, {.013,.0116,r*1.08f},flesh,X,1.02,10,5);
  }
  form({a[0],mix(a[0],a[1],.45),a[1],a[2],a[3]-f*.004,a[3],a[3]+f*(.55*r),a[3]+f*(.78*r)},
    {r*1.13f,r*1.025f,r,r*.906f,r*.83f,r*.79f,r*.53f,.001f},flesh,fan,.995,12,18);
  V pos=a[3]-f*(.28*r)+out*(.765*r);
  auto q=place(pos,across,out,f);
  oval({},V(.55,.112,.665)*r,M(0xffc1a5,SKIN),10);F=q;
 }
}
void arm(V shoulder,int s,int id,M fabric){
 float k=id?.94:1.;
 V sh=shoulder-origin;
 Pose h=targetHand(id,s,sh);
 float w=h.weight;
 V wrist=h.wrist;
 // During release keep clear of the work surface until the fingers relax.
 wrist.y+=.024f*4*w*(1-w)-.012f*(1-w)*(1-w);
 if(h.mode==Pinch||h.mode==Press){
  float reach=smooth(sat((w-.62f)/.36f));
  wrist.y+=.024f*reach*smooth(sat((1-w)/.12f));
 }
 if(h.mode==Base)wrist.y+=.031f*4*w*(1-w)*on(149,149.5,151,151.5)-.041f*on(150.33,150.47,150.55,150.69);
 if(h.mode==Base)wrist.y+=.019f*4*w*(1-w)*on(167,168,172,173);
 if(h.mode==Crank){
  Axes v(h.yaw,h.pitch,h.twist,s);
  float begin=smooth(sat((w-.58f)/.32f));
  V seat=gripLoc()-X*.004+v.b*(.030+.063*(1-smooth(sat((w-.81f)/.143f))))-v.f*.071;
  wrist=mix(wrist,seat,begin);
  wrist.x-=.047*4*w*(1-w);
 }
 if(h.mode==Pinch)wrist.y+=.029*4*w*(1-w);
 if(h.mode==Pinch)wrist.z+=.011f*on(105.5,105.77,107.5,107.88);
 if(h.mode==Apple&&id&&t>173&&t<176)wrist.y+=.067f*4*w*(1-w);
 if(!id&&s>0&&t>52){
  // Keep the non-working hand behind the lead screw. Route the pressing
  // hand over it, with the near arm travelling behind the upright.
  if(h.mode==Open||h.mode==Index)wrist.z-=.12*4*w*(1-w);
  if(h.mode==Press){
   wrist.z-=.065*4*w*(1-w);
   wrist.y+=.041*w;
  }
  if(h.mode==Apple&&t<150){
   if(t<120){
    wrist.z-=.075*4*w*(1-w);
    wrist.y+=.144*4*w*(1-w);
    wrist.z+=.018*on(118.21,118.38,118.425,118.54);
   }
   else wrist.z-=.093*4*w*(1-w);
  }
  if(t>176&&h.mode==Apple)wrist.z-=.141*4*w*(1-w);
 }
 if(id&&s<0&&h.mode==Carry)wrist.y+=.137*4*w*(1-w)+.043*on(54.29,54.46,54.6,54.87);
 V line=wrist-sh;
 V dir=line.unit();
 // Elbow swivel follows a low, outward pole. With low targets a bent
 // elbow must still stay above the counter. Never clamp just its height.
 Axes a(h.yaw,h.pitch,h.twist,s);
 // Forearm constraint: solve shoulder and wrist together, not just the endpoint.
 float rotary=h.mode==Crank?w:0;
 V pole=V(s*.42,-1,-.15)-a.f*(1.62*w);
 pole.x-=.22f*s*rotary;
 V normal=(pole-dir*pole.dot(dir)).unit();
 float d=line.len(),upper=.32f*k,lower=.282f*k;
 float along=clamp((d*d+upper*upper-lower*lower)/(2*d),.03f,d*.55f+.026f);
 float d2=upper*upper-along*along;
 float height=sqrtf(.5f*(d2+sqrtf(d2*d2+.000009f)));
 V elbow=sh+dir*along+normal*height;
 if(elbow.y<.071)elbow.y=.071;
 V fore=(wrist-elbow).unit();
 float bias=(h.mode==Open||h.mode==Index)?.35f*w:0;
 if(h.mode!=Loose&&h.mode!=Index&&h.mode!=Open&&h.mode!=Crank)bias=.56f*(1-smooth(sat((w-.66f)/.34f)))*smooth(sat(w*2.8f));
 V f=mix(a.f,fore,bias).unit();
 V b=(a.b-f*f.dot(a.b)).unit();V r=b.cross(f)*(-s);
 Digits hand=fingers(h,k,s);
 auto point=[&](V p){return wrist+(r*p.x+b*p.y+f*p.z)*k;};
 if(h.mode==Press){
  auto local=[&](V u){u=u-wrist;return V(u.dot(r),u.dot(b),u.dot(f))/k;};
  float push=smooth(sat((w-.73f)/.27f));
  for(int i=0;i<4;i++){
   V *v=hand.joint[i];
   V tip=leverTip()+V((i-1.5)*.017,.021+.003*abs(i-1),.004+i*.0025);
   v[1]=mix(v[1],local(tip+V(0,.042,-.021)),push);
   v[2]=mix(v[2],local(tip+V(0,.018,.002)),push);
   v[3]=mix(v[3],local(tip),push);
  }
 }
 if(getenv("ARM_LOG")){
  fprintf(stderr,"HAND %d %d %d %d %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f %.5f",
   frame,id,s,int(h.mode),w,d,(sh-elbow).len(),(wrist-elbow).len(),fore.dot(f),
   wrist.x,wrist.y,wrist.z,elbow.x,elbow.y,elbow.z);
  for(auto& finger:hand.joint)for(V v:finger){
   V p=point(v);fprintf(stderr," %.5f %.5f %.5f",p.x,p.y,p.z);
  }
  for(V p:{greenPos(),redPos(),gripLoc(),spindle(),ribbonCentre(),tiltHandle(),leverTip(),samplePos()})
   fprintf(stderr," %.5f %.5f %.5f",p.x,p.y,p.z);
  fprintf(stderr,"\n");
  if(getenv("ONLY_HANDS"))return;
 }
 elbow=elbow+origin;wrist=wrist+origin;
 V upperVec=(elbow-shoulder).unit();
 form({shoulder,mix(shoulder,elbow,.51),elbow-upperVec*.043,elbow,elbow+fore*.048,mix(elbow,wrist,.54),wrist-fore*.028},
  {.066,.065,.058,.055,.054,.048,.038},fabric,Z,.97,20,26,.0027);
 // Forearm and the bare wrist continue through the cuff to the palm.
 V hinge=wrist-fore*.013;
 pipe(wrist-fore*.061,wrist-fore*.016,.0405,fabric.scale(.72),24,.034);
 for(int n=0;n<5;n++)pipe(wrist-fore*(.059-n*.008),wrist-fore*(.057-n*.008),.041-n*.00114,fabric.scale(.95),20);
 form({wrist-fore*.042,hinge,wrist,wrist+f*.018,wrist+f*.036},{.029,.026,.025,.028,.029},flesh,r,.68,18,12);
 auto q=place(wrist,r*k,b*k,f*k);
 drawDigits(hand);F=q;
}

void camera(){
 exposure=.68;shift=0;
 float x=-.119,y=1.246,d=.51,side=.04;
 if(frame<(2*34)){d=.494+.31*ramp(1.45,2.78);x=-.151+.096*ramp(.83,2.4);side=-.075;}
 else if(frame<(2*49)){d=1.84+.33*ramp(2.83,4.05);x=0;side=.32;y=1.27;}
 else if(frame<(2*70)||(frame>=(2*218)&&frame<(2*242))){
  V at(-.31,1.591,-.881);target=at+X*(frame>=(2*218)?.055:.034);
  eye=at+V(.43,.018,-.614)*(frame>=(2*218)?1.08:1);
  exposure=1.18;fov=frame>=(2*218)?.96:.76;return;
 }else if(frame<(2*100)){x=.11;y=1.315;side=-.146;d=.72;}
 else if(frame<(2*119)){x=.017-.204*ramp(8.48,10.06);y=1.326;side=.074;d=1.068;}
 else if(frame<(2*151)){V p=path(t,2);x=p.x+.072;y=p.y-.052;side=-.173;d=.69;}
 else if(frame<(2*177)){d=1.63;side=.391;x=.02;y=1.3;}
 else if(frame<(2*218)){d=1.72;side=-.203;x=.013;y=1.295;}
 else{x=.53;d=.91;side=.072;y=1.283;}
 target={x,y,wall};eye=target+V(side,.044,d);fov=.96;
}

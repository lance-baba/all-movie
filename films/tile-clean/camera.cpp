void camera(){
 exposure=.68;shift=0;
 float x=-.119,y=1.246,d=.51,side=.04;
 if(frame<(2*34)){d=.494+.31*ramp(1.45,2.78);x=-.151+.096*ramp(.83,2.4);side=-.075;}
 else if(frame<(2*49)){d=1.84+.33*ramp(2.83,4.05);x=0;side=.32;y=1.27;}
 else if((frame>=188&&frame<200)||frame<(2*70)||(frame>=(2*218)&&frame<(2*242))){
  V at(-.31,1.591,-.881);target=at+X*(frame>=(2*218)?.055:.034);
  eye=at+V(.43,.018,-.614)*(frame>=(2*218)?1.08:1);
  exposure=1.18;fov=frame>=(2*218)?.96:.76;return;
 }else if(frame<(2*100)){x=.1;y=1.315-.09*ramp(7.1,7.55);side=-.1;d=.84;}
 else if(frame<(2*119)){x=.017-.204*ramp(8.48,10.06);y=1.326;side=.074;d=1.068;}
 else if(frame<(2*151)){V p=path(t,2);x=p.x+.072;y=p.y-.052;side=-.173;d=.69;}
 else if(frame<(2*177)){V p=path(t,2);d=1.04;side=-.16;x=.115+.94*p.x;y=1.21-.065*ramp(12.6,13.54);}
 else if(frame<(2*218)){d=1.13+.59*ramp(16.51,17.5);side=-.24;x=.065+.85*path(t,3).x*(1-ramp(16.53,17.5));y=1.295;}
 else{x=.53;d=.91;side=.072;y=1.283;}
 target={x,y,wall};eye=target+V(side,.044,d);fov=.96;
}

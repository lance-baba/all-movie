void camera(){
 target={-.105,1.134,.31};eye={-.14,1.175,1.17};fov=.397;
 if(t<3)return;
 if(t<5.5){target.x+=.06*ramp(4,5.4);fov=.45+.27*ramp(4.32,5.48);return;}
 if(t<7||t>=16&&t<17.833){target={-.06,1.583,.206};eye={-.21,1.495,1.33};fov=.521;return;}
 if(t<12.5){
  if(tearing()){target={-.106,1.26,.51};eye={-.16,1.34,1.34};fov=.532;return;}
  target={-.051,1.121,.354};eye={-.22,1.195,1.33};fov=.559;return;
 }
 if(t<13.5){target={-.06,1.302,.32};eye={.12,1.34,2.14};fov=.604;return;}
 if(t<16){eye={-.425,.325,1.602};target={-.336,.249,.638};fov=1.07-.28*ramp(13.53,15.86);return;}
 if(t<19){eye={.29,1.086,3.611};target={-.149,.841-.193*ramp(17.86,19),.301};fov=.72-.18*ramp(17.86,19);return;}
 float focus=ramp(19.85,20.52);
 target={-.049,1.561,.33+.15*focus};eye={-.026,1.583,1.58};fov=.666-.089*focus;
}

void camera(){
 if(clockTime<.5){
  float push=cue(-.67,.32);
  eye={-.241,1.29,1.361};target={-.118+.054*push,1.168-.037*push,.361};fov=.687-.133*push;return;
 }
 if(clockTime<1.5){eye={.012,1.564,1.426};target={-.062,1.559,.286};fov=.602;return;}
 if(embrace()){
  if(clockTime<20.6666){
   float rise=cue(19.38,20.06);
   eye={.21,1.51,1.68};target={-.104,1.403-.133*(1-rise),.38};fov=.813-.135*rise;
  }else if(clockTime<21.75){
   eye={-.34,1.487,1.14};target={-.167,1.345,.334};fov=.485;
  }else{
   eye={.036,1.537,1.171};target={-.061,1.589,.268};fov=.585;
  }
  return;
 }
 target={-.105,1.134,.31};eye={-.14,1.175,1.17};fov=.397;
 if(t>=2.25&&t<3){
  target={-.06,1.14,.48};eye={.08,1.28,1.185};fov=.66;return;
 }
 if(clockTime>=7&&clockTime<9){
  target={-.084+.061*rampBridge(8.2,8.9),1.202-.085*rampBridge(8.54,9),.388};eye={-.066,1.19,1.38};fov=1.194-.52*rampBridge(8.54,9);return;
 }
 if(t<3)return;
 if(t<6){target.x+=.045*ramp(4.6,5.96);fov=.454+.146*ramp(4.92,5.99);return;}
 if(t<7||t>=16&&t<17.833){target={-.06,1.583,.206};eye={-.21,1.495,1.33};fov=.521;return;}
 if(t<12.5){
  if(tearing()){target={-.106,1.26,.51};eye={-.16,1.34,1.34};fov=.532;return;}
  target={-.051,1.121,.354};eye={-.22,1.195,1.33};fov=.559;return;
 }
 if(t<13.5){target={-.06,1.302,.32};eye={.12,1.34,2.14};fov=.604;return;}
 if(t<16){eye={-.44,.387,1.411};target={-.35,.272,.692};fov=.89-.189*ramp(13.53,15.86);return;}
 if(t<19){float down=ramp(17.84,18.94);
  eye={.29,.975,2.55};target={-.189,.86-.36*down+.29*pickup(),.401};fov=.97-.255*down;return;}
 float focus=ramp(19.85,20.52);
 target={-.049,1.561,.33+.15*focus};eye={-.026,1.583,1.58};fov=.666-.089*focus;
}

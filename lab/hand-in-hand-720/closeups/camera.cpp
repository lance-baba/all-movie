void lens(){
 shift=0;exposure=.764;
 auto shotAt=[](V p,V offset,float width){
  eye=p+offset;target=p;fov=atanf(width*.5/offset.len())*360/PI;
 };
 if(shot<18){
  float out=go(5,17);
  shotAt(red+V(.015+.457*out,-.055+.169*out,0),V(.097,.115,.699+1.365*out),.267+1.026*out);
 }else if(shot<36||shot>=55&&shot<66||shot>=223&&shot<237){
  V a=body(true)+V(-.016,1.586,.074);
  shotAt(a,V(-.267,.027,.87),shot<36?.519-.068*go(18,34):.398);
 }else if(shot<55)shotAt(V(.045,.914,1.124),V(.038,.297,.92),.439-.077*go(37,53));
 else if(shot<86)shotAt(grip+V(-.012,-.060,0),V(.02,.083,.623),.334+.091*go(72,85));
 else if(shot<116)shotAt(grip+V(-.047+.082*go(95,101),-.14,0),V(.021,.028,.721),.334);
 else if(shot<131)shotAt(grip+V(.027,-.105,0),V(-.055,.105,.983),.373+.219*go(120,130));
 else if(shot<147)shotAt({-.013,1.058,.88},V(-.204,.141,2.278),1.347-.062*go(132,147));
 else if(shot>=159&&shot<178||shot>=198&&shot<253){
  V a=body(false)+V(.019,1.606,.073);
  shotAt(a,V(.273,.056,.907),shot<147?.532:shot>=237?.389:.433);
 }else if(shot<159)shotAt(wifePalm+V(-.046,0,0),V(-.026,.185,.732),.341);
 else if(shot>=253)shotAt({-.024,1.104,.828},V(-.13,.27,2.337),1.294);
 else shotAt(boyPalm+V(.036,.032,0),V(.044,.372,.657),shot>=253?.453:.37-.076*go(178,193));
}

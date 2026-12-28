// All animation is in seconds. Screen right is +X, lens side is +Z.
float bump(float a,float w){return beat(a,w);}
float on(float a,float b,float c,float d){return S(a,b)-S(c,d);}
V blend(V a,V b,float p,float rise=0){return mix(a,b,p)+Y*(4*p*(1-p)*rise);}
V arcline(V from,V to,float a,float b,float dy=0){return blend(from,to,S(a,b),dy);}
float phase(float a,float b,float ramp){
 // Integrate a trapezoidal speed. The working part of a turn is constant speed.
 float x=clamp(t-a,0.f,b-a),len=b-a;
 if(x<ramp)return x*x/(2*ramp*(len-ramp));
 if(x>len-ramp)return 1-(len-x)*(len-x)/(2*ramp*(len-ramp));
 return (x-.5f*ramp)/(len-ramp);
}
const V redDock(-.273,.058,.084),limeDock(.356,.058,.083),testPiece(.031,.025,.198);
const float heightAxis=.18f;
V carriage(){
 float u=S(50.41,54.06),v=beat(61.86,.27),press=S(65.32,65.71);
 return V(.69*(1-u)+.034*S(61.25,61.74)-.034*S(62.22,62.89)+.003*v,.003*(1-press)+.139*4*u*(1-u),-.048+.02*v-.024*4*u*(1-u));
}
float cranks(bool red){return red?4.65*phase(129.22,133.66,.36)+13.35*phase(134.11,146.22,.61):
  10.7*phase(80.95,89.01,.46)+2.8*phase(89.07,92.33,.36)+4.5*phase(92.71,96.36,.44);}
float advance(){return clamp((cranks(false)+cranks(true))/18.f-S(101.41,102.39),0.f,1.f);}
float rotation(){return (cranks(false)+cranks(true))*TAU+.51f*on(61.18,61.61,62.28,62.7);}
V spindle(){return carriage()+V(-.056+.15*advance(),heightAxis,0);}
V gripLoc(){return spindle()+V(-.324,.077*cosf(rotation()),.077*sinf(rotation()));}
V leverTip(){float a=1.14-1.06*S(65.32,65.71);return carriage()+V(-.102+.095*cosf(a),.046+.095*sinf(a),.068);}
float knife(){return S(106.07,106.89);}
V tiltHandle(){float a=(1-knife())*1.55;return carriage()+V(.044,.074+.065*cosf(a)-.047*sinf(a),.065*sinf(a)+.047*cosf(a));}
float greenOffer(){return on(8.79,9.39,10.37,10.94)+on(13.28,14.02,16.69,17.42);}
V greenPos(){
 V p=blend(limeDock,V(.139,.413,-.071),greenOffer(),.046);
 p=p+V(-.238,.026,.008)*on(14.3,14.96,16.16,16.73)+Y*.013*beat(15.18,.19);
 p=blend(p,V(.125,.279,-.009),S(69.45,70.21),.041);
 p=blend(p,V(-.052,.273,-.049),S(70.68,71.37),.021);
 p=p+V(.018,.011,0)*beat(72.33,.25)+V(-.025,-.027,0)*S(73.7,74.12);
 p=blend(p,spindle(),S(74.39,75.03),.015);
 p=blend(p,V(.217,.284,.017),S(98.8,99.43),.019);
 p=blend(p,limeDock-Y*.004,S(99.59,100.24),.04);
 p=blend(p,V(.067,.348,-.048),S(175.08,176.13),.061);
 p=blend(p,V(-.169,.375,-.056),S(178.07,178.66),.044);
 return p;
}
float showRed(){return on(.31,.95,5.74,6.43)+on(19.66,20.21,23.36,24.1)+on(28.73,29.26,35.54,36.36)+on(45.75,46.47,50.4,51.23);}
V redPos(){
 V p=blend(redDock,V(-.218,.374,-.078),showRed(),.035);
 p=p+V(-.081,.014,-.004)*on(.82,1.25,2.63,3.31)+V(.126,-.029,.103)*on(20.7,21.19,22.85,23.34)
  +V(.098,-.04,.074)*on(29.14,29.87,30.25,30.58)+V(-.069,.032,0)*beat(30.61,.23);
 p=p+X*(.009*sin(t*4.7)*showRed());
 p=blend(p,V(-.194,.265,-.068),S(118.54,119.36),.046);
 p=blend(p,V(-.038,.276,-.047),S(120,120.81),.01);
 p=blend(p,V(-.060,.265,-.048),S(122.5,123.14),.016);
 p=blend(p,spindle(),S(123.68,124.32),.007);
 return p;
}
float extension(){
 return .004*beat(153.19,.32)+.079*S(154.12,154.71)+.161*S(155.16,155.95)+.045*beat(156.16,.21)
   +.044*on(158.36,158.94,159.3,159.96)-.092*on(160.39,160.84,161.07,161.54)
   +.021*sin(15*t)*beat(161.63,1.07)-.083*on(164.21,164.8,166.1,166.71)-.24*S(169.45,170.35)+.004*sin(t*5)*span(156.2,169.2);
}
V ribbonAxis(){float a=1.537*S(152.06,153.73)+.069*sin(t*4)*span(154,170)-1.53*S(170.47,171.42);return V(cosf(a),sinf(a),0);}
V ribbonCentre(){
 V p=arcline(spindle(),V(.214,.231,-.047),148.42,149.08,.033);
 p=blend(p,V(.215,.349,-.056),S(150.58,151.35),.052);
 p=blend(p,V(.047,.360,-.046),S(152.33,153.68),.018);
 p=p+V(-.052,.014,.017)*S(154,155.86)+V(.017*sin(t*3),.011*sin(5*t),.013*cos(t*4))*span(155,169);
 p=blend(p,V(.231,.226,-.014),S(169.48,170.5));
 p=p+V(0,.047,-.078)*on(152.75,154.75,169.2,170.27);
 return blend(p,V(.226,.064,.16),S(170.69,171.67),.014);
}
V coilEnd(float s){return ribbonCentre()+ribbonAxis()*(s*(.037+.5*extension()));}
// Draw one slice to the edge, lift, show its face, then show its thickness.
V samplePos(){
 float lift=on(38.32,39.05,42.06,42.79);
 V rim=testPiece-X*(.030*on(38.06,38.28,42.82,43.03));
 return blend(rim,V(-.069,.217,-.021),lift,.035);
}
float sampleTilt(){
 return 1.24*on(38.35,39.11,42.04,42.76)-.64*on(40.41,41.19,41.53,42.01);
}

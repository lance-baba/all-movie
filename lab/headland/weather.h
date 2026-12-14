// Rain, canopy, aerosol optical depth and solar visibility have separate curves.
// All cameras sample one global second clock. Endpoints are used for controls.
float tmFilm=0,rain=0,squall=0,clearing=0,flash=0,blink[2],seaFog;
float pulse(float t,float start,float duration=.356f){
 return remap(start,start+.044,t)*remap(start+duration,start+duration-.119,t);
}
float three(float t,float a){
 return pulse(t,a)+pulse(t,a+.776)+pulse(t,a+1.552);
}
void weather(float raw){
 tmFilm=raw;
 float t=flags&16?4.2f:raw;
 rain=(flags&256)?0:remap(19.8,11.6,t);
 clearing=remap(16.8,23.45,t);
 squall=remap(19,7,t);
 solarShare=.056f+.89f*remap(15.4,23.82,t);
 seaFog=.00287+.0637*remap(23.44,17.35,t);
 flash=pulse(t,.062,.224)*.46f+pulse(t,.31,.344)*.28f+pulse(t,4.45,.32)*.74f+pulse(t,4.77,.16)*.25f+pulse(t,12.47,.4)*.31f;
 blink[0]=three(raw,.195)+pulse(raw,3.767,1.637)+pulse(raw,9.09,.714)+pulse(raw,17.84,1.119)+pulse(raw,27.64,1.67);
 blink[1]=three(raw,10.125)+pulse(raw,21.144,1.15)+three(raw,23.49)+pulse(raw,27.64,1.67);
 if(flags&64)blink[0]=blink[1]=0;
}
V lightTint(1,.465,.118);
// All distances below the cloud field are in metres.
#include "front.h"

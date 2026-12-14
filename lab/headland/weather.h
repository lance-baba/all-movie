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
V hazeTint(V d){
 float glow=powf(sat(d.dot(sun)),8);
 V fog=mix(V(.162,.257,.343),V(.526,.587,.644),clearing);
 return fog+(V(.077,.106,.124)+V(1,.593,.233)*clearing*.79)*glow+V(.312,.398,.507)*flash;
}
V skyLayer(V d){
 float h=max(d.y,0.f),mu=sat(sun.dot(d));
 V line=hazeTint(d);
 V a=d*(3.26f/(h+.145f))+V(12+.082*tmFilm,7.9,-5+.029*tmFilm);
 a.y=a.y*.31f+tmFilm*.009f;
 float w=fbm(a*.533f,5);
 float cap=fbm(a*1.385f+V(3,w*2,0),5);
 float clouds=sat(.66f*w+.47f*cap+.056f*noise(a*7.32f));
 float edge=remap(.287,.743,clouds);
 float rim=remap(.494,.68,clouds)-remap(.684,.788,clouds);
 V storm=mix(V(.173,.261,.372),V(.035,.072,.115),edge);
 V nimbus=mix(V(.393,.505,.605),V(.108,.159,.222),edge);
 V gap=mix(V(.513,.926,1.51),V(.052,.209,.43),remap(0,.735,h));
 float opening=remap(.614,.414,clouds-.052f*clearing);
 float disk=powf(mu,36);
 V gold=V(1,.549,.227)*(.405*powf(mu,6)+1.34*disk+1.96*powf(mu,350)+40*remap(.99986f,.999985f,mu));
 V c=mix(storm,mix(nimbus,gap,opening)+gold*(.298+opening+rim*.24f),clearing);
 c=c+V(.441,.523,.621)*(flash*(1.3f-.84f*edge));
 return mix(line,c,remap(mix(.126f,-.024f,clearing),mix(.282f,.149f,clearing),h));
}
V weatherAir(V col,V o,V d,float l){
 float opt=seaFog*max(0.f,l-3.5f);
 if(l>8){
  float t=min(l,153.f);
  V p=(o+d*(t*.682f))*V(.045,.157,.052)+V(tmFilm*.225,3,0);
  opt*=.894f+.307f*noise(p);
 }
 // Blowing sea mist gathers on the far bank while the near pier stays legible.
 opt*=.025f+.961f*remap(38,79,l);
 opt+=.0027f*squall*min(l,44.f);
 return mix(col,hazeTint(d),1-expf(-opt));
}

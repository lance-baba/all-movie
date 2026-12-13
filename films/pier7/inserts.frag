 // Per-shot optical effects after the inherited still lens.
 if(id==103){
  float meter=1.-smoothstep(.03,.14,length((q-vec2(.641,.356))*vec2(1.,1.65)));
  c+=vec3(.18,.075,.01)*meter*pow(abs(sin(17.*t)*cos(14.*t)),.6);
 }
 if(id==102){
  vec2 d=(q-vec2(.884,.458))*vec2(2.,1.);
  float l=length(d);
  float a=mod(atan(d.y,d.x)-t*2.5,6.283);
  c=mix(c,vec3(.016,.182,.129)+vec3(.08,.65,.34)*exp(-a*2.9)+.06*step(.94,fract(l*37.)),1.-smoothstep(.098,.115,l));
 }
 if(id==110)c*=.68+.92*exp(-abs(u-.26)*52.)+.61*exp(-abs(u-.34)*75.);
 if(id==126)c*=1.-.81*smoothstep(.64,.87,q.x);
 if(id==115 && t>112.){
  float power=smoothstep(112.77,113.11,t);
  vec2 d=(q-vec2(.59,.475))*vec2(1.94,1.);
  float r=length(d);
  float ribs=.6+.38*pow(abs(sin(q.y*43.+q.x*2.8)),5.);
  float mask=smoothstep(.043,.48,c.r);
  c+=vec3(1.5,.058,.018)*power*(mask*ribs+.51*exp(-r*2.5));
  c+=power*vec3(1.8,1.1,.38)*exp(-r*6.)*(.55+mask);
  c+=vec3(.41,.022,.009)*power*exp(-32.*abs(d.y));
 }
 if(id==127)c*=.54+.46*smoothstep(111.67,111.77,t);
 if(id==131 && t>120.) c+=vec3(.37,.022,.016)*smoothstep(.23,.8,q.x)*(.19+c.r)*(.77+.2*cos(t*2.));
 if(id==121){
  vec2 j=q*vec2(1.56,.63)+vec2(.015,t*.45);
  c+=vec3(.98,.87,.71)*spot(q,vec2(.58,.227),17.)*max(0.,noise(j)-.46)*.33;
 }
 if(id==130 || id==120 || id==122)c+=vec3(.09,.046,.016)*spot(q,vec2(.69,.28),6.)*sin(2.7*u);

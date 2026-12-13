in vec2 uv;
uniform float t,r;
uniform int part;
uniform sampler2D vapor;
out vec4 color;
float noise(vec2 q){return texture(vapor,q).r;}
float dot1(float x,float a){return 1.-smoothstep(a-.69,a+.79,x);}
float h(float x){return fract(52.98*fract(dot(x*vec2(1.,342.),vec2(.06711,.005837))));}
float line(vec2 v,vec2 a,vec2 b,float w){
 vec2 p=v-a;vec2 d=b-a;
 return dot1(length(p-d*clamp(dot(p,d)/dot(d,d),0.,1.)),w);
}
float grid(vec2 p,float w){
 vec2 a=abs(fract(p/w+.5)-.5);
 return dot1(min(a.x,a.y)*w,.45);
}
void main(){
 vec2 p=uv*vec2(960.,480.);
 vec2 d=p-vec2(480.,234.);
 float len=length(d);
 float a=atan(d.y,d.x);
 float v=noise(uv*vec2(.7,.4));
 vec3 ice=vec3(.31,.85,.74),warm=vec3(1.,.77,.45);
 vec3 c=vec3(.012,.049,.058)+vec3(.022,.086,.12)*v;
 if(part==1){
  float arc=mod(t*1.84-a,6.28318);
  float edge=dot1(len,290.);
  float land=abs(v+.21*noise(uv*2.)+.0017*abs(d.x))*.68;
  float coast=smoothstep(.69,.75,land)*smoothstep(124.,177.,abs(d.x));
  float scale=pow(abs(cos(len*3.1416/59.)),250.);
  float sub=pow(abs(cos(a*6.)),max(1.,len*len*.003));
  float shine=exp(-arc*1.94);
  c+=ice*edge*(.19*scale+.084*sub+.032*grid(p,24.)+.035+shine*(.43+.17*v)+coast*(.53+shine)+.52*dot1(len*arc,1.));
  c+=ice*(.51*dot1(len,5.)+.24*exp(-len*.08));
  c*=.23+.77*edge;
 }else if(part==2){
  float shore=d.x+217.*v+.50*d.y;
  float contour=pow(abs(cos((shore+d.y*.41)*.047)),12.);
  c+=ice*(.06*grid(p,27.)+.09*contour+.32*smoothstep(406.,413.,shore));
  vec2 pt=vec2(181.,301.),end=vec2(682.,240.);
  vec2 dest=mix(pt,end,smoothstep(.018,.79,r));
  c+=ice*line(p,pt,vec2(717.,117.),1.4)*step(.43,fract(p.x*.052));
  c+=vec3(.88,.35,.22)*line(p,vec2(654.,185.),vec2(753.,371.),6.);
  c+=warm*(line(p,pt,dest,1.8)+dot1(length(p-dest),5.)+.37*dot1(abs(length(p-dest)-13.),1.));
  c+=vec3(.7,.18,.05)*smoothstep(.65,.8,r)*exp(-length(p-end)*.034);
  c+=ice*dot1(length(p-vec2(717.,117.)),7.);
 }else{
  float pulse=exp(-fract(t)*5.);
  float tick=step(.43,cos(a*60.));
  c+=ice*(.055*grid(p,30.)+.32*tick*dot1(abs(len-166.),5.)+.4*dot1(abs(len-177.),.43));
  c+=warm*.86*dot1(abs(len-178.),2.)*step(mod(a+1.571,6.28318),6.28318*fract(t/60.));
  c+=vec3(.22,.081,.034)*pulse*exp(-len*.008);
 }
 c*=.99-.74*dot(uv-.5,uv-.5);
 c+=.019*(h(dot(floor(p),vec2(43.,71.))+floor(t*24.))-.5);
 c*=.954+.046*sin(p.y*3.14159+1.);
 color=vec4(c,1.);
}

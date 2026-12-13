in vec2 uv;out vec4 color;
uniform sampler2D plate;
uniform int part;uniform float r;
float sat(float x){return clamp(x,0.,1.);}
float disk(float d,float a){return 1.-smoothstep(a-.8,a+.8,d);}
vec3 honey=vec3(1.,.77,.43);
float stroke(float d,float width){return disk(abs(d),width);}
void main(){
 vec2 p=uv*vec2(960.,480.);
 vec3 c=texture(plate,uv).rgb*vec3(.82,.91,1.)*(.91-.81*dot(uv-.5,uv-.5));
 float u=smoothstep(.045,.76,r);
 if(part==4){
  vec2 v=(p-vec2(458,244))*vec2(.78,1.52);float d=length(v);
  float phase=atan(v.y,v.x);
  float rad=mix(11.,171.,u);
  c+=honey*(disk(d,rad)*.094+stroke(d-rad,1.45)*.78+.75*disk(d,9.)+stroke(d-18.,1.)*.53);
  for(int i=0;i<4;i++){
   float k=float(i);
   vec2 dir=vec2(cos(k*1.64+.56),sin(k*1.64+.56));
   float len=dot(v,dir);float side=length(v-dir*len);
   c+=honey*(disk(side,1.45)*smoothstep(16.,23.,len)*disk(len,rad*.84)*.73+disk(length(v-dir*rad*.84),5.)*.85);
  }
 }else{
  bool second=part==2;bool camp=part==3;
  float x1=camp?227.:139.,x2=camp?733.:459.,x3=789.;
  float y1=camp?289.:302.,y2=camp?163.:231.,y3=154.;
  float f=sat((p.x-x1)/(x2-x1)),g=sat((p.x-x2)/(x3-x2));
  float h=mix(y1,y2,smoothstep(0.,1.,f))+(y3-y2)*smoothstep(0.,1.,g);
  float limit=camp?mix(x1,x2,u):second?mix(x2,x3,u):mix(x1,x2,u);
  float dash=(camp||p.x>x2)?smoothstep(-.33,.06,sin((p.x-(camp?x1:x2))*.27)):1.;
  float line=stroke(p.y-h,1.65)*step(x1,p.x)*step(p.x,limit)*dash;
  c+=honey*line;
  for(int j=0;j<3;j++){
   if(j==2&&!second)break;
   vec2 q=vec2(j==0?x1:j==1?x2:x3,j==0?y1:j==1?y2:y3);
   bool planned=j==2||(camp&&j==1);
   float fade=j==0||(second&&j==1)?1.:smoothstep(.46,.72,r);
   float d=length(p-q);
   c+=honey*(disk(d,6.5)*(planned?0.:1.)+stroke(d-12.,1.45)+.11*disk(d,23.))*fade;
  }
 }
 color=vec4(c,1.);
}

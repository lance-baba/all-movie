#version 330
in vec3 pos,normal,tint;
in float material;
uniform float clock,mirror,f,storm;
uniform mat3 cam,rot;
uniform vec3 eye,ship;
uniform int group;
uniform sampler2D noiseTex;
out vec3 P,N,C;
out float mat;
float wave(vec2 q){
 float a=textureLod(noiseTex,q*vec2(.023,.046)-clock*vec2(.036,.011),1.).r-.5;
 float b=textureLod(noiseTex,q*vec2(.059,.12)+clock*vec2(-.06,.015),2.).r-.5;
 return storm*(.52*a+.184*b+.063*sin(q.x*1.7-clock*2.4+sin(q.y*.75-clock*.8)));
}
void main(){
 P=pos;N=normal;C=tint;mat=material;
 if(group==1){P=ship+rot*P;N=rot*N;}
 if(group==2){
  vec2 q=P.xz;P.y=wave(q);
  N=normalize(vec3(P.y-wave(q+vec2(.14,0)),.14,P.y-wave(q+vec2(0,.14))));
 }
 if(group==3){
  gl_Position=vec4(pos.xy,.999999,1.);
  P=eye+cam*vec3(2.*pos.x,-pos.y,f)*300.;
  return;
 }
 vec3 a=(P*vec3(1.,mirror,1.)-eye)*cam;
 float near=.018,far=400.;
 gl_Position=vec4(a.x*.5*f,-a.y*f,(a.z*(far+near)-2.*near*far)/(far-near),a.z);
}

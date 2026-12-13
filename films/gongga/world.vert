#version 330
uniform mat3 cam;
uniform float f,t,motion;
uniform vec3 eye;
uniform int mode,sky;
uniform sampler2D noiseTex;
in vec3 pos,normal;
in vec4 param;
out vec3 P,N;
out vec4 data;
float field(vec2 q){return textureLod(noiseTex,q,0.).r;}
void main(){
 vec3 p=pos; N=normal; data=param;
 if(sky==1){
   gl_Position=vec4(p.xy,.999999,1);
   P=eye+cam*vec3(2.*p.x,-p.y,f)*40000.;
   return;
 }
 float clock=t*motion;
 if(param.z==7.){
   float a=param.x;
   p.y+=a*(.071*sin(11.*a-clock*14.)+.039*cos(clock*9.-a*4.)+.068);
   p.z+=.037*sin(clock*6.-a*8.)*a;
 }
 if(param.z==9.)p.y+=.023*sin(6.*p.z+5.*p.x-clock*6.2)*param.x*(1.-param.x)*4.*p.y;
 if(param.z==8.){
   vec2 q=p.xz*vec2(.16,.083)-vec2(0.,clock*.2);
   float l=textureLod(noiseTex,q,4.).r+.5*textureLod(noiseTex,2.75*q+clock*vec2(.016,.21),4.).r+.16*textureLod(noiseTex,q*6.84,4.).r;
   p.y=.052+.016*sin(9.*p.z-16.*clock+p.x*5.)+.13*(l-.8)+.039*cos(5.*p.z+1.2)*abs(p.x);
   data.w=l;
 }
 P=p;
 vec3 a=(p-eye)*cam;
 float near=mode<=2?8.:.018,far=mode<=2?57000.:50.;
 gl_Position=vec4(a.x*.5*f,-a.y*f,(a.z*(far+near)-2.*near*far)/(far-near),a.z);
}

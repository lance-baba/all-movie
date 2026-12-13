in vec2 grid;
uniform sampler2D heightmap;
uniform int id;
uniform float u;
out vec3 ground;
out vec3 norm;
out float haze;
float h(vec2 pos){return texture(heightmap,pos).r;}
void main(){
 vec2 d=vec2(1./512.,0);
 float z=h(grid);
 norm=normalize(vec3(h(grid-d)-h(grid+d),h(grid-d.yx)-h(grid+d.yx),132.));
 ground=vec3(grid,z);
 vec2 loc=id==1?vec2(.473,.438-u*.078):id==2?vec2(.337+.063*u,.485):vec2(.40,.474+.052*u);
 float a=id==1?.17-.28*u:id==2?-.76+.29*u:1.34-.23*u;
 float pitch=id==1?.8-.24*u:id==2?.49:.53+.28*u;
 float zoom=id==1?3.0+.84*u:id==2?4.6-.4*u:4.1-.68*u;
 vec2 p=mat2(cos(a),sin(a),-sin(a),cos(a))*(grid-loc);
 float dz=(z-4900.)/33800.;
 float dep=p.y*cos(pitch)+dz*sin(pitch);
 float w=1.-dep*1.21;
 haze=clamp(.3-dep*1.8,0.,1.);
 gl_Position=vec4(p.x*zoom,(p.y*sin(pitch)-dz*cos(pitch))*zoom*2.13,-dep,w);
}

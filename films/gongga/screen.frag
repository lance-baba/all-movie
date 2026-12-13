#version 330
in vec2 v;
out vec4 color;
uniform sampler2D hdr,depth;uniform mat3 cam,nextCam;uniform vec3 delta;uniform float f;uniform int farView;
uniform float t,wet,fade;
uniform vec4 tone;
float hash(vec2 p){return fract(52.982*fract(dot(p,vec2(.06711,.005837))));}
float rain(vec2 p,float k){
 p.x-=.19*p.y;
 p*=vec2(98.,7.)/k;p.y-=t*16.;
 vec2 a=floor(p);
 float h=hash(a);
 vec2 b=fract(p)-.5-.68*(vec2(h,hash(a+3.))-.5);
 b.y*=.079;
 return (1.-smoothstep(.0001,.039*k,length(b)))*h;
}
void main(){
 float z=texture(depth,v).r;
 float near=farView==1?8.:.018,far=farView==1?57000.:50.;
 float dist=near*far/(far-z*(far-near));
 vec3 view=vec3((v-.5)*vec2(4.,-2.)/f,1.);
 vec3 n=(cam*view*dist+delta)*nextCam;
 vec2 blur=clamp(n.xy/n.z*f*vec2(.25,-.5)+.5-v,vec2(-.009),vec2(.009))*.71;
 vec3 c=(texture(hdr,v-blur).rgb+texture(hdr,v+blur).rgb+texture(hdr,v).rgb)/3.;
 vec2 d=vec2(.003,.006);
 vec3 b=(texture(hdr,v+d).rgb+texture(hdr,v-d).rgb+texture(hdr,v+vec2(d.x,-d.y)).rgb+texture(hdr,v+vec2(-d.x,d.y)).rgb)*.25;
 c=(c+max(b-.69,0.)*tone.x)*(.96-tone.y*dot(v-.5,v-.5));
 c=max(c-.005*smoothstep(vec3(.005),vec3(.04),c),0.);
 c=c*(2.18*c+.18)/(c*(2.16*c+1.16)+.21);
 c=pow(c,vec3(.50)+.02*smoothstep(vec3(.005),vec3(.05),c));
 c=mix(c,vec3(dot(c,vec3(.27,.61,.12))),tone.w);
 c+=mix(vec3(.012,.017,.023),vec3(-.008,.011,.022),smoothstep(vec3(.02),vec3(.25),c))*(1.-c);
 if(wet>0.)c+=wet*vec3(.65,.82,.91)*(.38*rain(v,.81)+.26*rain(v+.41,1.26)+.25*rain(v+.738,1.67));
 c+=(hash(gl_FragCoord.xy+floor(t*12.))-.5)*tone.z;
 color=vec4(c*fade,1.);
}

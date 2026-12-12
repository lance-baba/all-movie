// Optical finish from identity/lens.inc used by minute/render.py, with metric depth.
import * as T from 'three'
export function finish(renderer,buffer){
const w=buffer.width,h=buffer.height
const quad=new T.OrthographicCamera(-1,1,1,-1,0,1),screen=new T.Scene()
const fx=new T.ShaderMaterial({
 uniforms:{pic:{value:buffer.texture},dep:{value:buffer.depthTexture},focus:{value:0},t:{value:0},light:{value:0},exposure:{value:1},near:{value:.05},far:{value:700}},
 vertexShader:'varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,0.,1.);}',
 fragmentShader:`varying vec2 v;uniform sampler2D pic,dep;uniform float focus,t,light,exposure,near,far;
 vec3 col(vec2 p){return texture2D(pic,p).rgb;}
 float depth(vec2 p){return near*far/(far-texture2D(dep,p).r*(far-near));}
 void main(){
 vec2 px=1./vec2(${w}.,${h}.);
 float z=depth(v);
 float noise=fract(52.982*fract(dot(gl_FragCoord.xy+fract(t*15.),vec2(.06711,.005837))));
 float rad=min(10.,max(0.,abs(1.-focus/z)*9./focus-.66));
 vec3 c=col(v);
 if(rad>.29){
    vec3 sum=c;
    for(int i=0;i<16;i++){
     float k=float(i)+.5;
     vec2 o=vec2(cos(k*2.4),sin(k*2.4))*sqrt(k/16.);
     sum+=col(v+o*px*rad);
    }
    c=mix(c,sum/17.,smoothstep(.29,1.3,rad));
 }
 vec2 dist=v-.5;
 c*=1.-.71*dot(dist,dist);
 c+=light*vec3(.44,.54,.72)*(.15+v.x);
 // Photographic highlight shoulder and cooler shadows in linear light.
 c=max(vec3(0.),c*exposure);
 c=(c*(2.05*c+.18))/(c*(1.94*c+1.07)+.204);
 c=pow(clamp(c,0.,1.),vec3(.525));
 float l=dot(c,vec3(.27,.61,.12));
 c=mix(vec3(l),c,.88);
 c+=vec3(.006,.031,.046)*pow(1.-l,2.)+vec3(.022,.007,-.011)*l;
 gl_FragColor=vec4(c+.014*(noise-.5),1.);
 }`})
screen.add(new T.Mesh(new T.PlaneGeometry(2,2),fx))

return function expose(camera,subjectDistance,time,exposure){
 const u=fx.uniforms
 u.near.value=camera.near;u.far.value=camera.far
 u.focus.value=subjectDistance;u.t.value=time;u.exposure.value=exposure
 renderer.setRenderTarget(null)
 renderer.render(screen,quad)
}
}

import * as T from 'three'
// All dimensions in meters. Reflect the same scene at the same instant.
// The water pass samples the mirrored HDR target before applying the lens.
const functions=`
uniform float time,wind;
uniform sampler2D grain;
varying vec3 P;
float n(vec2 x){return texture2D(grain,x/256.).r;}
float fb(vec2 p){
 mat2 m=mat2(1.71,1.23,-1.23,1.71);
 return .53*n(p)+.27*n(m*p)+.13*n(m*m*p)+.07*n(m*m*m*p);
}`
export function weather(scene,mirror,look){
 let seed=413
 const data=Uint8Array.from({length:256*256},()=>((seed=seed*16807%2147483647)%256))
 const tex=new T.DataTexture(data,256,256,T.RedFormat)
 tex.wrapS=tex.wrapT=T.RepeatWrapping;tex.magFilter=tex.minFilter=T.LinearFilter;tex.needsUpdate=true
 const uniforms={grain:{value:tex},time:{value:0},wind:{value:look.wind},reflected:{value:mirror.texture},
 size:{value:new T.Vector2(mirror.width,mirror.height)},horizon:{value:new T.Color(look.fog)},sun:{value:new T.Vector3(...look.sun).normalize()},
 sky:{value:new T.Color(look.sky)},glint:{value:new T.Color(look.glint)},wake:{value:new T.Vector3()}}
 function surface(geo,frag){
  const mat=new T.ShaderMaterial({uniforms,side:T.DoubleSide,
    vertexShader:'varying vec3 P;void main(){P=(modelMatrix*vec4(position,1.)).xyz;gl_Position=projectionMatrix*viewMatrix*vec4(P,1.);}',
    fragmentShader:functions+frag})
  const obj=new T.Mesh(geo,mat);scene.add(obj);return obj
 }
 surface(new T.SphereGeometry(440,40,20),`
 uniform vec3 sky,horizon,sun,glint;
 void main(){
  vec3 d=normalize(P-cameraPosition);
  float y=max(d.y,0.);
  vec2 uv=d.xz/(y+.085)*2.+time*.041;
  float v=fb(uv+2.*fb(uv*.89))+fb(uv*3.1)*.24;
  float a=length(d-sun);
  vec3 c=mix(horizon,sky,1.-exp(-y*5.5));
  c*=mix(1.,.31,smoothstep(.39,.82,v)*smoothstep(.0,.13,y));
  c+=glint*(.028/(a+.007)+4.*(1.-smoothstep(.021,.024,a)))*(1.-smoothstep(.53,.85,v));
  gl_FragColor=vec4(c,1.);
 }`)
 const water=surface(new T.PlaneGeometry(490,490),`
 uniform sampler2D reflected;
 uniform vec2 size;
 uniform vec3 horizon,wake;
 void main(){
  vec2 path=P.xz-wake.xy;
  float x=cos(wake.z)*path.x-sin(wake.z)*path.y;
  float z=sin(wake.z)*path.x+cos(wake.z)*path.y;
  float aft=max(0.,2.1-x);
  float k=abs(z)-.42-.235*aft;
  float froth=exp(-abs(k)*7.-aft*.29)*smoothstep(.1,1.1,aft);
  vec2 p=P.xz*vec2(2.2,6.);
  float w=fb(p*.39+vec2(-time*.86,time*.43));
  float b=fb(p*1.9+vec2(time,2.*time)+w*4.);
  float fine=fb(p*5.+b*3.-time*2.);
  float d=length(P-cameraPosition),g=abs(normalize(P-cameraPosition).y);
  vec2 distort=vec2(w+b-1.,b*1.45+.44*w+fine*.64-1.265);
  vec2 uv=gl_FragCoord.xy/size;
  uv+=distort*vec2(.049,.119)*wind*min(1.,17./d);
  vec2 off=vec2(.0008,.0026)*(1.+fine*2.);
  vec3 refl=texture2D(reflected,uv).rgb*.46;
  for(int i=1;i<=3;i++)refl+=.09*(texture2D(reflected,uv+float(i)*off).rgb+texture2D(reflected,uv-float(i)*off).rgb);
  float fres=.14+.72*pow(1.-g,4.);
  vec3 c=refl*fres+horizon*.09*(.44+b);
  c*=1.-.63*exp(-abs(z)*1.62-abs(x)*.32);
  c+=vec3(.38,.58,.65)*froth*smoothstep(.24,.79,fine)*(.5+w);
  c=mix(c,horizon,1.-exp(-max(d-24.,0.)*.009));
  gl_FragColor=vec4(c,1.);
 }`)
 water.rotation.x=-Math.PI/2
 return function reflect(renderer,camera,t,subject){
  uniforms.time.value=t
  uniforms.wake.value.set(subject.position.x,subject.position.z,subject.rotation.y)
  water.visible=false
  scene.scale.y=-1
  renderer.setRenderTarget(mirror)
  renderer.render(scene,camera)
  scene.scale.y=1
  water.visible=true
 }
}

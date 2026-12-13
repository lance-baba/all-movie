import * as T from './three.js'
import {illumination} from './illumination.js'
export function weather(id,U,seed){
 const rain=id==='fuel',locations=[],phases=[]
 const rnd=()=>((seed=seed*16807%2147483647)/2147483647)
 const n=rain?10200:1690
 for(let i=0;i<n;i++){
  let x=(rnd()-.5)*(rain?32:16),z=(rnd()-.5)*31
  if(rain&&Math.abs(x)<7.1&&Math.abs(z)<4.54)continue
  const y=rnd(),a=rnd(),b=rnd()
  for(let k=0;k<2;k++){locations.push(x,y,z);phases.push(k,a,b)}
 }
 const geom=new T.BufferGeometry()
 geom.setAttribute('position',new T.Float32BufferAttribute(locations,3))
 geom.setAttribute('phase',new T.Float32BufferAttribute(phases,3))
 const obj=new T.LineSegments(geom,new T.ShaderMaterial({
 uniforms:U,depthWrite:false,transparent:true,blending:T.AdditiveBlending,
 vertexShader:`uniform float clock,sceneID;
 attribute vec3 phase;varying float intensity;
 uniform mat4 sunMatrix;uniform sampler2D sunMap;
 void main(){
  vec3 p=position;bool rain=sceneID==1.;
  if(rain){
   p.y=fract(p.y-clock*(.78+.37*phase.y))*9.+phase.x*(.085+.2*phase.z);p.x+=p.y*.103;
  }else{
   p.y*=6.;p.x+=sin(phase.z*20.+clock*.69)*.19;p.y+=sin(clock*.72+phase.y*14.)*.186+phase.x*.017;
  }
  vec4 v=viewMatrix*vec4(p,1.);
  vec3 q=(sunMatrix*vec4(p,1.)).xyz*.5+.5;
  float bright=step(q.z,texture2D(sunMap,q.xy).r);
  intensity=(rain?.13:.53*bright)*(.15+.85*phase.z)*smoothstep(.3,2.,-v.z)*(1.-smoothstep(9.,19.,-v.z));
  gl_Position=projectionMatrix*v;
 }`,fragmentShader:`varying float intensity;uniform float sceneID;void main(){gl_FragColor=vec4(sceneID==1.?vec3(.42,.61,.83):vec3(1.,.75,.38),intensity);}`}))
 obj.frustumCulled=false;return obj
}
export function airPass(U,source){
 return new T.Mesh(new T.PlaneGeometry(2,2),new T.ShaderMaterial({
 uniforms:{...U,surface:{value:source.texture},depth:{value:source.depthTexture}},
 vertexShader:`varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,0.,1.);}`,
 fragmentShader:`
 varying vec2 v;
 uniform sampler2D surface,depth,grain;
 uniform vec2 size;
 uniform vec3 eye,haze;
 uniform float density,air,contact,clock,focusDist,dof,particles;
 uniform mat4 inv;
 ${illumination}
 vec3 world(vec2 p){
  vec4 q=inv*vec4(p*2.-1.,texture2D(depth,p).r*2.-1.,1.);
  return q.xyz/q.w;
 }
 void main(){
  vec3 hit=world(v),dir=normalize(hit-eye);
  float dist=length(hit-eye);
  vec3 c=texture2D(surface,v).rgb;
  vec3 n=normalize(cross(dFdx(hit),dFdy(hit)));
  float jitter=fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.005837))));
  float ao=0.,weight=1.;
  float blur=min(7.,abs(1./max(dist,.22)-1./focusDist)*17.)*dof;
  for(int j=0;j<9;j++){
   float i=float(j)+jitter;
   vec2 unit=vec2(cos(2.4*i),sin(2.4*i))/size;
   vec3 p=world(v+unit*(1.5+i*1.69))-hit;float r=length(p);
   ao+=max(0.,dot(n,p)/max(.001,r)-.14)*(1.-smoothstep(.12,.67,r));
   if(blur>.43){
    vec2 uv=v+unit*blur*sqrt(i/9.);
    float z=length(world(uv)-eye);
    float k=dist>focusDist?step(dist*.76,z):1.;
    c+=texture2D(surface,uv).rgb*k;weight+=k;
   }
  }
  c*=max(.33,1.-contact*ao*.125)/weight;
  float fog=1.-exp(-min(45.,dist)*density);
  c=mix(c,haze,fog);
  float beam=0.,lamp=0.,mist=0.;
  const int samples=22;
  for(int i=0;i<samples;i++){
   vec3 p=eye+dir*min(dist,32.)*((float(i)+jitter)/float(samples));
   vec3 q=(sunMatrix*vec4(p,1.)).xyz*.5+.5;
   beam+=step(q.z-.00008,texture2D(sunMap,q.xy).r);
   vec3 r=p-spotPos;
   lamp+=spotCone(normalize(r))/(1.+dot(r,r));
   if(sceneID>1.5){
    vec3 d=p-vec3(-2.37,1.42,-2.69);
    float noise=texture2D(grain,(p.xz*3.+vec2(p.y*4.-clock*1.9,clock*.43))/512.).r;
    mist+=exp(-dot(d.xz,d.xz)*1.16-d.y*d.y*.37)*smoothstep(.28,.75,noise);
   }
  }
  c+=air*(beam*key*fog*(.065+.36*pow(max(0.,dot(dir,sun)),5.))+lamp*min(dist,16.)*vec3(.018,.022,.028)+mist*particles*min(dist,25.)*vec3(.126,.132,.137))/float(samples);
  gl_FragColor=vec4(c,1.);
 }`}))
}

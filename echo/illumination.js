import * as T from './three.js'
export function field(bytes){
 const data=Uint8Array.from(atob(bytes),c=>c.charCodeAt(0))
 const packed=new Uint8Array(data.length/3*4)
 for(let i=0,j=0;i<data.length;i+=3,j+=4){packed[j]=data[i];packed[j+1]=data[i+1];packed[j+2]=data[i+2];packed[j+3]=255}
 const a=new T.DataTexture(packed,18,3240,T.RGBAFormat)
 a.minFilter=a.magFilter=T.LinearFilter;a.needsUpdate=true;a.unpackAlignment=1
 return a
}
export const illumination=`
 uniform sampler2D sunMap,spotMap,field,localA,localB,localC;
 uniform mat4 sunMatrix,spotMatrix,L0,L1,L2;
 uniform vec3 roomSize,key,sky,sun,spotPos,spotAxis,source[3],watt[3];
 uniform float shadows,torch,gi,albedoScale,sceneID,pulse;
 vec3 gather(vec3 q,float face){
  vec2 p=vec2(q.x+.5,q.y+.5+face*9.+54.*floor(q.z))/vec2(18.,3240.);
  vec2 off=vec2(0.,1./60.);
  vec3 a=mix(texture2D(field,p).rgb,texture2D(field,p+off).rgb,fract(q.z));
  p.y+=.5;
  vec3 b=mix(texture2D(field,p).rgb,texture2D(field,p+off).rgb,fract(q.z));
  return a*a+albedoScale*b*b;
 }
 vec3 bounce(vec3 p,vec3 n){
  vec3 q=clamp(((p+n*.13)/roomSize+vec3(.5,0.,.5))*vec3(18.,9.,30.)-.5,vec3(0.),vec3(17.,8.,29.));
  return gi*(gather(q,n.x>0.?0.:1.)*n.x*n.x+gather(q,n.y>0.?2.:3.)*n.y*n.y+gather(q,n.z>0.?4.:5.)*n.z*n.z);
 }
 float visibleAt(sampler2D map,vec4 clip,float bias,float radius){
  vec3 p=clip.xyz/clip.w*.5+.5;
  if(clip.w<=0.||any(lessThan(p,vec3(0.)))||any(greaterThan(p,vec3(1.))))return 0.;
  float a=0.;
  for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
   a+=step(p.z-bias,texture2D(map,p.xy+vec2(float(i),float(j))*radius).r);
  return mix(1.,a/9.,shadows);
 }
 float spotCone(vec3 dir){return torch*smoothstep(.915,.97,dot(dir,spotAxis))*(.25+.75*smoothstep(.963,1.,dot(dir,spotAxis)));}
`

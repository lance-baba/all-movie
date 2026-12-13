import * as T from 'three'
// Static reflective shadow map. The alpha channel is linear orthographic depth.
// Integrate one diffuse return in a coarse world grid, split into six hemispheres.
export function bakeRoom(renderer,scene,sun,world,room){
 const n=64,grid=16,h=8,layers=28
 const target=new T.WebGLRenderTarget(n,n)
 const shader=new T.ShaderMaterial({side:T.DoubleSide,vertexShader:`
 varying vec3 rho,normalW;
 void main(){
  mat4 M=modelMatrix;
  rho=vec3(.18);
  #ifdef USE_INSTANCING
    M*=instanceMatrix;
  #endif
  #ifdef USE_INSTANCING_COLOR
    rho=instanceColor;
  #endif
  normalW=normalize(mat3(M)*normal);
  gl_Position=projectionMatrix*viewMatrix*M*vec4(position,1.);
 }`,fragmentShader:`varying vec3 rho,normalW;
 void main(){gl_FragColor=vec4(rho,gl_FragCoord.z);}`})
 const pixels=new Uint8Array(n*n*4)
 scene.overrideMaterial=shader
 renderer.setRenderTarget(target);renderer.render(scene,sun)
 renderer.readRenderTargetPixels(target,0,0,n,n,pixels)
 scene.overrideMaterial=null;target.dispose();shader.dispose()
 const patch=[]
 const area=(sun.right-sun.left)*(sun.top-sun.bottom)/(n*n)
 for(let j=0;j<n;j++)for(let i=0;i<n;i++){
  const a=4*(j*n+i)
  if(!pixels[a+3])continue
  const v=new T.Vector3((i+.5)/n*2-1,(j+.5)/n*2-1,pixels[a+3]/127.5-1).applyMatrix4(world)
  if(v.y<-.18||v.y>room.height-.04||Math.abs(v.x)>room.width/2-.05||Math.abs(v.z)>room.length/2+.2)continue
  // Dominant planes of the enclosure only. Reject freestanding machinery.
  let normal
  if(v.y<.19){v.y=0;normal=[0,1,0]}
  else if(v.x>room.width/2-.4)normal=[-1,0,0]
  else if(v.z>room.length/2-.4)normal=[0,0,-1]
  else continue
  patch.push([v.x,v.y,v.z,...normal,...room.key.map((k,c)=>k*area*pixels[a+c]/(255*Math.PI))])
 }
 const volume=new Float32Array(grid*h*layers*4*6)
 for(let z=0;z<layers;z++)for(let y=0;y<h;y++)for(let x=0;x<grid;x++){
  const p=[(x/(grid-1)-.5)*room.width,.1+y*room.height/h,(z/(layers-1)-.5)*room.length]
  const off=4*(grid*(6*h*z+y)+x),stride=4*grid*h
  for(const s of patch){
   const dx=s[0]-p[0],dy=s[1]-p[1],dz=s[2]-p[2]
   const d2=dx*dx+dy*dy+dz*dz
   const k=-(dx*s[3]+dy*s[4]+dz*s[5])/((.36+d2)*(.36+d2))
   if(k<=0)continue
   for(let c=0;c<3;c++){
    const v=s[6+c]*k
    volume[off+c+(dx<0?stride:0)]+=v*Math.abs(dx)
    volume[off+c+(dy<0?3:2)*stride]+=v*Math.abs(dy)
    volume[off+c+(dz<0?5:4)*stride]+=v*Math.abs(dz)
   }
  }
 }
 const map=new T.DataTexture(Uint16Array.from(volume,x=>T.DataUtils.toHalfFloat(x)),grid,h*layers*6,T.RGBAFormat,T.HalfFloatType)
 map.minFilter=map.magFilter=T.LinearFilter;map.needsUpdate=true
 return {map,count:patch.length}
}
export const illumination=`
uniform sampler2D sunMap,spotMap,field;
uniform mat4 sunMatrix,spotMatrix;
uniform vec3 roomSize,key,sky,sun,spotPos,spotAxis,practical;
uniform float shadows,torch,pump,gi;
vec3 gather(vec3 q,float face){
 vec2 p=vec2(q.x+.5,q.y+.5+face*8.+48.*floor(q.z))/vec2(16.,1344.);
 return mix(texture2D(field,p).rgb,texture2D(field,p+vec2(0.,1./28.)).rgb,fract(q.z));
}
vec3 bounce(vec3 p,vec3 n){
 vec3 q=clamp((p+vec3(0.,-.1,0.))/roomSize+vec3(.5,0.,.5),0.,1.)*vec3(15.,8.,27.);
 q.y=min(q.y,7.);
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
float spotCone(vec3 dir){return torch*smoothstep(.898,.953,dot(dir,spotAxis))*(.4+.6*smoothstep(.94,1.,dot(dir,spotAxis)));}
`

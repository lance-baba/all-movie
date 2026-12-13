import * as T from 'three'
export const {sin,cos,PI}=Math
export function texture(){
 let x=573
 const b=new Uint8Array(512*512*4)
 for(let i=0;i<b.length;i++)b[i]=(x=x*16807%2147483647)%256
 const q=new T.DataTexture(b,512,512);q.wrapS=q.wrapT=T.RepeatWrapping
 q.generateMipmaps=true;q.minFilter=T.LinearMipMapLinearFilter;q.magFilter=T.LinearFilter;q.needsUpdate=true;return q
}
export const common=`
uniform float clock,span,side,top,brake,speed,wet,grade,coat,weather,drift;
uniform vec3 lamp,fog;
uniform vec2 size;
uniform sampler2D grain;
varying vec3 P,N;
float sat(float v){return clamp(v,0.,1.);}
float n(vec2 p){return texture2D(grain,(p+.5)/512.).r;}
float fb(vec2 p){return .5*n(p)+.28*n(p*2.07)+.15*n(p*4.39)+.07*n(p*9.3);}
float sq(float x){return x*x;}
float lampZ(float z){return mod(z+span*.5,span)-span*.5;}
vec3 mist(vec3 col){float d=length(P-cameraPosition);return mix(col,fog,1.-exp(-d*(.012+.003*top)));}
vec3 lightAt(vec3 p){
 vec3 Q=vec3(abs(p.x)-side,p.y-top,lampZ(p.z));
 return lamp*12./(1.5+dot(Q,Q));
}
`
export function shader(uniforms,frag){
 return new T.ShaderMaterial({uniforms,side:T.DoubleSide,vertexShader:`
 varying vec3 P,N;
 void main(){mat4 basis=modelMatrix;
 #ifdef USE_INSTANCING
 basis=basis*instanceMatrix;
 #endif
 P=(basis*vec4(position,1.)).xyz;N=normalize(mat3(basis)*normal);gl_Position=projectionMatrix*viewMatrix*vec4(P,1.);}
 `,fragmentShader:common+frag})
}
export function mesh(parent,g,m,x=0,y=0,z=0){
 const a=new T.Mesh(g,m);a.position.set(x,y,z);parent.add(a);return a
}
export function flareTexture(){
 let c=document.createElement('canvas');c.width=c.height=128
 let ctx=c.getContext('2d'),g=ctx.createRadialGradient(64,64,0,64,64,64)
 for(let [x,v] of [[0,1],[.05,.66],[.14,.29],[.45,.066],[1,0]])g.addColorStop(x,'rgba(255,255,255,'+v+')')
 ctx.fillStyle=g;ctx.fillRect(0,0,128,128);return new T.CanvasTexture(c)
}

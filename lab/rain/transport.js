import * as T from 'three'

// Six axis irradiance volumes, periodic along the road. Values store E / pi in
// renderer units. Static, one diffuse transfer. Rebuilt per set and surface state.
const X=23,Y=11,Z=16
export function bake(set,groundScale=1){
 const {span,top,side,lamp,power,walls}=set
 const samples=[]
 // Light -> planar patch, point approximation for each overhead strip.
 function patch(x,y,z,nx,ny,area,rho){
  let irradiance=0
  const base=Math.floor(z/span)*span
  for(const lx of [-side,side])for(const lz of [base,base+span]){
   const dx=lx-x,dy=top-y,dz=lz-z,d2=dx*dx+dy*dy+dz*dz
   if(dy<=0)continue
   // Reject light paths crossing the continuous left curb cap.
   const f=(1-y)/dy
   if(f>0&&f<1&&x+dx*f< -3.46)continue
   irradiance+=power*Math.max(0,nx*dx+ny*dy)*dy/(d2*(1+d2))
  }
  if(irradiance>0)samples.push([x,y,z,nx,ny,...rho.map((v,k)=>v*lamp[k]*area*irradiance/Math.PI)])
 }
 // One period with one adjacent bay to each side, median road albedo.
 for(let j=-16;j<32;j++){
  const dz=span/Z,z=(j+.5)*dz
  for(let i=0;i<22;i++){
   const x=-3.75+i*.5,line=Math.abs(x-1.82)<.15||Math.abs(x+3.45)<.14
   patch(x,0,z,0,1,.5*dz,(line?[.47,.44,.34]:[.055,.061,.073]).map(x=>groundScale*x))
  }
  for(let i=0;i<2;i++){
   const height=walls[i],step=.5,sign=i===0?1:-1
   for(let y=.25;y<height;y+=step){
    const x=i===0?-3.96:6.85
    // Rail, painted concrete and enclosed garage walls use different reflectance.
    patch(x,y,z,sign,0,step*dz,y<.8?[.09,.11,.13]:set.wallAlbedo)
   }
  }
 }
 // Each slice has RGB for one signed axis. Half float keeps bilinear filtering portable.
 const values=new Float32Array(X*Y*Z*6*4)
 for(let k=0;k<Z;k++)for(let j=0;j<Y;j++)for(let i=0;i<X;i++){
  const x=-4+i*.5,y=.15+j*.5,z=k*span/Z
  const at=4*((k*6*Y+j)*X+i),stride=4*X*Y
  for(let a=0;a<samples.length;a++){
   const s=samples[a],dx=s[0]-x,dy=s[1]-y,dz=s[2]-z
   const cos=-dx*s[3]-dy*s[4]
   if(cos<=0)continue
   const d2=dx*dx+dy*dy+dz*dz
   if(d2>196)continue
   // Segment visibility for left ledge (extruded across all bays).
   const t=(1-y)/dy
   if(t>0&&t<1&&x+t*dx< -3.46)continue
   const ff=cos/(d2*Math.max(.22,d2))
   const ix=at+(dx<0?stride:0),iy=at+(dy<0?3:2)*stride,iz=at+(dz<0?5:4)*stride
   for(let b=0;b<3;b++){
    const w=s[5+b]*ff
    values[ix+b]+=w*Math.abs(dx);values[iy+b]+=w*Math.abs(dy);values[iz+b]+=w*Math.abs(dz)
   }
  }
 }
 const tex=new T.DataTexture(Uint16Array.from(values,v=>T.DataUtils.toHalfFloat(v)),X,Y*6*Z,T.RGBAFormat,T.HalfFloatType)
 tex.minFilter=tex.magFilter=T.LinearFilter;tex.needsUpdate=true
 return {tex,patches:samples.length}
}

export const transport=`
uniform sampler2D bounceAtlas;
uniform float useGI,castShadow,power,groundScale,inspect,garage,skyPower;
uniform vec3 wallAlbedo;
vec3 volumeSample(vec3 p,float offset){
 vec3 a=vec3(clamp((p.x+4.)*2.,0.,22.),clamp((p.y-.15)*2.,0.,10.),fract(p.z/span)*16.);
 vec2 uv=vec2(a.x+.5,a.y+.5+11.*offset+66.*floor(a.z))/vec2(23.,1056.);
 return mix(texture2D(bounceAtlas,uv).rgb,texture2D(bounceAtlas,fract(uv+vec2(0.,1./16.))).rgb,fract(a.z));
}
vec3 indirect(vec3 p,vec3 normal){
 if(useGI<.5)return vec3(0.);
 vec3 w=normal*normal;
 return volumeSample(p,normal.x<0.?1.:0.)*w.x
       +volumeSample(p,normal.y<0.?3.:2.)*w.y
       +volumeSample(p,normal.z<0.?5.:4.)*w.z;
}
// Slab intersection on the finite receiver-to-light segment. Two boxes bound
// chassis and greenhouse. Keep the test independent from the tire contact term.
float intersects(vec3 o,vec3 ir,vec3 halfSize){
 vec3 a=(-halfSize-o)*ir,b=(halfSize-o)*ir;
 vec3 lo=min(a,b),hi=max(a,b);
 float enter=max(.001,max(lo.x,max(lo.y,lo.z)));
 float leave=min(.999,min(hi.x,min(hi.y,hi.z)));
 return smoothstep(0.,.052,leave-enter);
}
float blocked(vec3 p,vec3 l,bool car){

 vec3 ir=1./(l-p+vec3(.00001));
 float stop=intersects(p-vec3(-3.98,1.,p.z),ir,vec3(.52,.1,32.));
 if(castShadow>.5&&!car&&p.y<1.4&&abs(p.z-drift)<11.){
  vec3 q=p-vec3(0.,0.,drift);
  stop=max(stop,intersects(q-vec3(0.,.482,.23),ir,vec3(.973,.339,1.94)));
  stop=max(stop,intersects(q-vec3(0.,.91,-.09),ir,vec3(.808,.29,1.11)));
 }
 return stop;
}
vec3 direct(vec3 p,vec3 norm,bool car){
 float e=0.;
 float z=floor(p.z/span)*span;
 for(int i=0;i<4;i++){
  vec3 l=vec3(i<2?-side:side,top,z+float(i%2)*span);
  vec3 d=l-p;
  float d2=max(dot(d,d),.001);
  float cosine=max(dot(d,norm),0.)*max(0.,d.y)/d2;
  if(cosine>0.)e+=cosine*(1.-blocked(p,l,car))/(1.+d2);
 }
 return lamp*power*e;
}
vec3 skyFill(vec3 p,vec3 norm){
 return skyPower*vec3(.088,.14,.24)*(.55+.45*norm.y)*mix(1.,smoothstep(-4.,7.,p.x),float(top<5.));
}
`

import * as T from 'three'
import {shader,mesh} from 'shared'
export function road(scene,U){
 let obj=mesh(scene,new T.PlaneGeometry(12,420),shader(U,`
 uniform sampler2D mirror;
 float impact(vec2 p,float t){
  vec2 cell=floor(p);
  vec3 seed=texture2D(grain,(cell+.5)/512.).rgb;
  float phase=fract(t*.94+seed.b);
  vec2 d=fract(p)-(.28+seed.xy*.44);
  float r=length(d)-phase*.34;
  return (exp(-sq(r/.012))-exp(-sq((r+.04)/.017)))*sin(phase*3.14159)*smoothstep(.12,.45,seed.x);
 }
 void main(){
  vec2 p=P.xz;
  float d=length(P-cameraPosition);
  float v=abs(normalize(P-cameraPosition).y);
  float aggregate=fb(p*38.),grit=n(p*228.);
  float depress=fb(p*vec2(.93,.57))+.23*fb(p*4.)-.1*abs(sin(p.x*1.54));
  float film=smoothstep(.402,.57,depress+.09*(.5-aggregate))*wet;
  float pools=smoothstep(.61,.684,depress+.077*aggregate)*wet;
  float x=P.x,z=P.z-drift,dx=abs(x);
  float marks=min(abs(x+3.45),abs(x-6.38));
  float paint=1.-smoothstep(.076,.1,marks);
  paint=max(paint,(1.-smoothstep(.073,.094,abs(x-1.82)))*step(mod(P.z,7.),3.8));
  paint*=smoothstep(.13,.4,aggregate);
  vec3 base=mix(vec3(.027,.035,.047),x<0.?vec3(.94,.51,.072):vec3(.69,.74,.74),paint);
  float under=exp(-pow(dx*.85,4.)-pow(abs(z-.16)*.408,4.));
  float tire=exp(-sq((dx-.98)/.21)-sq((abs(z-.085)-1.4)/.45));
  base*=groundScale;
  vec3 c=base*(.26+1.45*aggregate*aggregate+.74*grit)*(skyFill(P,vec3(0.,1.,0.))+direct(P,vec3(0.,1.,0.),false)+indirect(P,vec3(0.,1.,0.)));
  float ring=0.;
  if(d<21.)ring=(impact(p*1.68,clock)+impact(p*2.7+21.,clock*1.33))*weather*(top<5.?smoothstep(2.,6.,P.x):1.)*(1.-smoothstep(7.,21.,d))*pools;
  float r=(.26+.56*(1.-film)+paint*.53)*(1.-pools*.86);
  vec2 slope=vec2(aggregate-.5,fb(p*vec2(14.,79.))-.5)*r;
  slope+=vec2(.24,1.)*(.17*ring+.08*(fb(p*vec2(6.,14.)+clock*.27)-.5));
  vec2 uv=gl_FragCoord.xy/size;
  uv.y=1.-uv.y;uv+=slope*vec2(.051,.175)*min(1.,7./d);
  vec3 reflection=texture2D(mirror,uv).rgb*.2;
  for(int i=1;i<6;i++){
   vec2 off=vec2(.002,.013)*(r+.015)*float(i);
   reflection+=.08*(texture2D(mirror,uv+off).rgb+texture2D(mirror,uv-off).rgb);
  }
  float fres=.05+.92*pow(1.-v,4.);
  float a=wet*(.28+.6*film+.12*pools)*(1.-.72*paint);
  c=mix(c,reflection,clamp(a*fres,0.,1.));
  c+=a*abs(ring)*vec3(.08,.14,.2);
  float beam=exp(-sq((dx-.72)/(.23+.19*abs(z))))*smoothstep(1.99,2.5,z)*exp(-abs(z-3.)*.13);
  c+=vec3(.39,.64,.82)*beam*(.16+.32*aggregate+paint);
  c+=vec3(.46,.006,.001)*exp(-sq((z+1.95)/1.08)-sq((dx-.45)/.71))*(.1+brake*.36)*smoothstep(1.55,1.76,-z);
  c*=1.-.38*under;c*=1.-.98*tire;
  gl_FragColor=vec4(mix(mist(c),c,a*fres),1.);
 }`),1.45,0,0)
 obj.rotation.x=-Math.PI/2
 return obj
}
export function precipitation(scene,U,pivots){
 let seed=9,r=()=>((seed=seed*16807%2147483647)/2147483647)
 const params=[],phase=[]
 for(let i=0;i<4800;i++){
  let [x,z]=pivots[i%4]
  let a=r(),b=r(),f=r()
  for(let j=0;j<2;j++){
   params.push(i<3300?(a-.5)*12:x,b,i<3300?(f-.5)*64:z)
   phase.push(j,i<3300?0:1,a,f)
  }
 }
 let g=new T.BufferGeometry()
 g.setAttribute('position',new T.Float32BufferAttribute(params,3))
 g.setAttribute('info',new T.Float32BufferAttribute(phase,4))
 let rain=new T.LineSegments(g,new T.ShaderMaterial({uniforms:U,transparent:true,depthWrite:false,blending:T.AdditiveBlending,
 vertexShader:`uniform float clock,speed,drift,weather,wet,top;attribute vec4 info;varying float alpha;
 void main(){
  vec3 p=position;
  if(info.y<.5){
   p.z=mod(p.z-drift+32.,64.)-32.+drift;
   p.y=fract(position.y-clock*1.7)*7.+info.x*.142;
   if(top<5.){p.x=6.9+position.x*.36;p.y*=.46;}p.x+=p.y*.128;
   alpha=weather*.12*(.26+.74*info.z);
  }else{
   float t=fract(p.y+3.7*clock);
   t+=info.x*.015;
   p.x+=sign(p.x)*(.07+t*info.z*.8);
   p.z+=drift-(.12+t*speed*.32);
   p.y=t*(1.-t)*info.w*1.92;
   alpha=wet*(1.-t)*.16;
  }
  vec4 q=viewMatrix*vec4(p,1.);alpha*=smoothstep(.9,2.8,-q.z);
  gl_Position=projectionMatrix*q;
 }`,fragmentShader:`varying float alpha;void main(){gl_FragColor=vec4(.42,.61,.77,alpha);}`}))
 rain.frustumCulled=false;scene.add(rain);return rain
}

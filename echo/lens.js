import * as T from './three.js'
// Linear HDR before a separable Gaussian and a soft highlight shoulder.
export function lens(renderer,U,source,tone={glow:.69,edge:.96,grain:.021,desaturate:.11}){
 const plane=new T.PlaneGeometry(2,2),cam=new T.OrthographicCamera(-1,1,1,-1,0,1)
 const glow=()=>new T.WebGLRenderTarget(source.width/4,source.height/4,{type:T.HalfFloatType})
 const a=glow(),b=glow()
 const us={...U,hdr:{value:source.texture},bloom:{value:null},axis:{value:new T.Vector2()}}
 function pass(f){return new T.Mesh(plane,new T.ShaderMaterial({uniforms:us,vertexShader:'varying vec2 v;void main(){v=uv;gl_Position=vec4(position.xy,0.,1.);}',fragmentShader:`
 varying vec2 v;uniform sampler2D hdr,bloom,grain;uniform float grade,clock;uniform vec2 size,axis;
 void main(){`+f+'}'}))}
 const bright=pass(`
 vec3 c=vec3(0.);
 for(int i=0;i<4;i++)for(int j=0;j<4;j++)
 c+=max(texture2D(hdr,v+(vec2(float(i),float(j))-1.5)/size).rgb-.69,0.);
 gl_FragColor=vec4(c/16.,1.);`)
 const blur=pass(`
 vec3 sum=vec3(0.);float weight=0.;
 for(int i=-12;i<=12;i++){
  float x=float(i),w=exp(-x*x*.24)+.16*exp(-x*x*.016);
  sum+=texture2D(bloom,v+axis*x/size).rgb*w;weight+=w;
 }
 gl_FragColor=vec4(sum/weight,1.);`)
 const final=pass(`
 vec3 c=texture2D(hdr,v).rgb,b=texture2D(bloom,v).rgb;
 vec3 raw=pow(clamp(c,0.,1.),vec3(.4545));
 c=(c+b*${tone.glow})*(.96-${tone.edge}*dot(v-.5,v-.5));
 // Keep very low fog and bounce values distinct instead of clipping the entire toe.
 c=max(c-.005*smoothstep(vec3(.005),vec3(.04),c),0.);
 c=c*(2.18*c+.18)/(c*(2.16*c+1.16)+.21);
 c=pow(c,vec3(.50)+.02*smoothstep(vec3(.005),vec3(.05),c));
 c=mix(c,vec3(dot(c,vec3(.27,.61,.12))),${tone.desaturate});
 c+=mix(vec3(.012,.017,.023),vec3(-.008,.011,.022),smoothstep(vec3(.02),vec3(.25),c))*(1.-c);
 c+=(texture2D(grain,gl_FragCoord.xy/512.+fract(clock*12.)).r-.5)*${tone.grain};
 gl_FragColor=vec4(mix(raw,c,grade),1.);`)
 function render(target,quad){renderer.setRenderTarget(target);renderer.render(quad,cam)}
 return ()=>{
  render(a,bright)
  us.axis.value.set(6,0);us.bloom.value=a.texture;render(b,blur)
  us.axis.value.set(0,4);us.bloom.value=b.texture;render(a,blur)
  us.bloom.value=a.texture;render(null,final)
 }
}

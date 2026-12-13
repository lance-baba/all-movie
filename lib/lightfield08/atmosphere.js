// Shared GLSL. Host provides shadowCoord, grain, shadeMap, eye, sun, sunlight.
const atmosphere08=`
uniform highp sampler3D volume;
uniform vec3 fx,gridOrigin;
uniform float stepSize;
vec4 irradiance(vec3 p,vec3 n){
 vec3 cell=(p/stepSize+gridOrigin+n*.83)/vec3(textureSize(volume,0));
 vec4 f=texture(volume,cell);
 float weight=1.-smoothstep(.425,.499,max(abs(cell.x-.5),max(abs(cell.y-.5),abs(cell.z-.5))));
 return mix(vec4(0.,0.,0.,1.),vec4(f.rgb*f.rgb,f.a),weight*fx.x);
}
// Stratified integration of visibility and suspended dust, scaled for outdoor shots.
vec3 scatter(vec3 d,float r,float reach,float strength){
 float mu=max(0.,dot(d,sun));
 if(fx.y<.5||mu<.38||strength<=0.)return vec3(0.);
 float h=min(reach,r)/10.,density=0.;
 float offset=fract(52.982*fract(dot(d.xy*500.,vec2(.06711,.005837))));
 for(int i=0;i<10;i++){
  float s=(float(i)+offset)*h;
  vec3 p=eye+d*s,v=shadowCoord(p);
  float m=texture(shadeMap,v);
  float dust=.31+.79*textureLod(grain,p.xy*.004+.002*p.z,1.).r;
  density+=m*h*dust*exp(-2.*s/reach);
 }
 return sunlight()*density/reach*strength*smoothstep(.38,.86,mu)*(.03+.48*pow(mu,7.));
}
vec3 weather(vec3 base,vec2 uv,float amount){
 float stain=texture(grain,uv*.021).r;
 float fine=texture(grain,uv*.35).g;
 return base*mix(1.,clamp(.93+.84*(stain-.5)+.47*(fine-.5),.25,1.5),fx.z*amount);
}
`

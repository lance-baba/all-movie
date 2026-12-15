// Portrait gate: rotate 1088x544 and take the centred 540x960 pixels.
struct Camera {
 eye:vec4f, forward:vec4f, right:vec4f, up:vec4f, hip:vec4f, sun:vec4f,
}
@group(0) @binding(0) var<uniform> cam:Camera;
@group(0) @binding(1) var<storage,read> field:array<u32>;
struct Vertex { position:vec4f, color:vec4f }
@group(0) @binding(2) var<storage,read_write> points:array<Vertex>;
fn grid()->vec2u{return vec2u(u32(cam.up.w)+1u,u32(cam.hip.w)+1u);}
fn raw(k:u32)->f32{return bitcast<f32>(field[k]);}
fn node(i:u32,j:u32)->vec3f{
 let s=grid();
 return vec3f(raw(i),raw(s.x+s.y+j*s.x+i),raw(s.x+j));
}
fn unpack(a:u32)->vec3f{
 let c=vec3f(vec3u(a,a>>10u,a>>20u)&vec3u(1023))*(2./1023.);
 return c*c;
}
@compute @workgroup_size(8,8)
fn expand(@builtin(global_invocation_id) id:vec3u) {
 let s=grid();let i=id.x;let j=id.y;
 if(i>=s.x||j>=s.y){return;}
 let k=i+j*s.x;
 let normal=normalize(cross(node(min(i+1,s.x-1),j)-node(max(i,1u)-1,j),
                       node(i,min(j+1,s.y-1))-node(i,max(j,1u)-1)));
 let packed=field[s.x+s.y+s.x*s.y+k];
 points[k]=Vertex(vec4f(node(i,j),normal.x),vec4f(unpack(packed),normal.z));
}
fn hash2(i:vec2i)->f32{
 var n=u32(i.x)*31271371u+u32(i.y)*237113u;
 n=(n^(n>>16u))*0x7feb352du;
 n=(n^(n>>15u))*0x846ca68bu;
 return f32(n^(n>>16u))*(1./4294967296.);
}
fn N(x:f32,y:f32)->f32{
 let v=vec2f(x,y);let a=vec2i(floor(v));let f=fract(v);
 let t=f*f*(3.-2.*f);
 return mix(mix(hash2(a),hash2(a+vec2i(1,0)),t.x),mix(hash2(a+vec2i(0,1)),hash2(a+vec2i(1)),t.x),t.y);
}
fn fb(x:f32,y:f32,n:i32)->f32{
 var p=vec2f(x,y);var f=0.;var a=.52;
 for(var i=0;i<n;i++){f+=a*N(p.x,p.y);p=p*1.66+p.yx*vec2f(1.19,-1.19);a*=.49;}
 return f;
}
fn ridge(x:f32,y:f32)->f32{
 var p=vec2f(x,y);var f=0.;var a=.55;var w=1.;
 for(var i=0;i<5;i++){
  var t=1.-abs(N(p.x,p.y)*2.-1.);t=t*t*w;
  f+=a*t;w=saturate(t*2.18);a*=.524;p=p*1.91+p.yx*vec2f(.752,-.752)+vec2f(17.,4.);
 }
 return f;
}
fn rm(a:f32,b:f32,v:f32)->f32{let t=saturate((v-a)/(b-a));return t*t*(3.-2.*t);}
fn lum(c:vec3f)->f32{return dot(c,vec3f(.24,.674,.086));}
fn fog(c:vec3f,p:vec3f)->vec3f{
 let l=length(p-cam.eye.xyz);
 let d=(p-cam.eye.xyz)/l;
 var s=.000117;var air=vec3f(.225,.365,.482);
 if(cam.right.w==2.){s=.000149*(.61+.92*rm(3010,1350,p.y));air=vec3f(.186,.316,.462);}
 if(cam.right.w==3.){s=.000962*(.69+1.1*rm(88,19,p.y));air=vec3f(.953,.49,.246);}
 return mix(c,air+vec3f(.95,.599,.27)*(.27*pow(saturate(dot(cam.sun.xyz,d)),10.)),1.-exp(-s*l));
}
fn project(p:vec3f)->vec4f{
 let q=p-cam.eye.xyz;
 let z=dot(q,cam.forward.xyz);
 return vec4f(dot(q,cam.right.xyz)*(1088./540.)/cam.eye.w,dot(q,cam.up.xyz)*(1088./960.)/cam.eye.w,.25,z);
}
struct Vary {
 @builtin(position) clip:vec4f,
 @location(0) p:vec3f,
 @location(1) radiance:vec3f,
 @location(2) n:vec3f,
}
@vertex fn land(@location(0) a:vec4f,@location(1) c:vec4f)->Vary{
 let y=sqrt(max(0.,1.-a.w*a.w-c.w*c.w));
 return Vary(project(a.xyz),a.xyz,c.xyz,vec3f(a.w,y,c.w));
}
fn object(p:vec3f,k:u32)->Vary{
 let col=vec3f(f32(k&31u)/31.,f32((k>>5u)&63u)/63.,f32(k>>11u)/31.);
 return Vary(project(p),p,col*col*5.,vec3f(0.));
}
@vertex fn flier(@location(0) v:vec4u)->Vary{
 let p=vec3f(vec3i(v.xyz<<vec3u(16u))>>vec3u(16u))*(2.5/32767.)+cam.hip.xyz;
 return object(p,v.w);
}
@vertex fn tree(@location(0) v:vec4u)->Vary{
 let p=vec3f(vec3i(v.xyz<<vec3u(16u))>>vec3u(16u))*vec3f(1500.,512.,2600.)/32767.;
 return object(p,v.w);
}
@fragment fn surface(a:Vary)->@location(0) vec4f{
 return vec4f(fog(a.radiance,a.p),1.);
}
@fragment fn canopy(a:Vary)->@location(0) vec4f{
 let p=a.p;let g=fb(.83*p.x+p.y*.61,.88*p.z-p.y*.52,3);
 if(g<.366){discard;}
 return vec4f(fog(a.radiance*(.22+1.18*g),p),1.);
}
@fragment fn geology(a:Vary)->@location(0) vec4f{
 var c=a.radiance;let p=a.p;let d=normalize(p-cam.eye.xyz);let sun=cam.sun.xyz;
 // Lighting stays baked. Only bypass terrain microstructure and specular.
 if(cam.sun.w<0.){return vec4f(fog(c,p),1.);}
 let n=a.n;let x=p.x;let y=p.y;let z=p.z;let grain=N(x*3.4,z*3.22);
 var spec=vec3f(.341,.29,.297);
 if(cam.right.w==3.){
  spec=vec3f(.48,.305,.169);
  c*=.938+.108*fb(x*.018,z*.021,6)+.041*fb(x*.025,z*.075,6);
  let lee=rm(.035,-.43,n.x);let striae=fb(x*.46+z*.12,z*.15,4);
  let amp=rm(188,51,length(p-cam.eye.xyz));
  let w=(x*.96-z*.29)*18.6+17.*fb(x*.16,z*.35,4)+1.74*sin(z*1.5+x*.69)+7.*striae;
  let sand=rm(.31,.81,striae);let r=sin(w)+.29*sin(2.*w+.52);
  c*=.88+.173*grain+.105*(sand-.31)+amp*(.023+.093*sand)*r*(1.-.71*lee);
 }else if(cam.right.w==2.){
  let seams=fb(x*.027+z*.034,y*.091+x*.013,5);
  let gullies=ridge(.123*x+.071*z,.052*y-.016*x);
  let fracture=rm(.28,.55,seams*.64+gullies*.36);let snow=rm(.115,.36,lum(c));
  let stratum=sin(y*.432+x*.079+9.*seams);
  let ledge=fb(x*.118+z*.09,.269*y+.029*x,4);
  let cracks=rm(.62,.23,.72*ledge+.28*gullies);
  let mantle=rm(.59,.92,n.y+.44*(ledge-.5)+.00019*(y-2340.));
  let diffuse=mix(vec3f(.041,.038,.042),vec3f(.267,.332,.452),mantle);
  let amount=(.12+.33*cracks)*(1.-snow)*(.53+.47*rm(1700,3100,y));
  c=mix(c,diffuse*(.47+lum(c)*2.9)*(.51+1.23*ledge),amount);
  c*=1.+(grain-.5)*.31+(gullies-.45)*.74+(.107*stratum+.84*(fracture-.5)+.56*(ledge-.5))*(1.-snow*.84);
 }else{
  spec=vec3f(.042,.085,.048);
  let m=fb(x*.089+y*.04,z*.094-y*.035,6);let crown=fb(x*.43+y*.175,z*.521+y*.111,4);
  let fleck=fb(x*2.+y*.85,z*2.1-y,4);
  let plant=rm(.17,.51,n.y+.39*(m-.5));
  let foliage=mix(vec3f(.029,.086,.038),vec3f(.223,.358,.056),rm(.22,.86,m));
  let cliff=mix(vec3f(.052,.043,.059),vec3f(.263,.212,.179),fb(x*.32,y*.114+z*.21,5));
  c=mix(c,mix(cliff,foliage,plant)*saturate(lum(c)*6.),.61);
  c*=.24+.429*grain+.836*rm(.22,.81,crown)+.36*(fleck-.36);
 }
 c+=spec*(pow(saturate(dot(n,normalize(sun-d))),22.)*saturate(dot(n,sun))*saturate(lum(c)*2.43));
 return vec4f(fog(c,p),1.);
}
fn waterUV(q:vec2f)->vec2f{
 // Invert the two non-uniform cubic axes from basin.h. Refine with actual cell bounds.
 let coord=abs(vec2f(q.x/1630.,.103-q.y/1630.));
 let A=vec2f(.355,.339);let B=vec2f(.964,2.31);
 var a=min(coord/A,pow(coord/B,vec2f(1./3.)));
 for(var k=0;k<4;k++){let b=B*a*a;a=(2.*a*b+coord)/(A+3.*b);}
 let uv=vec2f(.5+.5*sign(q.x)*a.x,select(0.,a.y,q.y<.103*1630.));
 return saturate(uv)*vec2f(grid()-vec2u(1));
}
fn floorHeight(q:vec2f)->f32{
 let p=waterUV(q);let s=grid();
 let k=min(vec2u(p),s-2u);let f=p-vec2f(k);let o=s.x+s.y+k.y*s.x+k.x;
 let h0=raw(o);let h1=raw(o+1);let h2=raw(o+s.x);let h3=raw(o+s.x+1);
 return h0*(1.-max(f.x,f.y))+h3*min(f.x,f.y)+h1*max(f.x-f.y,0.)+h2*max(f.y-f.x,0.);
}
fn ripple(x:f32,z:f32)->f32{
 return N(x*1.3,z*5.)*.4+N(x*3.+z*.7,z*13.)*.29+N(x*6.-z*2.,z*24.)*.19+N(x*13.,z*48.)*.12;
}
fn wave(v:vec2f)->vec3f{
 let x=v.x;let z=v.y;let h=ripple(x,z);
 return normalize(vec3f((ripple(x+.035,z)-h)*.72+.21*(fb(x*.069,z*.22,3)-.5),1.,
 (ripple(x,z+.035)-h)*.68+.23*(fb(x*.13,z*.07,4)-.5)));
}
@vertex fn ocean(@builtin(vertex_index) i:u32)->@builtin(position) vec4f{
 return project(vec3f(select(-24000.,24000.,i%2u==1u),0.,select(-26000.,26000.,i<2)));
}
fn ray(xy:vec2f)->vec3f{
 let uv=(xy-vec2f(270,480))*vec2f(1,-1)/544.;
 return normalize(cam.forward.xyz+(cam.right.xyz*uv.x+cam.up.xyz*uv.y)*cam.eye.w);
}
@fragment fn lagoon(@builtin(position) pixel:vec4f)->@location(0) vec4f{
 let d=ray(pixel.xy);let p=cam.eye.xyz-d*(cam.eye.y/d.y);
 if(cam.sun.w<0.){return vec4f(fog(vec3f(.005,.13,.19),p),1.);}
 let phase=p.xz+(cam.forward.w-2.5)*vec2f(.43,.154);
 let n=wave(phase);let t=refract(d,n,1./1.333);
 var l=clamp(floorHeight(p.xz)/t.y,0.,68.);
 for(var j=0;j<3;j++){l=clamp(floorHeight(p.xz+t.xz*l)/t.y,0.,68.);}
 let q=p+t*l;let x=p.x;let z=p.z;
 let coral=fb(q.x*.081,q.z*.079,5);let scale=fb(q.x*.011,q.z*.014,6);
 let shoal=rm(.41,.62,.57*coral+.43*scale);let fine=fb(q.x*.39,q.z*.47,4);
 var bottom=mix(vec3f(.93,.846,.675),vec3f(.048,.097,.065),shoal*rm(.51,1.91,-q.y));
 bottom*=.41+fine*1.08+.27*coral;
 let path=l+max(0.,-q.y)*1.18;let transmit=exp(-vec3f(.278,.105,.073)*path);
 let shore=rm(4.7,.11,-q.y);let rock=rm(.19,.69,coral*.42+fine*.4+.18*fb(q.x*.053,q.z*.079,6));
 bottom=mix(bottom,vec3f(.033,.076,.063),shore*(.38+.62*rock));
 let cell=vec2u(round(waterUV(p.xz)));let s=grid();
 let shadow=field[s.x+s.y+s.x*s.y+cell.x+cell.y*s.x]>>30u;
 let lit=select(1.,.182,shadow>0u);
 let flow=fb(.007*x-.012*z,.014*z,4);
 let deep=mix(vec3f(.001,.019,.045),vec3f(.003,.079,.145),flow);
 let scatter=mix(deep,vec3f(.005,.361,.333),exp(-l*.077))*vec3f(.67,1.06,1.17);
 var c=(bottom*transmit*vec3f(.78,1.37,1.731)+scatter*(1.-transmit))*lit;
 var breaker=rm(1.12,.099,-q.y+fine*.36)*rm(.446,.76,coral*.46+fine*.54);
 breaker+=.75*rm(.66,.09,abs(-q.y+2.6*(fine-.5)-.97))*rm(.35,.65,fine);
 let swell=fb(phase.x*.069,phase.y*.22,3);
 let streak=fb(x*.148+z*.168,z*1.73+3.*swell,4);
 let crest=rm(.75,.92,streak+.34*(swell-.5));
 c=mix(c*(.88+.26*streak),vec3f(.91,1.42,1.66)*lit,saturate(breaker+crest*.37));
 let mu=saturate(-dot(d,n));let r=reflect(d,n);let sun=cam.sun.xyz;
 let fres=.021+.979*pow(1.-mu,5.);
 var reflection=mix(vec3f(.828,1.19,1.43),vec3f(.009,.188,.512),saturate(pow(max(0.,r.y),.63)*2.51));
 reflection*=.43+3.35*rm(.41,.72,fb(r.x*4.,r.z*4.,4));
 let dx=dpdx(phase);let dy=dpdy(phase);
 var spec=0.;
 for(var j=0;j<9;j++){
  let off=vec2f(f32(j%3)-1.,f32(j/3)-1.)*.32;
  let norm=wave(phase+dx*off.x+dy*off.y);
  spec+=pow(saturate(dot(reflect(d,norm),sun)),890.)/9.;
 }
 c=mix(c,reflection,fres)+vec3f(14.,12.,11.)*spec*lit;
 return vec4f(fog(c,p),1.);
}
@vertex fn quad(@builtin(vertex_index) i:u32)->@builtin(position) vec4f{
 return vec4f(select(-1.,3.,i==1),select(-1.,3.,i==2),0.,1.);
}
fn skyTap(o:u32)->vec3f{let s=grid();return unpack(field[s.x+s.y+2*s.x*s.y+o]);}
@fragment fn sky(@builtin(position) pixel:vec4f)->@location(0) vec4f{
 let d=ray(pixel.xy);let v=d.xy/max(.1,-d.z);
 let uv=clamp(v*300.+vec2f(239.5,-.5),vec2f(0.),vec2f(478.99,142.99));
 let f=fract(uv);let o=u32(uv.x)+480u*u32(uv.y);
 let c=mix(mix(skyTap(o),skyTap(o+1),f.x),mix(skyTap(o+480),skyTap(o+481),f.x),f.y);
 return vec4f(c,1.);
}
@group(0) @binding(3) var hdr:texture_2d<f32>;
@group(0) @binding(4) var linearSampler:sampler;
fn light(x:vec2f)->vec3f{
 let v=(x-vec2f(270,480))/544.;
 return textureSampleLevel(hdr,linearSampler,x/vec2f(540.,960.),0.).rgb*(abs(cam.sun.w)*(1.-.301*dot(v,v)));
}
@fragment fn finish(@builtin(position) pixel:vec4f)->@location(0) vec4f{
 let pos=pixel.xy;var c=light(pos);
 // Filter sparse glints in linear light, before tone mapping. Use a small
 // footprint on land so faces and thin straps keep their contrast.
 let step=select(.58,.86,cam.right.w==4.);
 let near=(light(pos+vec2f(step,step))+light(pos+vec2f(-step,step))+
           light(pos+vec2f(step,-step))+light(pos-vec2f(step)))*.25;
 c=mix(c,near,select(.46,.76,cam.right.w==4.));
 var sum=vec3f(0.);
 for(var i=0;i<12;i++){
  let a=f32(i)*2.4;let r=3.+f32(i)*3.;
  let b=light(pos+vec2f(cos(a),sin(a))*r);
  sum+=b*rm(.36,1.61,lum(b));
 }
 c+=sum*(.091/12.);
 c=mix(vec3f(lum(c)),c,.888);
 c=saturate((c*(2.51*c+.03))/(c*(2.43*c+.59)+.14));
 c=mix(vec3f(lum(c)),c,1.04);
 let grain=(hash2(vec2i(pos))+hash2(vec2i(pos.yx))-1.)*(2./255.);
 return vec4f(pow(saturate(c),vec3f(.4545))+grain,1.);
}

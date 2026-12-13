// Seeded, tileable fractal field and its two derivatives, built once per context.
function noiseMap(N){
 const rnd=rand(1024), data=new Float32Array(N*N),rgb=new Uint8Array(4*N*N)
 for(let n=4;n<=N;n*=2){
  let t=Float32Array.from({length:n*n},()=>rnd(-1,1))
  let at=(i,j)=>t[(i%n)+(j%n)*n], fade=t=>t*t*(3-2*t),mix=(a,b,k)=>a+(b-a)*k
  let k=pow(n/4,-.57)
  for(let y=0;y<N;y++)for(let x=0;x<N;x++){
   let u=n*x/N,v=n*y/N,a=floor(u),b=floor(v),r=fade(u-a),s=fade(v-b)
   data[x+y*N]+=mix(mix(at(a,b),at(a+1,b),r),mix(at(a,b+1),at(a+1,b+1),r),s)*k
  }
 }
 const at=(i,j)=>data[(N+i)%N+((N+j)%N)*N],byte=x=>floor(max(0,min(x+128,255)))
 for(let y=0;y<N;y++)for(let x=0;x<N;x++)rgb.set([byte(at(x,y)*57),byte((at(x+1,y)-at(x-1,y))*389),byte((at(x,y+1)-at(x,y-1))*389),255],4*(x+N*y))
 return rgb
}
function renderer(canvas){
 const gl=canvas.getContext('webgl2',{antialias:false,preserveDrawingBuffer:true,alpha:false})
 if(!gl)throw Error('需要启用 WebGL 2')
 function shader(type,src){
  let sh=gl.createShader(type)
  gl.shaderSource(sh,prolog+src);gl.compileShader(sh)
  if(!gl.getShaderParameter(sh,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(sh))
  return sh
 }
 function program(v,f){
  let p=gl.createProgram()
  gl.attachShader(p,shader(gl.VERTEX_SHADER,v));gl.attachShader(p,shader(gl.FRAGMENT_SHADER,f));gl.linkProgram(p)
  if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p))
  gl.useProgram(p)
  for(let [i,name] of ['grain','shadowTex','mirrorTex','viewTex','depthTex','_','shore','volume','deckTex'].entries())gl.uniform1i(gl.getUniformLocation(p,name),i)
  let loc={}
  for(let key of ['cam','eye','light','sun','center','time','focal','aspect','res','span','dusk','side','setId','detail','shafts','bounce'])loc[key]=gl.getUniformLocation(p,key)
  return params=>{
   gl.useProgram(p)
   for(let k in params){
    const x=params[k],l=loc[k]
    if(!l)continue
    if(x.length===9)gl.uniformMatrix3fv(l,false,x)
    else if(x.length===3)gl.uniform3fv(l,x)
    else if(x.length===2)gl.uniform2fv(l,x)
    else gl.uniform1f(l,x)
   }
  }
 }
 const sky=program(screen,fs+'void main(){outColor=enc(clouds(normalize(ray(uv))));}'),
 dust=program(dustVS,dustFS),object=program(solid,surface),lake=program(waterVS,water),grade=program(screen,post),
 mirror=program(solid,"#define DECK_PASS\n"+surface),
 occlude=program(caster,'void main(){}')
 const T=gl.TEXTURE_2D,F=gl.FRAMEBUFFER
 function tex(slot,w,h,depth=false,data=null){
  let t=gl.createTexture()
  gl.activeTexture(gl.TEXTURE0+slot);gl.bindTexture(T,t)
  gl.texImage2D(T,0,depth?gl.DEPTH_COMPONENT24:gl.RGBA8,w,h,0,depth?gl.DEPTH_COMPONENT:gl.RGBA,depth?gl.UNSIGNED_INT:gl.UNSIGNED_BYTE,data)
  const set=(k,x)=>gl.texParameteri(T,k,x)
  let mode=depth&&slot!=1?gl.NEAREST:gl.LINEAR
  set(gl.TEXTURE_MIN_FILTER,mode);set(gl.TEXTURE_MAG_FILTER,mode)
  if(!data){set(gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);set(gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE)}
  else{gl.generateMipmap(T);set(gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR)}
  if(slot===1)set(gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE)
  return t
 }
 tex(0,256,256,false,noiseMap(256))
 function target(slot,w,h){
  const f=gl.createFramebuffer()
  gl.bindFramebuffer(F,f)
  let d=tex(slot===1?1:slot===3?4:5,w,h,true),c=null
  gl.framebufferTexture2D(F,gl.DEPTH_ATTACHMENT,T,d,0)
  if(slot!=1){
   c=tex(slot,w,h)
   gl.framebufferTexture2D(F,gl.COLOR_ATTACHMENT0,T,c,0)
  }else{gl.drawBuffers([gl.NONE]);gl.readBuffer(gl.NONE)}
  if(gl.checkFramebufferStatus(F)!=gl.FRAMEBUFFER_COMPLETE)throw Error('Framebuffer')
  return {f,w,h,c,free(){gl.deleteTexture(c);gl.deleteTexture(d);gl.deleteFramebuffer(f)}}
 }
 const distance=gl.createTexture()
 gl.activeTexture(gl.TEXTURE6);gl.bindTexture(T,distance)
 gl.texParameteri(T,gl.TEXTURE_MIN_FILTER,gl.LINEAR);gl.texParameteri(T,gl.TEXTURE_MAG_FILTER,gl.LINEAR)
 gl.texParameteri(T,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);gl.texParameteri(T,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE)
 const vol=gl.createTexture()
 gl.activeTexture(gl.TEXTURE7);gl.bindTexture(gl.TEXTURE_3D,vol)
 for(const c of [gl.TEXTURE_MIN_FILTER,gl.TEXTURE_MAG_FILTER])gl.texParameteri(gl.TEXTURE_3D,c,gl.LINEAR)
 for(const c of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T,gl.TEXTURE_WRAP_R])gl.texParameteri(gl.TEXTURE_3D,c,gl.CLAMP_TO_EDGE)
 let solve
 const shadows=target(1,2048,2048)
 const buf=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,buf)
 for(let i=0;i<4;i++){gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,i==3?1:3,gl.FLOAT,false,40,i*12)}
 let reflect,deck,frame,key='',size='',n=0,lightKey='',vertices
 function begin(o){
  gl.bindFramebuffer(F,o.f);gl.viewport(0,0,o.w,o.h)
  gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);gl.enable(gl.DEPTH_TEST)
 }
 function draw({id=0,t=0,view=0,width=880,seed=scenes[id].seed,detail=1,bounce=1,shafts=1,lightAngle=0,manual=null,splitRocks=true}={}){
  const H=width/2,S=scenes[id],sid=id+'-'+seed+'-'+splitRocks
  if(width!==size){
   if(frame){frame.free();deck.free();reflect.free()}
   size=canvas.width=width;canvas.height=H
   deck=target(8,Math.round(width*.7),Math.round(H*.7))
   frame=target(3,width,H);reflect=target(2,Math.round(width*.75),Math.round(H*.75))
  }
  if(key!==sid){
   vertices=geometry(id,seed,splitRocks);solve=lightGrid(vertices,id)
   gl.activeTexture(gl.TEXTURE6);gl.bindTexture(T,distance)
   gl.texImage2D(T,0,gl.R8,512,512,0,gl.RED,gl.UNSIGNED_BYTE,shoreField(vertices))
   n=vertices.length/10
   gl.bufferData(gl.ARRAY_BUFFER,vertices,gl.STATIC_DRAW);key=sid
  }
  const [a,b,c,fov]=S.shots[view],u=.5-.5*cos(pi*t/8)
  const e=manual?manual.eye:lerp(a,b,u)
  if(!manual&&id>=2){
   const k=id===3?1:.33
   e[0]+=k*.042*sin(t*4.1);e[1]+=k*.025*sin(t*8.2);e[2]+=k*.023*cos(t*4.1)
  }
  const d=manual?manual.dir:unit(sub(c,e)),cam=basis(d)
  let [x,y,z]=S.sun,L=lightAngle
  const sun=unit([x*cos(L)-z*sin(L),y,z*cos(L)+x*sin(L)])
  const params={center:S.center,span:S.extent,light:basis(sun),sun,time:t,setId:id,dusk:id===1?1:0,bounce,detail,shafts,aspect:2,focal:1/Math.tan((manual?manual.fov:fov)*pi/360),res:[width,H]}
  if(lightKey!==sid+':'+L){
   gl.activeTexture(gl.TEXTURE7);gl.bindTexture(gl.TEXTURE_3D,vol)
   gl.texImage3D(gl.TEXTURE_3D,0,gl.RGBA8,...volumeSize,0,gl.RGBA,gl.UNSIGNED_BYTE,solve(sun))
   lightKey=sid+':'+L
   if(id!==3){begin(shadows);occlude(params);gl.drawArrays(gl.TRIANGLES,0,n-(id===1?798:0))}
  }
  if(id===3){
   begin(shadows);occlude({...params,cam,eye:e,side:1});gl.drawArrays(gl.TRIANGLES,0,n)
  }
  if(id>=2){
   begin(deck)
   params.side=-1;params.eye=[e[0],(id===2?3.28:.031)-e[1],e[2]];params.cam=cam.map((v,k)=>k%3===1?-v:v)
   gl.disable(gl.DEPTH_TEST);sky(params);gl.drawArrays(gl.TRIANGLES,0,3)
   gl.enable(gl.DEPTH_TEST);mirror(params);gl.drawArrays(gl.TRIANGLES,0,n)
  }
  for(let side of (id===3?[1]:[-1,1])){
   begin(side<0?reflect:frame)
   params.side=side;params.eye=[e[0],side*e[1],e[2]];params.cam=cam.map((v,k)=>k%3===1?v*side:v)
   gl.disable(gl.DEPTH_TEST);sky(params);gl.drawArrays(gl.TRIANGLES,0,3)
   gl.enable(gl.DEPTH_TEST);object(params);gl.drawArrays(gl.TRIANGLES,0,n)
   if(side>0){if(id!==3){lake(params);gl.drawArrays(gl.TRIANGLES,0,180*180*6)}
    {
     gl.depthMask(false);gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE)
     dust(params);gl.drawArrays(gl.POINTS,0,id===1?19000:id===3?420:900)
     gl.disable(gl.BLEND);gl.depthMask(true)
    }}
  }
  begin({f:null,w:width,h:H});gl.disable(gl.DEPTH_TEST)
  gl.activeTexture(gl.TEXTURE3);gl.bindTexture(T,frame.c)
  gl.generateMipmap(T);gl.texParameteri(T,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR)
  grade(params);gl.drawArrays(gl.TRIANGLES,0,3)
  return {triangles:n/3,eye:e,dir:d,fov}
 }
 return {draw,gl,mesh:()=>vertices}
}
// Distance to intersection of the actual rock triangles and a near-sea-level plane.
function shoreField(mesh){
 const N=512,D=new Float32Array(N*N).fill(50),unit=N/84
 for(let i=0;i<mesh.length;i+=30){
  let start=null
  for(let j=0;j<3;j++){
   let a=i+j*10,b=i+((j+1)%3)*10
   if((mesh[a+1]<.18)===(mesh[b+1]<.18))continue
   let r=(.18-mesh[a+1])/(mesh[b+1]-mesh[a+1])
   let x=N/2+unit*(mesh[a]+(mesh[b]-mesh[a])*r),y=N/2+unit*(mesh[a+2]+(mesh[b+2]-mesh[a+2])*r)
   if(start){
    let l=1+floor(Math.hypot(x-start[0],y-start[1]))
    for(let t=0;t<=l;t++){
     let u=floor(x+(start[0]-x)*t/l),v=floor(y+(start[1]-y)*t/l)
     if(u>0&&u<N-1&&v>0&&v<N-1)D[u+v*N]=0
    }
   }else start=[x,y]
  }
 }
 for(let dir of [1,-1])for(let j=N+1;j<N*(N-1)-1;j++){
  let i=dir===1?j:D.length-j-1
  D[i]=min(D[i],D[i-dir]+1,D[i-N*dir]+1,D[i-N*dir-1]+1.414,D[i-N*dir+1]+1.414)
 }
 return Uint8Array.from(D,x=>min(255,x*11))
}

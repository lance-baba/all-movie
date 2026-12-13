// WebGL 2 version of draw.py. Uses the same procedural buffers and shader programs.
function renderer(canvas){
 const gl=canvas.getContext('webgl2',{alpha:false,antialias:false,depth:false,preserveDrawingBuffer:true})
 if(!gl)throw new Error('WebGL 2 unavailable')
 const {mesh,batches}=city()
 gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer())
 gl.bufferData(gl.ARRAY_BUFFER,mesh,gl.STATIC_DRAW)
 ;[3,3,2,3,1].forEach((n,i)=>{
  gl.enableVertexAttribArray(i)
  gl.vertexAttribPointer(i,n,gl.FLOAT,false,48,[0,12,24,32,44][i])
 })
 const head='#version 300 es\nprecision highp float;precision highp int;precision highp sampler2DShadow;\n'
 function program(v,f){
  let p=gl.createProgram()
  function attach(type,source){
   let s=gl.createShader(type);gl.shaderSource(s,head+pre+source)
   gl.compileShader(s)
   if(!gl.getShaderParameter(s,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(s))
   gl.attachShader(p,s);gl.deleteShader(s)
  }
  attach(gl.VERTEX_SHADER,v);attach(gl.FRAGMENT_SHADER,f)
  gl.linkProgram(p)
  if(!gl.getProgramParameter(p,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(p))
  gl.useProgram(p)
  ;['grain','shadeMap','mirrorTex','viewTex','volume'].forEach((u,i)=>gl.uniform1i(gl.getUniformLocation(p,u),i))
  const uniforms={}
  for(let name of ['res','fx','stepSize','gridOrigin','cam','eye','light','sun','center','span','focal','time','night','flip']){
   const loc=gl.getUniformLocation(p,name)
   if(loc!==null)uniforms[name]=loc
  }
  return (params,count=3,cull=false)=>{
   gl.useProgram(p)
   for(let name in uniforms){
    const u=uniforms[name],x=params[name]
    if(typeof x==='number')gl.uniform1f(u,x)
    else if(x.length===9)gl.uniformMatrix3fv(u,false,x)
    else if(x.length===3)gl.uniform3fv(u,x)
    else gl.uniform2fv(u,x)
   }
   if(!cull)return gl.drawArrays(gl.TRIANGLES,0,count)
   let first=0,size=0
   const {eye,cam,focal:d}=params
   for(let group of batches){
    let [a,n,x,y,z,r]=group
    const dot=i=>cam[i]*(x-eye[0])+cam[i+1]*(y-eye[1])+cam[i+2]*(z-eye[2])
    const Z=dot(6)
    if(group!==batches[batches.length-1]&&(Z+r<=0||abs(dot(0))*d>=2*Z+r*Math.hypot(d,2)||abs(dot(3))*d>=Z+r*Math.hypot(d,1)))continue
    if(size&&a!==first+size){gl.drawArrays(gl.TRIANGLES,first,size);size=0}
    if(!size)first=a
    size+=n
   }
   if(size)gl.drawArrays(gl.TRIANGLES,first,size)
  }
 }
 const background=program(screen,heavens),build=program(solid,surface),cast=program(caster,depthOnly)
 const waterway=program(riverVS,water),grade=program(screen,post)
 const T=gl.TEXTURE_2D,F=gl.FRAMEBUFFER,B=gl.RENDERBUFFER
 function texture(i){
  gl.activeTexture(gl.TEXTURE0+i);gl.bindTexture(T,gl.createTexture())
  gl.texParameteri(T,gl.TEXTURE_MIN_FILTER,i===0||i===3?gl.LINEAR_MIPMAP_LINEAR:gl.LINEAR)
  if(i)for(let k of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T])gl.texParameteri(T,k,gl.CLAMP_TO_EDGE)
 }
 texture(0);gl.texImage2D(T,0,gl.RGBA,256,256,0,gl.RGBA,gl.UNSIGNED_BYTE,noiseMap(256));gl.generateMipmap(T)
 function layer(i){
  texture(i)
  const target=gl.createFramebuffer(),depth=i===1?null:gl.createRenderbuffer()
  let w=0,h=0
  return (x,y)=>{
   gl.bindFramebuffer(F,target);gl.viewport(0,0,x,y)
   if(w!==x||h!==y){
    w=x;h=y;gl.activeTexture(gl.TEXTURE0+i)
    let tex=gl.getParameter(gl.TEXTURE_BINDING_2D)
    if(i===1){
     gl.texImage2D(T,0,gl.DEPTH_COMPONENT24,w,h,0,gl.DEPTH_COMPONENT,gl.UNSIGNED_INT,null)
     gl.texParameteri(T,gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE)
     gl.texParameteri(T,gl.TEXTURE_COMPARE_FUNC,gl.LEQUAL)
     gl.framebufferTexture2D(F,gl.DEPTH_ATTACHMENT,T,tex,0)
     gl.drawBuffers([gl.NONE]);gl.readBuffer(gl.NONE)
    }else{
     gl.texImage2D(T,0,gl.RGBA,w,h,0,gl.RGBA,gl.UNSIGNED_BYTE,null)
     gl.framebufferTexture2D(F,gl.COLOR_ATTACHMENT0,T,tex,0)
     gl.bindRenderbuffer(B,depth);gl.renderbufferStorage(B,gl.DEPTH_COMPONENT24,w,h)
     gl.framebufferRenderbuffer(F,gl.DEPTH_ATTACHMENT,B,depth)
    }
    if(gl.checkFramebufferStatus(F)!==gl.FRAMEBUFFER_COMPLETE)throw Error('Scene buffer incomplete')
   }
   gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT)
  }
 }
 const depth=layer(1),refl=layer(2),view=layer(3)
 const extent=min(3072,gl.getParameter(gl.MAX_TEXTURE_SIZE))
 const solve=probeGrid(mesh,layout),cache=new Map()
 const V=gl.TEXTURE_3D
 gl.activeTexture(gl.TEXTURE4);gl.bindTexture(V,gl.createTexture())
 gl.texParameteri(V,gl.TEXTURE_MIN_FILTER,gl.LINEAR)
 for(let k of [gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T,gl.TEXTURE_WRAP_R])gl.texParameteri(V,k,gl.CLAMP_TO_EDGE)
 function bake(p){
  let key=p.sun.join()
  if(!cache.has(key))cache.set(key,solve(p.sun))
  return cache.get(key)
 }
 let cut=-1
 return {draw(t,w,fx){
  let h=w/2
  if(canvas.width!==w){canvas.width=w;canvas.height=h}
  let p={...frame(t),fx,stepSize:layout.step,gridOrigin:layout.origin,res:[w,h],flip:1}
  if(p.cut!==cut){
   gl.activeTexture(gl.TEXTURE4)
   gl.texImage3D(V,0,gl.RGBA8,...layout.size,0,gl.RGBA,gl.UNSIGNED_BYTE,bake(p))
  }
  if(p.cut!==cut||cut===6){
   depth(extent,extent);gl.enable(gl.DEPTH_TEST);cast(p,mesh.length/12);cut=p.cut
  }
  for(let flip of [-1,1]){
   if(flip<0)refl(Math.round(w*.58),Math.round(h*.58))
   else view(w,h)
   let reflect=(v,i)=>i%3===1?v*flip:v
   let q={...p,flip,eye:p.eye.map(reflect),cam:p.cam.map(reflect)}
   gl.disable(gl.DEPTH_TEST);background(q)
   gl.enable(gl.DEPTH_TEST);build(q,0,true)
   if(flip>0)waterway(q,80*20*6)
  }
  gl.bindFramebuffer(F,null);gl.activeTexture(gl.TEXTURE3);gl.generateMipmap(T)
  gl.viewport(0,0,w,h);gl.disable(gl.DEPTH_TEST);grade(p)
 }}
}

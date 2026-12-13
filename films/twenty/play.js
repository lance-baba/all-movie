const $ = sel => document.querySelector(sel)
const canvas=$('canvas'), audio=$('audio'), video=$('video'), lite=$('#lite'), mode=$('#mode')
const seek=$('input'), state=$('#state'), start=$('#start'), toggle=$('#toggle')
const get=async path=>{
  const r=await fetch(path)
  if(!r.ok) throw new Error(path)
  return r
}
const picture=async src=>{
  const img=new Image()
  img.src=src
  await img.decode()
  return img
}
async function load(){
  const g=canvas.getContext('webgl2',{alpha:false,antialias:false})
  if(!g) throw new Error('WebGL 2')
  const {width:w,height:h}=canvas
  const {shots,lines,duration}=await (await get('movie.json')).json()
  async function program(name){
    const p=g.createProgram()
    await Promise.all(['vert','frag'].map(async ext=>{
      const s=g.createShader(ext==='vert'?g.VERTEX_SHADER:g.FRAGMENT_SHADER)
      let src=await (await get(name+'.'+ext)).text()
      // Offline readback starts at row zero. Flip only the onscreen pass.
      if(name==='lens' && ext==='vert') src=src.replace(/}\s*$/, 'gl_Position.y *= -1.;}')
      g.shaderSource(s,'#version 300 es\nprecision highp float;precision highp int;precision highp sampler2D;\n'+src)
      g.compileShader(s)
      if(!g.getShaderParameter(s,g.COMPILE_STATUS))throw new Error(g.getShaderInfoLog(s))
      g.attachShader(p,s)
    }))
    g.linkProgram(p)
    if(!g.getProgramParameter(p,g.LINK_STATUS))throw new Error(g.getProgramInfoLog(p))
    g.useProgram(p)
    const uniforms={}
    for(let i=0;i<g.getProgramParameter(p,g.ACTIVE_UNIFORMS);i++){
      const key=g.getActiveUniform(p,i).name
      uniforms[key]=g.getUniformLocation(p,key)
    }
    return {p,...uniforms}
  }
  function grid(p,n){
    const a=g.createVertexArray()
    g.bindVertexArray(a)
    const v=new Float32Array(2*n*n), idx=new Uint32Array(6*(n-1)**2)
    for(let j=0,i=0;j<n;j++)for(let k=0;k<n;k++){
      const q=j*n+k
      v[2*q]=k/(n-1); v[2*q+1]=j/(n-1)
      if(j+1<n && k+1<n){
        idx.set([q,q+1,q+n,q+1,q+n+1,q+n],i)
        i+=6
      }
    }
    g.bindBuffer(g.ARRAY_BUFFER,g.createBuffer())
    g.bufferData(g.ARRAY_BUFFER,v,g.STATIC_DRAW)
    g.bindBuffer(g.ELEMENT_ARRAY_BUFFER,g.createBuffer())
    g.bufferData(g.ELEMENT_ARRAY_BUFFER,idx,g.STATIC_DRAW)
    const attr=g.getAttribLocation(p.p,'grid')
    g.enableVertexAttribArray(attr)
    g.vertexAttribPointer(attr,2,g.FLOAT,false,0,0)
    return ()=>{g.bindVertexArray(a);g.drawElements(g.TRIANGLES,idx.length,g.UNSIGNED_INT,0)}
  }
  const T=g.TEXTURE_2D
  function bind(i,tex){
    g.activeTexture(g.TEXTURE0+i)
    g.bindTexture(T,tex)
  }
  function texture(img,wrap=g.CLAMP_TO_EDGE,filter=g.LINEAR){
    const tex=g.createTexture()
    bind(0,tex)
    for(const param of [g.TEXTURE_MIN_FILTER,g.TEXTURE_MAG_FILTER])g.texParameteri(T,param,filter)
    for(const param of [g.TEXTURE_WRAP_S,g.TEXTURE_WRAP_T])g.texParameteri(T,param,wrap)
    if(img)g.texImage2D(T,0,g.RGBA,g.RGBA,g.UNSIGNED_BYTE,img)
    return tex
  }
  const [land,lens,noise,heights,labels]=await Promise.all([
    program('land'),program('lens'),picture('assets/vapor.png'),
    get('assets/gongga.bin').then(r=>r.arrayBuffer()),
    Promise.all(lines.map((_,i)=>picture('type/'+i+'.webp')))
  ])
  const plates={}
  for(const k of new Set(shots.map(s=>s[1]).filter(k=>k>=10))){
    plates[k]=texture(await picture('assets/'+k+'.webp'))
  }
  const world=grid(land,340), screen=grid(lens,2)
  const dem=texture(null,g.CLAMP_TO_EDGE,g.getExtension('OES_texture_float_linear')?g.LINEAR:g.NEAREST)
  g.texImage2D(T,0,g.R32F,512,512,0,g.RED,g.FLOAT,new Float32Array(new Uint16Array(heights)))
  const base=texture()
  g.texImage2D(T,0,g.RGBA8,w,h,0,g.RGBA,g.UNSIGNED_BYTE,null)
  const fb=g.createFramebuffer()
  g.bindFramebuffer(g.FRAMEBUFFER,fb)
  g.framebufferTexture2D(g.FRAMEBUFFER,g.COLOR_ATTACHMENT0,T,base,0)
  const depth=g.createRenderbuffer()
  g.bindRenderbuffer(g.RENDERBUFFER,depth)
  g.renderbufferStorage(g.RENDERBUFFER,g.DEPTH_COMPONENT16,w,h)
  g.framebufferRenderbuffer(g.FRAMEBUFFER,g.DEPTH_ATTACHMENT,g.RENDERBUFFER,depth)
  if(g.checkFramebufferStatus(g.FRAMEBUFFER)!==g.FRAMEBUFFER_COMPLETE)throw Error('FBO')
  const text=document.createElement('canvas')
  text.width=w; text.height=h
  const ctx=text.getContext('2d'), words=texture(text)
  bind(1,texture(noise,g.REPEAT))
  bind(2,words)
  g.useProgram(lens.p)
  g.uniform1i(lens.vapor,1);g.uniform1i(lens.words,2)
  let last=''
  function captions(t){
    const cues=[]
    lines.forEach(([a,b,_,style],i)=>{
      if(a<t && t<b) cues.push([i,Math.round(8*Math.min(1,Math.min(t-a,b-t)/(typeof style==='string'&&style!=='place'?.64:.18)))])
    })
    const key=JSON.stringify(cues)
    if(last===key)return
    last=key
    ctx.clearRect(0,0,w,h)
    for(const [i,level] of cues){
      ctx.globalAlpha=level/8
      const [x,y]=lines[i].at(-1)
      ctx.drawImage(labels[i],x,y)
    }
    bind(2,words)
    g.texSubImage2D(T,0,0,0,g.RGBA,g.UNSIGNED_BYTE,text)
  }
  return t=>{
    const i=shots.findLastIndex(s=>s[0]<=t)
    const [a,k,z,Z,x,y,X,Y,fog,wet,fi,fo]=shots[i]
    const b=shots[i+1]?.[0]??duration, u=(t-a)/(b-a)
    captions(t)
    if(k>0&&k<10){
      g.bindFramebuffer(g.FRAMEBUFFER,fb)
      g.enable(g.DEPTH_TEST)
      g.clearColor(.26,.33,.4,1)
      g.clear(g.COLOR_BUFFER_BIT|g.DEPTH_BUFFER_BIT)
      g.useProgram(land.p)
      g.uniform1i(land.id,k);g.uniform1f(land.u,u)
      bind(0,dem)
      world()
      g.disable(g.DEPTH_TEST)
      bind(0,base)
    }else bind(0,plates[k||10])
    g.bindFramebuffer(g.FRAMEBUFFER,null)
    g.useProgram(lens.p)
    g.uniform1i(lens.id,k);g.uniform1f(lens.u,u);g.uniform1f(lens.t,t)
    g.uniform3f(lens.startCam,z,x,y);g.uniform3f(lens.endCam,Z,X,Y)
    g.uniform4f(lens.effects,fog,wet,0,0)
    g.uniform1f(lens.fade,Math.min(1,fi?(t-a)/fi:1,fo?(b-t)/fo:1))
    screen()
  }
}
let draw, frame=-1, raf
function tick(){
  const f=Math.min(4319,Math.floor(audio.currentTime*24))
  if(f!==frame){
    draw(f/24)
    seek.value=f/24
    $('#clock').textContent=Math.floor(f/1440)+':'+String(Math.floor(f/24)%60).padStart(2,'0')
    frame=f
  }
  if(!audio.paused)raf=requestAnimationFrame(tick)
}
function fail(e){
  console.error(e)
  audio.pause()
  lite.hidden=true
  lite.classList.remove('fill')
  $('#classic').hidden=false
  mode.hidden=true
  state.textContent='轻量版暂不可用，请播放视频版。'
}
async function change(){
  if(!lite.hidden){
    audio.pause()
    video.currentTime=audio.currentTime
    lite.hidden=true
    $('#classic').hidden=false
    mode.textContent='切换轻量版 · 约 7 MB'
    return
  }
  video.pause()
  mode.disabled=true
  state.textContent='正在加载轻量版…'
  try{
    draw??=await load()
    audio.currentTime=video.currentTime
    $('#classic').hidden=true
    lite.hidden=false
    mode.textContent='切换视频版'
    state.textContent=''
    frame=-1
    tick()
  }catch(e){fail(e)}
  mode.disabled=false
}
function play(){
  if(!audio.paused)audio.pause()
  else audio.play().catch(fail)
}
audio.onplay=()=>{start.hidden=true;toggle.textContent='暂停';tick()}
audio.onpause=()=>{cancelAnimationFrame(raf);start.hidden=audio.currentTime>0&&!audio.ended;toggle.textContent='播放'}
audio.onseeked=()=>{if(draw&&audio.paused&&!lite.hidden)tick()}
seek.oninput=()=>{start.hidden=true;audio.currentTime=Number(seek.value);if(audio.paused)tick()}
canvas.onwebglcontextlost=fail
start.onclick=toggle.onclick=canvas.onclick=play
mode.onclick=change
$('#wide').onclick=async()=>{
  if(document.fullscreenElement)return document.exitFullscreen()
  if(lite.requestFullscreen)try{return await lite.requestFullscreen()}catch{}
  $('#wide').textContent=lite.classList.toggle('fill')?'退出':'全屏'
}
document.onfullscreenchange=()=>{$('#wide').textContent=document.fullscreenElement?'退出':'全屏'}
if(new URLSearchParams(location.search).get('lite')==='1')change()

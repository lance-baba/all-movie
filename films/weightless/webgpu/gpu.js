// Standalone WebGPU path. Only the packer's binary scene and the WGSL module are loaded.
const t=()=>performance.now(), ms=n=>Math.round(n*100)/100;
export async function openGPU(canvas,notify=()=>{}){
 const start=t();
 if(!navigator.gpu)throw Error("此浏览器没有开放 WebGPU");
 const adapter=await navigator.gpu.requestAdapter({powerPreference:"high-performance"});
 if(!adapter)throw Error("浏览器没有提供 WebGPU 设备");
 const info=adapter.info||{};
 const device=await adapter.requestDevice();
 const fallback=info.isFallbackAdapter||adapter.isFallbackAdapter||/swiftshader|llvmpipe|software/i.test([info.architecture,info.description].join(' '));
 const identity={vendor:info.vendor||'',architecture:info.architecture||'',fallback:fallback?true:info.isFallbackAdapter??null};
 const errors=[];
 const fail=m=>{errors.push(m);notify(m)};
 device.addEventListener("uncapturederror",e=>fail(e.error.message));
 device.lost.then(e=>{if(e.reason!=='destroyed')fail('设备已断开 '+e.message)});
 const format=navigator.gpu.getPreferredCanvasFormat(),ctx=canvas.getContext("webgpu");
 if(!ctx)throw Error('浏览器无法创建 WebGPU 画布');
 const size=[540,960];canvas.width=540;canvas.height=960;
 ctx.configure({device,format,alphaMode:'opaque',usage:GPUTextureUsage.RENDER_ATTACHMENT|GPUTextureUsage.COPY_DST});
 const init=ms(t()-start);const q=device.queue;
 const code=await (await fetch('./flight.wgsl')).text();
 const module=device.createShaderModule({code});
 if(module.getCompilationInfo){
  const issues=(await module.getCompilationInfo()).messages.filter(m=>m.type==='error');
  if(issues.length)throw Error(issues.map(m=>m.lineNum+' '+m.message).join(', '));
 }
 const hdr='rgba16float',depth='depth24plus',samples=4;
 const small=[{arrayStride:8,attributes:[{format:'uint16x4',offset:0,shaderLocation:0}]}];
 const full=[{arrayStride:32,attributes:[0,1].map(i=>({format:'float32x4',offset:16*i,shaderLocation:i}))}];
 const pipe=(vs,fs,buffers=[],strip=false,post=false)=>device.createRenderPipelineAsync({
  layout:'auto',vertex:{module,entryPoint:vs,buffers},
  fragment:{module,entryPoint:fs,targets:[{format:post?format:hdr}]},
  primitive:strip?{topology:'triangle-strip',stripIndexFormat:'uint32'}:{topology:'triangle-list'},
  multisample:{count:post?1:samples},
  ...post?{}:{depthStencil:{format:depth,depthWriteEnabled:true,depthCompare:'greater-equal'}}
 });
 const [expand,land,actor,trees,water,sky,finish]=await Promise.all([
  device.createComputePipelineAsync({layout:'auto',compute:{module,entryPoint:'expand'}}),
  pipe('land','geology',full,true),pipe('flier','surface',small),pipe('tree','canopy',small),
  pipe('ocean','lagoon',[],true),pipe('quad','sky'),pipe('quad','finish',[],false,true)
 ]);
 const B=GPUBufferUsage,U=GPUTextureUsage;
 function img(format,sampleCount=1,usage=0){
  return device.createTexture({size,format,sampleCount,usage:usage|U.RENDER_ATTACHMENT})
 }
 const color=img(hdr,samples).createView(),depthView=img(depth,samples).createView();
 const scene=img(hdr,1,U.TEXTURE_BINDING).createView(),output=img(format,1,U.COPY_SRC);
 const source=output.createView(),sampler=device.createSampler({magFilter:'linear',minFilter:'linear'});
 const uniform=device.createBuffer({size:96,usage:B.UNIFORM|B.COPY_DST});
 const bind=(p,...args)=>device.createBindGroup({layout:p.getBindGroupLayout(0),entries:args.map((x,binding)=>x&&({binding,resource:binding<3?{buffer:x}:x})).filter(Boolean)});
 const postBind=bind(finish,uniform,null,null,scene,sampler);
 const startup={adapterMs:init,readyMs:ms(t()-start),identity};
 let active=null;
 async function load(name){
  if(active){await q.onSubmittedWorkDone();active.dispose();active=null}
  const start=t(),response=await fetch('./'+name+'.dat');
  if(!response.ok)throw Error(name+' '+response.status);
  const packed=await response.arrayBuffer(),network=ms(t()-start);
  const t2=t(),data=await new Response(new Blob([packed]).stream().pipeThrough(new DecompressionStream('gzip'))).arrayBuffer();
  const decoded=ms(t()-t2);
  const [magic,id,w,h,ai,av,ti,tv]=new Uint32Array(data,0,8);
  if(magic!==0x76313031||name!==['alps','dunes','reef'][id-2])throw Error('布景数据不匹配');
  const N=(w+1)*(h+1),fc=60,step=96+av*8;
  let offset=32,bytes=0;const list=[];
  const alloc=(size,usage,src=null)=>{
   const buf=device.createBuffer({size,usage:usage|B.COPY_DST});
   bytes+=size;list.push(buf);if(src)q.writeBuffer(buf,0,src);return buf;
  };
  function next(n,usage){if(!n)return null;const view=new Uint8Array(data,offset,n);offset+=n;return alloc(n,usage,view)}
  const field=next(4*(w+h+2+2*N+480*144),B.STORAGE);
  const forestIx=next(ti*4,B.INDEX),forest=next(tv*8,B.VERTEX);
  const personIx=next(ai*4,B.INDEX),person=alloc(av*8,B.VERTEX);
  if(data.byteLength!==offset+step*fc)throw Error('时间线长度不符');
  const poses=data.slice(offset);
  const vertices=alloc(32*N,B.STORAGE|B.VERTEX);
  // Indexed terrain strips in bounded blocks. Reject only blocks wholly outside
  // a view plane. The same two triangles per cell remain for visible terrain.
  const xyz=new Float32Array(data,32,w+h+2+N);
  const cells=[],batch=32,lanes=Math.ceil(w/batch);
  const indices=new Uint32Array(h*(2*w+3*lanes));
  let k=0;
  for(let j=0;j<h;j+=batch)for(let i=0;i<w;i+=batch){
   const y1=Math.min(j+batch,h),x1=Math.min(i+batch,w);
   let lo=1e8,hi=-1e8;
   for(let y=j;y<=y1;y++)for(let x=i;x<=x1;x++){
    const z=xyz[w+h+2+y*(w+1)+x];lo=Math.min(lo,z);hi=Math.max(hi,z);
   }
   const first=k;
   for(let y=j;y<y1;y++){
    const row=y*(w+1);
    for(let u=i;u<=x1;u++){indices[k++]=row+w+1+u;indices[k++]=row+u}
    indices[k++]=0xffffffff;
   }
   const lx=xyz[i],rx=xyz[x1],far=xyz[w+1+y1],near=xyz[w+1+j];
   // Hide tiles below the analytic water surface.
   if(id!==4||hi>=0)cells.push({first,end:k,x:(lx+rx)/2,y:(lo+hi)/2,z:(near+far)/2,
    dx:(rx-lx)/2,dy:(hi-lo)/2,dz:(near-far)/2});
  }
  if(k!==indices.length)throw Error('地形拓扑不完整');
  function terrain(pass,c){
   const planes=[];
   for(let a of [8,12])for(let sign of [-1,1]){
    let scale=c[3]*(a===8?540:960)/1088;
    const x=c[4]*scale+c[a]*sign,y=c[5]*scale+c[a+1]*sign,z=c[6]*scale+c[a+2]*sign;
    planes.push({x,y,z,d:x*c[0]+y*c[1]+z*c[2]-.05});
   }
   let start=-1,end=-1;
   for(const cell of cells){
    let ok=true;
    for(const p of planes){
     if(cell.x*p.x+cell.y*p.y+cell.z*p.z+cell.dx*Math.abs(p.x)+cell.dy*Math.abs(p.y)+cell.dz*Math.abs(p.z)<p.d){ok=false;break}
    }
    if(!ok)continue;
    if(cell.first!==end){
     if(start>=0)pass.drawIndexed(end-start,1,start);
     start=cell.first;
    }
    end=cell.end;
   }
   if(start>=0)pass.drawIndexed(end-start,1,start);
  }
  const terrainIx=alloc(indices.byteLength,B.INDEX,indices);
  q.writeBuffer(uniform,0,poses,0,96);
  const setup=device.createCommandEncoder(),compute=setup.beginComputePass();
  compute.setPipeline(expand);compute.setBindGroup(0,bind(expand,uniform,field,vertices));
  compute.dispatchWorkgroups(Math.ceil((w+1)/8),Math.ceil((h+1)/8));compute.end();
  q.submit([setup.finish()]);
  const groups=new Map([land,actor,trees,sky,water].map(p=>[p,p===sky||p===water?bind(p,uniform,field):bind(p,uniform)]));
  const collection={colorAttachments:[{view:color,resolveTarget:scene,loadOp:'clear',storeOp:'discard',clearValue:[0,0,0,1]}],
   depthStencilAttachment:{view:depthView,depthLoadOp:'clear',depthStoreOp:'discard',depthClearValue:0}};
  const redraw=(frame,shift=0)=>{
   const base=frame*step;
   const c=new Float32Array(poses,base,24).slice();
   if(shift)for(let j=0;j<3;j++)c[j]+=shift*c[8+j];
   q.writeBuffer(uniform,0,c);
   q.writeBuffer(person,0,poses,base+96,av*8);
   const enc=device.createCommandEncoder(),r=enc.beginRenderPass(collection);
   function set(p){r.setPipeline(p);r.setBindGroup(0,groups.get(p))}
   set(actor);r.setVertexBuffer(0,person);r.setIndexBuffer(personIx,'uint32');r.drawIndexed(ai);
   set(land);r.setVertexBuffer(0,vertices);r.setIndexBuffer(terrainIx,'uint32');terrain(r,c);
   if(ti){
    set(trees);r.setVertexBuffer(0,forest);r.setIndexBuffer(forestIx,'uint32');r.drawIndexed(ti);
    set(water);r.draw(4);
   }
   set(sky);r.draw(3);r.end();
   const post=enc.beginRenderPass({colorAttachments:[{view:source,loadOp:'clear',storeOp:'store',clearValue:[0,0,0,1]}]});
   post.setPipeline(finish);post.setBindGroup(0,postBind);post.draw(3);post.end();
   enc.copyTextureToTexture({texture:output},{texture:ctx.getCurrentTexture()},size);
   q.submit([enc.finish()]);
  };
  await q.onSubmittedWorkDone();
  const prepared=ms(t()-start);
  async function draw(frame,shift=0){
   const start=t();redraw(frame,shift);await q.onSubmittedWorkDone();
   if(errors.length)throw Error(errors[0]);return ms(t()-start);
  }
  const first=await draw(30);
  const stats={...startup,scene:name,networkMs:network,inflateMs:decoded,prepareMs:prepared,firstFrameMs:first,loadToFirstMs:ms(t()-start),
   packedBytes:packed.byteLength,rawBytes:data.byteLength,poseBytes:poses.byteLength,bufferBytes:bytes+96,
   attachmentBytes:540*960*(8*4+4*4+8+4),triangles:2*w*h+(ti+ai)/3,gate:size,samples};
  active={draw,stats,dispose(){for(let b of list)b.destroy()}};
  return active;
 }
 async function read(monitor=null){
  const pitch=2304,n=pitch*960,bytes=device.createBuffer({size:n,usage:B.COPY_DST|B.MAP_READ});
  const enc=device.createCommandEncoder();
  enc.copyTextureToBuffer({texture:output},{buffer:bytes,bytesPerRow:pitch},size);
  q.submit([enc.finish()]);await bytes.mapAsync(GPUMapMode.READ);
  const a=new Uint8Array(bytes.getMappedRange()),out=new Uint8ClampedArray(540*960*4);
  for(let j=0;j<960;j++)out.set(a.subarray(j*pitch,j*pitch+2160),j*2160);
  if(format==='bgra8unorm')for(let i=0;i<out.length;i+=4){let red=out[i+2];out[i+2]=out[i];out[i]=red}
  bytes.destroy();
  if(monitor){monitor.getContext('2d').putImageData(new ImageData(out,540,960),0,0);return}
  const c=document.createElement('canvas');c.width=540;c.height=960;
  c.getContext('2d').putImageData(new ImageData(out,540,960),0,0);
  return c.toDataURL('image/png').split(',')[1];
 }
 return {startup,load,read,errors,destroy:()=>device.destroy()};
}

// Assert exact state recovery in shuffled order. This does not rasterize.
import {resolve,join} from 'node:path';
import {pathToFileURL} from 'node:url';
import {readFileSync} from 'node:fs';
import {gunzipSync} from 'node:zlib';
import {createHash} from 'node:crypto';
import assert from 'node:assert/strict';
const root=resolve(process.argv[2]),{address,direct}=await import(pathToFileURL(join(root,'three/director.js')));
const names=['alps','dunes','reef'];
const sum=bytes=>createHash('sha256').update(bytes).digest('hex');
assert.throws(()=>address(NaN));
for(const [t,i] of [[-3,0],[0,0],[4.9999,0],[5,1],[9.9999,1],[10,2],[15,2],[18,2]])assert.equal(address(t).index,i);
const state=names.map((name,index)=>{
 const file=gunzipSync(readFileSync(join(root,'webgpu',name+'.dat')));
 const data=file.buffer.slice(file.byteOffset,file.byteOffset+file.length);
 const [magic,id,w,h,ai,av,ti,tv]=new Uint32Array(data,0,8);
 assert.equal(magic,0x76313031);assert.equal(id,index+2);
 const step=96+av*8,offset=32+4*(w+h+2+2*(w+1)*(h+1)+480*144+ti)+tv*8;
 const actorIndex=new Uint32Array(data,offset,ai);
 const poses=data.slice(offset+ai*4);
 assert.equal(poses.byteLength,60*step);
 const director=direct({actorIndex,poses,step,ai,av,ti,cells:[]});
 return {director,poses,step};
});
const result={sceneCount:3,sourceFrames:180,orders:['ascending','descending','shuffled'],checked:0,subframes:0};
for(const step of [1,-1,73])for(let i=0;i<180;i++){
 const n=(180+i*step)%180,k=n%60,t=(n+.5)/12;
 const a=address(t);
 assert.equal(a.index,Math.floor(n/60));assert.ok(Math.abs(a.frame-k)<1e-9);
 const {director,poses,step:stride}=state[a.index];
 const serialize=({c,vertices})=>sum(Buffer.concat([Buffer.from(c.buffer,c.byteOffset,c.byteLength),Buffer.from(vertices.buffer,vertices.byteOffset,vertices.byteLength)]));
 if(k<59){
  const half=serialize(director.seek(k+.5));
  director.seek(59-k,{neutral:true,hideActor:true,shift:.7,yaw:-4});
  assert.equal(serialize(director.seek(k+.5)),half);result.subframes++;
 }
 const got=director.seek(a.frame);
 assert.equal(serialize(got),sum(new Uint8Array(poses,stride*k,stride)),String(n));
 result.checked++;
}
for(const {director} of state)director.dispose();
console.log(JSON.stringify(result,null,2));

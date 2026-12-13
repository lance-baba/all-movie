import * as T from './three.js'
import {create} from './engine.js'
export async function start(canvas,width,lite,notify=()=>{}){
 const r=new T.WebGLRenderer({canvas,preserveDrawingBuffer:true,alpha:false})
 const shots=await fetch('timeline.json').then(x=>x.json())
 const scenes={},maps={}
 for(let k of ['blue','floor','lime','iron'])for(let suffix of ['','-nr'])maps[k+suffix]=k+suffix+'.webp'
 async function load(name){
  const data=new Uint8Array(await fetch(name+'.bin').then(x=>x.arrayBuffer()))
  let b=''
  for(let x of data)b+=String.fromCharCode(x)
  scenes[name]=await create(canvas,name,{maps,cache:btoa(b)},width,r,lite)
  notify(name)
 }
 for(let k of ['rail','works'])await load(k)
 function draw(t){
  const c=shots.find(x=>t<x.end)||shots.at(-1)
  const stats=scenes[c.scene](t,c)
  return {id:c.id,stats}
 }
 return {shots,draw}
}

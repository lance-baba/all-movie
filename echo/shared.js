import * as T from './three.js'
export function texture(){
 let x=573
 const b=new Uint8Array(512*512*4)
 for(let i=0;i<b.length;i++)b[i]=(x=x*16807%2147483647)%256
 const q=new T.DataTexture(b,512,512);q.wrapS=q.wrapT=T.RepeatWrapping
 q.generateMipmaps=true;q.minFilter=T.LinearMipMapLinearFilter;q.magFilter=T.LinearFilter;q.needsUpdate=true;return q
}

import * as T from 'three'
export function kit(scene,seed){
 const rnd=()=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296)
function group(p=scene,x=0,y=0,z=0){let a=new T.Group;p.add(a);a.position.set(x,y,z);return a}
function mesh(p,geo,m,x=0,y=0,z=0){let a=new T.Mesh(geo,typeof m=='number'?new T.MeshStandardMaterial({color:m}):m);p.add(a);a.position.set(x,y,z);return a}
const box=(p,m,x,y,z,w,h,d)=>mesh(p,new T.BoxGeometry(w,h,d),m,x,y,z),cyl=(p,m,x,y,z,r,h,r2=r,n=20)=>mesh(p,new T.CylinderGeometry(r,r2,h,n),m,x,y,z),basic=color=>new T.MeshBasicMaterial({color}),solid=(color,metalness=.1,roughness=.6)=>new T.MeshStandardMaterial({color,metalness,roughness})
function texture(w,h,fn){let c=document.createElement('canvas');c.width=w;c.height=h;fn(c.getContext('2d'),w,h);let a=new T.CanvasTexture(c);a.colorSpace=T.SRGBColorSpace;return a}
let blur=texture(128,128,c=>{let g=c.createRadialGradient(64,64,0,64,64,64);for(let [r,v] of [[0,1],[.06,.88],[.2,.38],[.48,.1],[1,0]])g.addColorStop(r,'rgba(255,255,255,'+v+')');c.fillStyle=g;c.fillRect(0,0,128,128)})
function glow(p,x,y,z,w,h,color,a=1){let m=new T.SpriteMaterial({map:blur,blending:T.AdditiveBlending,transparent:true,color,opacity:a,depthWrite:false,fog:false}),o=new T.Sprite(m);o.position.set(x,y,z);o.scale.set(w,h,1);p.add(o);return o}

 return {group,mesh,box,cyl,basic,solid,texture,glow,rnd}
}

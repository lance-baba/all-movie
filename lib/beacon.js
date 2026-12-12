// Lighthouse originally built for 海底公路
import * as T from 'three'
import {kit} from 'tools'
export function beacon(scene){
 const {group,solid,mesh,cyl,rnd,glow}=kit(scene,580)
 const steel=solid(0x2a3339),black=solid(0x0b111a),white=new T.MeshBasicMaterial({color:0xffdfa2})
 white.color.multiplyScalar(6)
 const {PI,cos,sin}=Math
let lighthouse=group(),chalk=solid(0xdacdb2),rust=solid(0x88291d)
for(let i=0;i<6;i++)cyl(lighthouse,i%2?rust:chalk,0,i*2.7+1.35,0,2.48-i*.21,2.71,2.69-i*.21)
for(let h of [16.2,18.72])cyl(lighthouse,black,0,h,0,2.19,.33)
cyl(lighthouse,white,0,17.4,0,1.36,2.14)
cyl(lighthouse,rust,0,19.55,0,.22,1.6,2.28)
for(let i=0;i<12;i++)cyl(lighthouse,black,1.45*cos(i*PI/6),17.4,1.45*sin(i*PI/6),.068,2.46)
for(let i=0;i<52;i++){let rock=mesh(lighthouse,new T.DodecahedronGeometry(.47+rnd()*1.68,1),steel,rnd()*5-2.5,-.25,rnd()*14-7);rock.rotation.set(rnd(),rnd(),rnd())}

let beacon=glow(lighthouse,0,17.4,1.65,21,12,0xffd897)

 return {model:lighthouse,animate(t){beacon.material.opacity=.46+1.7*Math.max(0,Math.cos(1.7*t))**18}}
}

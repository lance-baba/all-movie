import * as T from 'three'
import {shader} from 'shared'
export function buildGarage(U,box,wall,metal,lit){
 const safety=shader(U,`
 void main(){
  float band=step(.52,fract((P.y+P.z*.76+P.x*.8)*3.));
  vec3 c=mix(vec3(.016),vec3(.86,.39,.038),band);
  gl_FragColor=vec4(mist(c*(indirect(P,N)+direct(P,N,false)+.018)),1.);
 }`)
 const door=shader(U,`
 void main(){
  float rib=sin(P.y*67.);
  vec3 nrm=normalize(N+vec3(0.,.44*rib,0.));
  vec3 c=vec3(.08,.14,.16)*(.72+.28*cos(P.y*67.));
  c*=direct(P,nrm,false)+indirect(P,nrm)+.03;
  gl_FragColor=vec4(mist(c),1.);
 }`)
 const pipe=shader(U,`void main(){
 vec3 c=vec3(.48,.032,.012)*(direct(P,N,false)+indirect(P,N)+.02);
 gl_FragColor=vec4(mist(c),1.);
 }`)
 const green=lit(.04,2.6,1.25),orange=lit(2.1,.28,.025)
 // Stencilled level marks are applied to architectural faces only.
 function sign(label){
  let c=document.createElement('canvas');c.width=512;c.height=216
  let ctx=c.getContext('2d');ctx.fillStyle='#11292e';ctx.fillRect(0,0,512,216)
  ctx.fillStyle='#d4eee0';ctx.font='bold 138px sans-serif';ctx.textAlign='center';ctx.fillText(label,256,138)
  ctx.font='bold 30px sans-serif';ctx.fillText('P A R K I N G    /    0 7',256,188)
  let map=new T.CanvasTexture(c);map.colorSpace=T.SRGBColorSpace
  return new T.MeshBasicMaterial({map})
 }
 const label=sign('B2   ↑')
 box(wall,1.45,4.18,0,12.6,.42,360)
 for(let x of [-2.11,-1.82,4.82])box(pipe,x,3.56,0,.106,.105,320)
 for(let x of [.4,1.55])box(metal,x,3.69,0,1.12,.43,320)
 for(let k of [-1,1]){
  let x=1.45+k*5.7
  box(wall,x,2.,0,.4,4.,360)
  for(let z=-96;z<=96;z+=6){
   box(door,x-k*.23,1.86,z,.09,3.46,5.13)
   box(wall,x-k*.48,1.96,z+3,.68,3.92,.96)
   box(safety,x-k*.48,1.26,z+3,.692,.72,.984)
   box((z%18===0)?orange:green,x-k*.847,2.44,z+3,.065,.089,.58)
   box(metal,x-k*.38,3.37,z,.32,.21,5.18)
   box(metal,x-k*.49,3.04,z,.067,.071,5.12)
  }
 }
 for(let z=-96;z<=96;z+=6){
  box(wall,1.45,3.79,z+3,11.25,.46,.83)
  box(metal,1.45,3.46,z+3,8.38,.09,.095)
  if(z%24===0){
   box(label,1.65,3.12,z+3,1.34,.567,.121)
   box(green,1.65,2.822,z+3,1.36,.025,.14)
  }
 }
 for(let z of [-90,90])box(wall,1.45,2,z,12,4,.4)
}

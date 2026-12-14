import {readFileSync} from 'node:fs'
const defaults=JSON.parse(readFileSync(new URL('take.json',import.meta.url))).params
const sat=x=>Math.min(1,Math.max(0,x))
const smooth=x=>sat(x)**2*(3-2*sat(x))
export function sampleBeam(t,params={}){
 const {path,fade,radius,focus}=Object.assign({},defaults,params)
 const [a,b,c,d]=fade
 const active=path.find(([p,q])=>t>=p/24&&t<q/24)
 const x=active?active[2]+active[3]*smooth((24*t-active[0])/(active[1]-active[0])):.08+.08*Math.sin(t*2.97)
 return {x,y:.08*Math.cos(t*1.76)+.016*Math.sin(t*6),strength:smooth((t-a)/(b-a))*smooth((t-d)/(c-d)),radius:active?.[0]===660?focus:radius}
}

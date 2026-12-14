import {readFileSync} from 'node:fs'
const defaults=JSON.parse(readFileSync(new URL('take.json',import.meta.url))).params
const sat=x=>Math.min(1,Math.max(0,x))
const smooth=x=>sat(x)**2*(3-2*sat(x))
const flash=x=>Math.exp(-(x*x))
export function sampleCircuit(t,params={}){
 const {off,on,width,frequency,phase}=Object.assign({},defaults,params)
 const [a,b]=t<(off[1]+on[0])/2?off:on
 const u=smooth((t-a)/(b-a))
 const work=a===off[0]?(1-u)*(1-.36*flash((t-a+.15)/width)):Math.max(u,.37*flash((t-a+.12)/width))
 const pulse=sat(Math.cos(frequency*t))**10+.7*sat(Math.cos(frequency*t-phase))**12
 return {work,pulse}
}

// Inputs in metres. Local Y is up. Output is a horizontal offset from a supported rest pose.
import {sample,library} from './motion.mjs'
import {readFileSync} from 'node:fs'
const defaults=JSON.parse(readFileSync(new URL('take.json',import.meta.url))).params
export function sampleSignal(t,params={}){
 const {events,decay,frequency,axis,amount,gain}=Object.assign({},defaults,params)
 const carrier=sample('shake',library.shake.props[0],.84+t%1.61).nodes.body[2]/.00182
 const drive=t<3.25?.13:t>12&&t<15?.22:0
 const kick=events.reduce((x,k)=>x+(t<k?0:Math.exp(-decay*(t-k))*Math.sin(frequency*(t-k))),0)
 const swing=Math.max(-1,Math.min(1,carrier*drive+kick*gain))
 return {swing,translation:axis.map(v=>v*swing*amount),gritAges:events.map(k=>t-k).filter(u=>u>=0&&u<=.76)}
}

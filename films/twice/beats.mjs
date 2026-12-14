import {sample,library} from '../../lib/actions/motion.mjs'
const knock=[.25,1.125,2.125,18.25,19.125,20.125,37.125,39]
const damp=t=>t<0?0:Math.exp(-7*t)*Math.sin(43*t)
for(let i=0;i<1080;i++){
 const t=(i+.5)/24
 const carrier=sample('shake',library.shake.props[0],.84+t%1.61).nodes.body[2]/.00182
 const kick=knock.reduce((x,k)=>x+damp(t-k),0)
 const drive=t<3.25?.13:t>12&&t<15?.22:0
 console.log(Math.max(-1,Math.min(1,carrier*drive+kick*1.15)))
}

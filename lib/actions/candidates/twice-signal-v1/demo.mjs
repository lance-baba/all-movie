import {sampleSignal} from './rig.mjs'
const params=JSON.parse(process.argv[2]??'{}')
for(let f=0;f<1080;f++)console.log(JSON.stringify(sampleSignal((f+.5)/24,params)))

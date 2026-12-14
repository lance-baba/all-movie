import {sampleCircuit} from './rig.mjs'
const params=JSON.parse(process.argv[2]??'{}')
for(let f=0;f<1080;f++)console.log(JSON.stringify(sampleCircuit((f+.5)/24,params)))

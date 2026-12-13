import fs from 'node:fs'
const tracks=new Function(fs.readFileSync('sound.js','utf8')+';return soundtrack()')()
const audio=new Int16Array(tracks[0].length*2)
for(let i=0;i<audio.length;i++)audio[i]=Math.round(tracks[i%2][i>>1]*32767)
process.stdout.write(new Uint8Array(audio.buffer))

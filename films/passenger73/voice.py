from pathlib import Path
from scipy.io import wavfile
import sherpa_onnx as so,os,numpy as np,json
p=Path(os.environ['KOKORO'])
out=Path(os.environ['D'])/'voice'
out.mkdir(exist_ok=True,parents=True)
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(p/'lexicon-zh.txt'),lang='zh')
tts=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=3)))
lines=[(float(t),s) for t,s in (l.split('\t') for l in Path('script.tsv').read_text().splitlines())]
cues=[]
for i,(start,s) in enumerate(lines):
 if os.getenv("PICK") and i not in list(map(int,os.environ["PICK"].split())):
  sr,a=wavfile.read(out/f"{i}.wav");cues.append([start,round(start+len(a)/sr,3),s]);continue
 gap=(lines[i+1][0] if i+1<len(lines) else 179)-start
 speed=.96 if len(s)>10 else .91
 for iteration in range(4):
  r=tts.generate(s,sid=60,speed=speed)
  a=np.array(r.samples)
  loc=np.flatnonzero(abs(a)>.015*abs(a).max())
  a=a[max(0,loc[0]-1200):loc[-1]+1700]
  if len(a)/24000<gap-.24:break
  speed*=len(a)/24000/(gap-.35)
 assert len(a)/24000<gap-.1
 print(i,round(speed,2),round(len(a)/24000,2),s,flush=True)
 wavfile.write(out/f'{i}.wav',24000,np.int16(np.clip(a,-1,1)*32000))
 cues.append([start,round(start+len(a)/24000,3),s])
Path('cues.json').write_text(json.dumps(cues,ensure_ascii=False,indent=1)+'\n')

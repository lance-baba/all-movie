"""Pickups after the rough. Run with a copy of line*.wav and lines.json in D."""
import os,json
from pathlib import Path
import numpy as np,sherpa_onnx as so
from scipy.io import wavfile
p=Path(os.environ['KOKORO'])
D=Path(os.environ['D'])
records=json.loads((D/'lines.json').read_text())
lines=[
 (7,28.68,60,.84,'听得见的话，请再敲两下！'),
 (8,40.03,60,1.02,'下面有人！'),
 (9,41.46,60,1.03,'快把担架抬过来！')]
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(p/'lexicon-zh.txt'),lang='zh')
tts=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=2)))
for i,start,sid,speed,text in lines:
 r=tts.generate(text,sid=sid,speed=speed)
 a=np.array(r.samples)
 good=np.flatnonzero(abs(a)>abs(a).max()*.016)
 a=a[max(0,good[0]-440):good[-1]+1300]
 a=a/(np.max(abs(a))+.001)
 wavfile.write(D/f'line{i}.wav',24000,np.int16(np.clip(a,-1,1)*31600))
 end=round(start+len(a)/24000,3)
 records[i]=[start,end,sid,text]
 print(i,start,end,sid,text,flush=True)
(D/'lines.json').write_text(json.dumps(records,indent=2,ensure_ascii=False))

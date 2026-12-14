"""Mandarin field dialogue, two generic voices from Kokoro v1.1-zh."""
import os,json,hashlib
from pathlib import Path
import numpy as np,sherpa_onnx as so
from scipy.io import wavfile
p=Path(os.environ['KOKORO'])
D=Path(os.environ['D'])
lines=[
 (4.03,46,1.04,'六号车，搜索结束，准备撤离。'),
 (9.69,60,1.13,'等等！'),
 (10.76,60,1.11,'把机器关了！'),
 (12.86,46,1.07,'收到。'),
 (21.34,60,.98,'听见了吧？'),
 (23.32,46,.97,'在楼板下面。'),
 (25.64,60,.93,'里面的人，能听见吗？'),
 (28.85,60,.94,'听得见，就再敲两下！'),
 (40.06,60,1.16,'有回应！'),
 (41.41,60,1.18,'快，担架！')]
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(p/'lexicon-zh.txt'),lang='zh')
tts=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=2)))
records=[]
for i,(start,sid,speed,text) in enumerate(lines):
 r=tts.generate(text,sid=sid,speed=speed)
 a=np.array(r.samples)
 good=np.flatnonzero(abs(a)>abs(a).max()*.016)
 a=a[max(0,good[0]-440):good[-1]+1300]
 a=a/(np.max(abs(a))+.001)
 wavfile.write(D/f'line{i}.wav',24000,np.int16(np.clip(a,-1,1)*31600))
 end=round(start+len(a)/24000,3)
 records.append([start,end,sid,text])
 print(i,start,end,sid,text,flush=True)
(D/'lines.json').write_text(json.dumps(records,indent=2,ensure_ascii=False))

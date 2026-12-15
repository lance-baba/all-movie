"""Generic Kokoro voices for a fictional family."""
import os,json
from pathlib import Path
import numpy as np,sherpa_onnx as so
from scipy.io import wavfile
p=Path(os.environ['KOKORO'])
d=Path(os.environ['D'])
lines=[
 (.12,1.57,3,1.16,'爸，不许松手。'),
 (1.66,2.24,10,.99,'好。'),
 (4.08,5.12,10,.99,'在那之前，'),
 (5.19,7.76,10,.99,'她一个人，连半米都不敢飞。'),
 (22.94,24.76,3,1.16,'爸爸，抓紧我。')]
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(p/'lexicon-zh.txt'),lang='zh')
tts=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=2)))
log=[]
for i,(start,stop,sid,pitch,text) in enumerate(lines):
    speed=.91/pitch
    for attempt in range(4):
        v=tts.generate(text,sid=sid,speed=speed)
        x=np.array(v.samples)
        good=np.flatnonzero(abs(x)>abs(x).max()*.012)
        x=x[max(0,good[0]-240):good[-1]+880]
        duration=len(x)/(24000*pitch)
        if duration<=stop-start:break
        speed*=duration/(stop-start)*1.025
    if duration>stop-start:raise ValueError(text)
    wavfile.write(d/f'v{i}.wav',int(24000*pitch),np.int16(x*30000/abs(x).max()))
    log.append([start,round(start+duration,3),sid,text])
    print(log[-1],speed,flush=True)
(d/'lines.json').write_text(json.dumps(log,indent=2,ensure_ascii=False))

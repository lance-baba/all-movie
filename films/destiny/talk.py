"""Mandarin scratch tracks for four fictional roles."""
import os,json
from pathlib import Path
import numpy as np,sherpa_onnx as so
from scipy.io import wavfile
p=Path(os.environ['KOKORO'])
d=Path(os.environ['D'])
from story import lines,duration as length
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(p/'lexicon-zh.txt'),lang='zh')
tts=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=2)))
log=[]
for i,(start,sid,text) in enumerate(lines):
    if i<int(os.getenv("BEGIN",0)):continue
    stop=(lines[i+1][0] if i+1<len(lines) else length)-.20
    if i==9:stop=38.92
    if i==15:stop=60.45
    if i==29:stop=122.58
    if i==36:stop=145.18
    if i==40:stop=161.95
    pitch={10:.954,3:1.02,0:.98,9:.87}[sid]
    speed=.94/pitch
    for attempt in range(4):
        v=tts.generate(text.replace('/',''),sid=sid,speed=speed)
        x=np.array(v.samples)
        good=np.flatnonzero(abs(x)>abs(x).max()*.012)
        x=x[max(0,good[0]-240):good[-1]+880]
        duration=len(x)/(24000*pitch)
        if duration<=stop-start:break
        speed*=duration/(stop-start)*1.025
    if duration>stop-start:pitch*=duration/(stop-start);duration=stop-start
    wavfile.write(d/f'v{i}.wav',int(24000*pitch),np.int16(x*30000/abs(x).max()))
    log.append([start,round(start+duration,3),sid,text])
    print(log[-1],speed,flush=True)
(d/os.getenv('LOG','lines.json')).write_text(json.dumps(log,indent=2,ensure_ascii=False))

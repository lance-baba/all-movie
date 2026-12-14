"""Generic Kokoro voices for a fictional family and station loudspeaker."""
import os,json
from pathlib import Path
import numpy as np,sherpa_onnx as so
from scipy.io import wavfile
p=Path(os.environ['KOKORO'])
d=Path(os.environ['D'])
lines=[
 (0.08,2.48,10,1.,'我儿子失踪了二十年。'),
 (2.65,5.85,0,1.,'陈小满的家长，请到一号站台。'),
 (6.06,8.82,0,1.,'男孩六岁，穿黄色雨衣。'),
 (9.1,9.98,10,1.,'六岁？'),
 (10.34,13.05,10,1.,'他今年，应该二十六了。'),
 (14.13,14.98,3,1.22,'妈妈？'),
 (15.31,17.93,3,1.22,'你的头发，怎么全白了？')]
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(p/'lexicon-zh.txt'),lang='zh')
tts=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=2)))
log=[]
for i,(start,stop,sid,pitch,text) in enumerate(lines):
    speed=.96/pitch
    for attempt in range(4):
        v=tts.generate(text,sid=sid,speed=speed)
        x=np.array(v.samples)
        good=np.flatnonzero(abs(x)>abs(x).max()*.012)
        x=x[max(0,good[0]-240):good[-1]+880]
        duration=len(x)/(24000*pitch)
        if duration<=stop-start:break
        speed*=duration/(stop-start)*1.025
    if duration>stop-start:raise ValueError(text)
    wavfile.write(d/f'line{i}.wav',int(24000*pitch),np.int16(x*30000/abs(x).max()))
    log.append([start,round(start+duration,3),sid,text])
    print(log[-1],speed,flush=True)
(d/'lines.json').write_text(json.dumps(log,indent=2,ensure_ascii=False))

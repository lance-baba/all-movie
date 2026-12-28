"""Use the series' stock audition voices. Run inside minute/."""
from pathlib import Path
import os, sys
import numpy as np
import sherpa_onnx as s
from scipy.io import wavfile
folder=Path(os.getenv("VOICE_MODEL","/tmp/vits-zh-hf-fanchen-C"))
model=s.OfflineTtsVitsModelConfig(model=str(next(folder.glob("*.onnx"))),tokens=str(folder/'tokens.txt'),lexicon=str(folder/'lexicon.txt'),dict_dir=str(folder/'dict'))
tts=s.OfflineTts(s.OfflineTtsConfig(model=s.OfflineTtsModelConfig(vits=model,num_threads=3)))
lines=[line.split('\t') for line in Path("lines.tsv").read_text().splitlines()]
Path('voice').mkdir(exist_ok=True)
for i,(start,role,line) in enumerate(lines):
    sid={'邻居':11,'小周':95,'妻子':3}[role]
    out=Path('voice')/f'{i:02}.wav'
    stamp=out.with_suffix('.txt')
    cue=f"{sid} {line}"
    if not out.exists() or not stamp.exists() or stamp.read_text()!=cue:
        a=tts.generate(line, sid=sid, speed=1.0)
        x=np.asarray(a.samples)
        v=np.flatnonzero(np.abs(x)>.012)
        x=x[max(0,v[0]-680):v[-1]+1200]
        wavfile.write(out,a.sample_rate,(x/(np.abs(x).max()+1e-6)*28000).astype(np.int16))
        stamp.write_text(cue)
    sr,x=wavfile.read(out)
    gap=(float(lines[i+1][0]) if i+1<len(lines) else 60)-float(start)-len(x)/sr
    print(i, role, line, round(len(x)/sr,3), 'gap',round(gap,3),flush=True)

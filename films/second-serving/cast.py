import glob,os
from pathlib import Path
import sherpa_onnx as s
from scipy.io.wavfile import write
import numpy as np
d=os.environ.get('VOICE_MODEL','/tmp/vits-zh-hf-fanchen-C')
v=s.OfflineTtsVitsModelConfig(model=glob.glob(d+'/*.onnx')[0],tokens=d+'/tokens.txt',lexicon=d+'/lexicon.txt',dict_dir=d+'/dict')
tts=s.OfflineTts(s.OfflineTtsConfig(model=s.OfflineTtsModelConfig(vits=v,num_threads=3)))
previous={int(f.stem):f.read_text() for f in Path('audio').glob('*.txt')}
for i,line in enumerate(Path('script.tsv').read_text().splitlines()):
    start,actor,word=line.split()
    out=Path('audio')/('%03d.wav'%i)
    if out.exists() and previous.get(i)==word:continue
    a=tts.generate(word,sid={'F':3,'M':95}[actor],speed=1.04+.025*np.sin(i))
    x=np.array(a.samples)
    print(i,word,round(len(x)/a.sample_rate,2))
    write(out,a.sample_rate,(x/(abs(x).max()+.0001)*28500).astype('int16'))
    out.with_suffix('.txt').write_text(word)

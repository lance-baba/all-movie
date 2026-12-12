from pathlib import Path
import os, numpy as np, sherpa_onnx as s,json
from scipy.io import wavfile
base=Path(__file__).resolve().parent
(base/'voices').mkdir(exist_ok=True)
os.chdir(os.environ['VOICEDIR'])
tts=s.OfflineTts(s.OfflineTtsConfig(model=s.OfflineTtsModelConfig(vits=s.OfflineTtsVitsModelConfig(model='vits-aishell3.onnx',tokens='tokens.txt',lexicon='lexicon.txt',noise_scale_w=.28),num_threads=2)))
data=[]
for j,line in enumerate((base/'lines.txt').read_text().splitlines()):
 a,who,words=line.split()
 # pronounce maritime terminology
 speech=words.replace('东岬','东甲').replace('一行字','一航字').replace('坨','驼').replace('返航','返航')
 y=tts.generate(speech,sid=10 if who=='父' else 0,speed=.94)
 x=np.array(y.samples);sr=y.sample_rate
 nz=np.where(abs(x)>.009)[0]
 x=x[max(0,nz[0]-int(sr*.055)):nz[-1]+int(sr*.23)]
 print(j,a,round(len(x)/sr,2),words,flush=True)
 wavfile.write(base/f'voices/{j}.wav',sr,(x/np.max(abs(x))*28000).astype('int16'))
 data.append([float(a),who,words,len(x)/sr])
(base/'vo.json').write_text(json.dumps(data,ensure_ascii=False))

from scipy.io import wavfile
import json,os,sys
from pathlib import Path
import sherpa_onnx as so,numpy as np
p=Path(sys.argv[1])
r=so.OfflineRecognizer.from_sense_voice(model=str(p/'model.int8.onnx'),tokens=str(p/'tokens.txt'),num_threads=1,use_itn=False,language='zh')
sr,v=wavfile.read(Path(os.environ['D'])/'mix.wav')
v=v.mean(axis=1)/32768.
for i,(a,t,s) in enumerate(json.load(open('cues.json'))):
 stream=r.create_stream()
 stream.accept_waveform(sr,np.pad(v[int(sr*a):int(sr*t)],(2400,7000)))
 r.decode_stream(stream)
 print(i,s,stream.result.text,flush=True)

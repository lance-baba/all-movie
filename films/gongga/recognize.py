from pathlib import Path
import sherpa_onnx as so
import sys,json
from scipy.io import wavfile
import numpy as np
p=Path(sys.argv[1])
r=so.OfflineRecognizer.from_sense_voice(model=str(next(p.glob('model*.onnx'))),tokens=str(p/'tokens.txt'),num_threads=2,use_itn=False,language='zh')
for i,(a,t,s) in enumerate(json.load(open('script.json'))):
 rate,x=wavfile.read(Path(sys.argv[2])/f'{i}.wav')
 stream=r.create_stream()
 stream.accept_waveform(rate,np.pad(x/32768.,(2400,7000)).astype('f'))
 r.decode_stream(stream)
 print(i,t,stream.result.text,flush=True)

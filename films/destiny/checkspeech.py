import sys
from scipy.io import wavfile
from scipy.signal import resample_poly
import numpy as np, sherpa_onnx as s
import os
root=os.environ['SENSE']+'/'
r=s.OfflineRecognizer.from_sense_voice(model=root+'model.int8.onnx',tokens=root+'tokens.txt',language='zh',num_threads=2)
for j in range(49):
 sr,x=wavfile.read(os.environ['D']+f'/v{j}.wav')
 y=resample_poly(x.astype('f')/32768,16000,sr)
 u=r.create_stream()
 u.accept_waveform(16000,np.pad(y,(4800,4800)));r.decode_stream(u);print(j,u.result.text,flush=True)

import numpy as np, sherpa_onnx as so, subprocess as sp, sys,json,os
from pathlib import Path
D=Path(os.environ['D'])
p=Path(os.environ['SENSEVOICE'])
r=so.OfflineRecognizer.from_sense_voice(model=str(p/'model.int8.onnx'),tokens=str(p/'tokens.txt'),num_threads=2,use_itn=True,language='zh')
a=np.frombuffer(sp.check_output(['ffmpeg','-loglevel','error','-i',sys.argv[1],'-ar','16000','-ac','1','-f','f32le','-']),dtype='<f4')
records=[]
for t,end,sid,line in json.loads((D/'lines.json').read_text()):
 s=r.create_stream()
 s.accept_waveform(16000,a[int((t-.21)*16000):int((end+.32)*16000)])
 r.decode_stream(s)
 records.append(dict(start=t,script=line,recognized=s.result.text))
print(json.dumps(records,ensure_ascii=False,indent=1))

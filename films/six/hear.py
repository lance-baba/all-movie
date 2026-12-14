from pathlib import Path
import numpy as np,sherpa_onnx as so,sys,json,subprocess as sp
p,d=map(Path,sys.argv[1:])
r=so.OfflineRecognizer.from_sense_voice(model=str(p/'model.int8.onnx'),tokens=str(p/'tokens.txt'),num_threads=1,use_itn=False,language='zh')
x=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',d/'six.mp4','-vn','-ar','16000','-ac','1','-f','f32le','-']),np.float32)
log=[]
for a,b,_,text in json.loads((d/'lines.json').read_text()):
    s=r.create_stream()
    s.accept_waveform(16000,np.pad(x[int(16000*a):int(16000*b)],(3200,6400)))
    r.decode_stream(s)
    print(text,s.result.text)
    log.append([text,s.result.text])
(d/'heard.json').write_text(json.dumps(log,ensure_ascii=False,indent=2))

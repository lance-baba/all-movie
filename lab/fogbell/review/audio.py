"""Check the isolated sound mix. This is not an audiovisual review."""
import subprocess as sp,os,json,hashlib
from pathlib import Path
from scipy.io import wavfile
import numpy as np
p=Path(os.environ['D'])/'sound.wav'
fs,s=wavfile.read(p)
assert fs==48000 and s.shape==(1440000,2)
log=sp.run(['ffmpeg','-nostdin','-hide_banner','-i',p,'-af','loudnorm=print_format=json','-f','null','-'],capture_output=True,text=True,check=True).stderr
data=json.loads(log[log.rindex('{'):log.rindex('}')+1])
def db(x):return float(10*np.log10(np.square(x.astype('f')/32768).mean()+1e-14))
def pan(t):
 q=s[round(t*fs):round((t+.24)*fs)]
 return round(db(q[:,1])-db(q[:,0]),2)
def sha(f):return hashlib.sha256(Path(f).read_bytes()).hexdigest()
report={'source':sha('sound.py'),'wave':sha(p),'seconds':len(s)/fs,'sample_rate':fs,'channels':s.shape[1],'LUFS':float(data['input_i']),'dBTP':float(data['input_tp']),'right_minus_left_dB_during_reply':[pan(10.125+k*.776) for k in range(3)],'scope':'Synthesized mix only, no video.'}
assert -22<report['LUFS']<-14 and report['dBTP']<-1
assert min(report['right_minus_left_dB_during_reply'])>1
print(report)
Path('review/mix.json').write_text(json.dumps(report,indent=2)+'\n')

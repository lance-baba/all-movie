from pathlib import Path
import numpy as np
from scipy.io import wavfile
import os
from scipy.signal import butter,sosfilt
import json
d=Path(os.environ['B'])
sr,x=wavfile.read(d/'effects.wav')
a=sosfilt(butter(4,3000,fs=sr,btype='high',output='sos'),x)
def rms(t):
 b=a[round(sr*t):round(sr*(t+.045))]
 return round(20*np.log10(np.mean(b*b)**.5+1.e-12),2)
rows=[]
for k in [82,106,120,130,140,149,158,170,230,237]:
 end=k==170 or k>=230
 at=(4. if k==82 else 2.38)
 line=[k*2, round(k/12,4),end,rms(k/12),rms((k+at)/12),rms((k+8)/12) if k<230 else None]
 rows.append(line)
 print(line)
assert rows[7][4] < rows[6][4]-20 and rows[7][5]<rows[6][5]-20
Path('review/foley.json').write_text(json.dumps(dict(source='effects track before mix',columns=['frame','time_s','dry','press_db','pit_window_db','bowl_window_db'],highpass_hz=3000,duration_ms=45,rows=rows),indent=2)+'\n')

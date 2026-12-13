import numpy as np,subprocess as sp,os
from pathlib import Path
root=Path(os.environ['D'])/'site'
log=[]
for file in sorted(root.glob('*.mp4')):
 pts=sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts_time','-of','csv=p=0',file])
 a=np.sort(np.fromstring(pts,sep='\n'))
 assert len(a)==(4320 if file.stem in ['lite','passenger73'] else 720)
 err=np.max(abs(a-np.arange(len(a))/24))
 assert err<.000001
 log.append(f'{file.name}: all {len(a)} PTS within {err*1e6:.4f} µs of 24 fps (ffprobe, rounded).')
def audio(name):
 return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i',root/name,'-map','0:a','-ac','1','-ar','24000','-f','f32le','-']),np.float32)
full=audio('lite.mp4')
assert np.array_equal(full,audio('passenger73.mp4'))
for i in range(6):
 segment=audio(f'p{i+1}.mp4')[:720000]
 c=np.corrcoef(segment,full[i*720000:(i+1)*720000])[0,1]
 assert c>.98,c
 log.append(f'p{i+1} mono audio versus matched full AAC segment, zero-lag correlation {c:.6f}')
def level(a,b):
 return 10*np.log10(np.mean(full[int(a*24000):int(b*24000)]**2)+1e-11)
for t in [.18,.59,1.01,60.08,60.41,60.74,64.38,64.75,157.75,158.14,158.55,165.62,166.14]:
 log.append(f'{t:6.2f}s knock 80ms RMS {level(t,t+.08):.1f} dBFS. Preceding 80ms {level(t-.08,t):.1f} dBFS.')
log.append(f'Wait 161–165s RMS {level(161,165):.1f} dBFS')
Path('review/timing.txt').write_text('\n'.join(log)+'\n')

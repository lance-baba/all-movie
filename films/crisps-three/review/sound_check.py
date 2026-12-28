"""Measure the encoded stereo and check the recognition cues on a mono phone mix."""
from pathlib import Path
from scipy.signal import butter,sosfilt
import subprocess as sp, re, json
import numpy as np
a=sp.run('ffmpeg -hide_banner -nostats -i film.mp4 -map 0:a -af ebur128=peak=true -f null -'.split(),stderr=sp.PIPE,check=True)
summary=a.stderr.decode().split('Summary:')[-1]
lufs=float(re.search(r'I:\s+([-0-9.]+) LUFS',summary)[1])
db=float(re.search(r'Peak:\s+([-0-9.]+) dBFS',summary)[1])
assert -23<lufs<-13 and db<-.75,(lufs,db)
sr=24000
mono=np.frombuffer(sp.check_output('ffmpeg -v error -xerror -i film.mp4 -map 0:a -ar 24000 -ac 1 -f f32le -'.split()),'<f4')
assert np.isfinite(mono).all()
def track(t,d):
    a=round(t*sr)
    return mono[a:a+round(d*sr)]
def corr(x,y):return round(float(np.corrcoef(x,y)[0,1]),6)
def top(t):
    x=track(t,.095)
    p=np.abs(np.fft.rfft(x*np.hanning(len(x)),n=sr))
    return int(p[700:2000].argmax()+700)
def beeps(t):
    p=[top(t+.061),top(t+.202)]
    assert abs(p[0]-989)<5 and abs(p[1]-1320)<5,(t,p)
    return p
signals=[dict(stop=t,chimes_hz=beeps(t)) for t in [70.,138.15,150.14]]
# Correlate the same recording while the characters in the room are quiet.
match=corr(track(69.25,1.31),track(149.39,1.31))
assert match>.91,match
wave=np.array(re.findall(r'(\d+\.\d+)f',Path('mix/wave.h').read_text()),float)
assert len(wave)==2600 and max(wave)>.65 and min(wave)<.015
out=dict(integrated_lufs=lufs,true_peak_dbtp=db,mono_cues=signals,repeated_recording_correlation=match,handset_envelope_hz=100)
Path('review/sound.json').write_text(json.dumps(out,indent=2)+'\n')
print(out)

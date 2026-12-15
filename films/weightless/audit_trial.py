"""Check the delivered files and every decoded video frame of this trial."""
from pathlib import Path
import hashlib, json, subprocess, sys
import numpy as np

base = Path(__file__).resolve().parent
site = Path(sys.argv[1])
report = json.loads((base / 'trial-report.json').read_text())
for name, digest in report['files'].items():
    if hashlib.sha256((site / name).read_bytes()).hexdigest() != digest:
        raise ValueError(name)
movie = site / 'flight.mp4'
def decode(*args):
    return subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',movie,*args,'-'])
raw = decode('-vf','scale=135:240','-pix_fmt','gray','-f','rawvideo')
luma = np.frombuffer(raw, np.uint8).reshape((348,240,135))
if len({frame.tobytes() for frame in luma}) != len(luma):
    raise ValueError('duplicate decoded image')
if luma.std((1,2)).min() < 1:
    raise ValueError('blank frame')
audio = np.frombuffer(decode('-ar','24000','-ac','2','-f','f32le'),np.float32)
windows = audio[:29*24000*2].reshape(29,24000,2)
if (windows.std(1) < 1.e-5).any():
    raise ValueError('silent channel for one second')
plan = json.loads((base / 'cut-plan.json').read_text())
for shot, (start,end) in enumerate(plan['cuts']):
    frames = luma[start//2:(end+1)//2].astype(np.int16)
    delta = np.abs(np.diff(frames,axis=0)).mean((1,2))
    print(f'{shot}  frames={len(frames)}  luma change min/max={delta.min():.2f}/{delta.max():.2f}')

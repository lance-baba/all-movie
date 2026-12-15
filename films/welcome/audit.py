"""Decode both cuts and check calculated clearances for this blocking only."""
import os,json,hashlib,subprocess as sp
import numpy as np
from pathlib import Path
b=Path(os.environ['D'])
a=b/'A.mp4'
def digest(f):
 with f.open('rb') as s:return hashlib.file_digest(s,'sha256').hexdigest()
def call(*args):return sp.check_output([str(q) for q in args])
def video(f):
 raw=call('ffmpeg','-v','error','-xerror','-i',f,'-vf','scale=90:160','-pix_fmt','gray','-f','rawvideo','-')
 return np.frombuffer(raw,np.uint8).reshape(264,160,90)
f=b/'site/watch.mp4'
v,s=json.loads(call('ffprobe','-v','error','-show_streams','-of','json',f))['streams']
assert (v['width'],v['height'],v['codec_name'],v['pix_fmt'],v['avg_frame_rate'])==(360,640,'h264','yuv420p','12/1')
assert (s['codec_name'],s['channels'])==('aac',2)
assert all(abs(float(o['duration'])-22)<.01 for o in [v,s])
va=video(a)
assert np.array_equal(va,video(f))
wave=np.frombuffer(call('ffmpeg','-v','error','-xerror','-i',f,'-map','0:a','-f','f32le','-'),np.float32)
assert .1<np.max(np.abs(wave))<1
# At the mouth, the nose has almost levelled out. Sweep all four tapered
# triangular surfaces against the cabinet's front and rear slot planes.
def unit(a):return a/np.linalg.norm(a)
minimum=1
for t in np.linspace(0,1,1201):
 w=1-t
 nose=np.array([-.263*w*w,2.478-.59*w*w,1.54-1.455*t])
 axis=unit(np.array([.53*w,1.18*w,-1.42]))
 u=unit(np.cross(axis,[0,1,0]));v=np.cross(u,axis)
 theta=np.sin(t*2*np.pi)*.29
 side=u*np.cos(theta)+v*np.sin(theta)
 up=v*np.cos(theta)-u*np.sin(theta)
 tail=nose-.204*axis
 for j in [-1,1]:
  edge=tail-.014*axis+side*.091*j+.024*up
  crease=tail+.011*j*side
  for end,mid in [(edge,crease),(crease,tail-.028*up),(edge,edge+.008*up)]:
   for v0,v1 in [(nose,end),(nose,mid),(end,mid)]:
    for depth in [.21,.235,.249]:
     if (v0[2]-depth)*(v1[2]-depth)>0 or abs(v1[2]-v0[2])<1e-10:continue
     p=v0+(v1-v0)*(depth-v0[2])/(v1[2]-v0[2])
     minimum=min(minimum,.195-abs(p[0]),.0365-abs(2.481-p[1]))
assert minimum>0
# Until the nose clears the front lip the plane stays horizontal.
# Whole paper at its deepest tilt ranges from y=2.450 to 2.510 for extraction.
before_lowering=.085+.343*.51-.249
assert before_lowering>0 and 2.478-.028>2.481-.0365 and 2.478+.032<2.481+.0365
print(json.dumps(dict(frames=len(va),seconds=22,matching_gray_90x160=True,
 withdrawal_before_lowering_mm=round(1000*before_lowering,2),sampled_inbound_margin_mm=round(1000*minimum,2),decoded_audio_peak=round(float(abs(wave).max()),4),
 sha256={k.name:digest(k) for k in [a,*sorted((b/'site').iterdir())]}),indent=2))

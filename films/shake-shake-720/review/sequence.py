"""Read back the rendered video for a frame-by-frame motion and timing pass."""
from pathlib import Path
from PIL import Image, ImageDraw
import json,subprocess as sp,numpy as np
out=Path('review')
x=sp.run(['ffmpeg','-hide_banner','-nostats','-i','film.mp4','-vf','blackdetect=d=0.08:pix_th=0.13,freezedetect=n=-48dB:d=0.22,scale=90:160','-pix_fmt','rgb24','-f','rawvideo','-'],capture_output=True,check=True)
notes=x.stderr.decode()
frames=np.frombuffer(x.stdout,np.uint8).reshape(480,160,90,3)
black=[l for l in notes.splitlines() if 'black_start' in l]
stalls=[l for l in notes.splitlines() if 'freeze_start' in l]
diffs=np.mean(np.abs(np.diff(frames.astype('f'),axis=0)),axis=(1,2,3))
cuts=json.load(open('profile.json'))['cuts']
averages=frames.mean(axis=(1,2,3))
report={'black':black,'stalls':stalls,'exact_repeat_pairs':np.where(diffs==0)[0].tolist(),'motion':[]}
for start,end in cuts:
 ix=start+int(np.argmax(diffs[start:end]))
 report['motion'].append(dict(start=start,end=end,max_change_after=ix,mean_abs_difference=round(float(diffs[ix]),3),brightness_jump=round(float(np.max(np.abs(np.diff(averages[start:end+1])))),2)))
(out/'sequence.json').write_text(json.dumps(report,indent=2)+'\n')
print(report['black'],report['stalls'],report['exact_repeat_pairs'])
for j in range(4):
 sheet=Image.new('RGB',(90*12,160*10))
 for i,arr in enumerate(frames[j*120:j*120+120]):
  sheet.paste(Image.fromarray(arr),(i%12*90,i//12*160))
 sheet.save(out/('seq-%d.jpg'%j),quality=91)
# Flag low-motion moments separately from decoding stalls, verifying every flagged pair.
assert not black and not report['exact_repeat_pairs']
if stalls:
 assert (out/'holds.json').exists(), "Inspect all flagged windows at full resolution"
 flagged=[round(float(l.split()[-1])*24) for l in stalls]
 durations=[float(l.split()[-1]) for l in notes.splitlines() if 'freeze_duration' in l]
 checked=json.loads((out/'holds.json').read_text())
 assert flagged==[x['first_frame'] for x in checked]
 assert len(durations)==len(checked) and all(len(x['above_seven_per_step'])>=round(24*dur) and min(x['above_seven_per_step'])>0 for x,dur in zip(checked,durations))
 report["reviewed_low_motion_seconds"]=list(zip([f/24 for f in flagged],durations))
 (out/'sequence.json').write_text(json.dumps(report,indent=2)+'\n')

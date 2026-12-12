import time,os,subprocess,json
from pathlib import Path
base=Path(__file__).resolve().parent;os.chdir(base)
out=base.parent/'dist/video';out.mkdir(exist_ok=True,parents=True)
frames=(base.parent/'dist/frames');frames.mkdir(exist_ok=True)
rows=[i.split() for i in open('edit')]
def frame(s,k):
 if s[1] in ('sea','deck'):
  p='s' if s[1]=='sea' else 'e'
  start=int(s[2])*12
  cap={30:60,50:30}.get(int(s[2]),1000)
  if int(s[2])==16: start=18*12
  return base/'broll'/f'{p}{start+min(cap-1,k):04d}.jpg'
 return frames/(str(round(float(s[0])*12)+(k if s[1] in ('F','D') else k//2*2))+'.jpg')
listing=[]
for j,(s,n) in enumerate(zip(rows,rows[1:])):
 length=round((float(n[0])-float(s[0]))*12)
 target=frames/f'shot{j:02}.mp4'
 listing.append("file '"+str(target)+"'\n")
 if target.exists():continue
 files=[frame(s,k) for k in range(length)]
 for f in files:
  if not f.exists() or f.stat().st_size<1000:raise ValueError(f)
 isprop=s[1] not in ('F','D','sea','deck')
 filt="scale=1280:720:flags=lanczos,crop=1280:640" if s[1] in ('sea','deck') else "scale=1280:640:flags=lanczos"
 rate=6 if isprop else 12
 vf=filt+",setsar=1,format=yuv420p,tpad=stop_mode=clone:stop_duration=0.5,framerate=fps=24:flags=0"
 cmd=['ffmpeg','-v','error','-y','-filter_threads','1','-threads','1','-framerate',str(rate),'-f','image2pipe','-vcodec','mjpeg','-i','-','-vf',vf,'-frames:v',str(length*2),'-c:v','libx264','-threads','2','-preset','ultrafast','-crf','13',str(target)]
 subprocess.run(cmd,input=b''.join(f.read_bytes() for f in files[::2 if isprop else 1]),check=True)
 print(j,target,flush=True)
(frames/'join.txt').write_text(''.join(listing))

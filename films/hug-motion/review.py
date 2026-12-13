"""Verify the delivered media, then derive the review sheet from actual encoded frames."""
import json,subprocess as sp,re,hashlib
from pathlib import Path
from PIL import Image
import numpy as np
s=json.load(open("story.json"))
fps=s["fps"];count=fps*s["duration"]
report={}
for fn,w in [('hug.mp4',720),('mobile.mp4',360)]:
    v,a=json.loads(sp.check_output(['ffprobe','-loglevel','error','-show_streams','-of','json',fn]))['streams']
    assert (v['width'],v['height'],v['codec_name'],a['codec_name'])==(w,w*16//9,'h264','aac')
    assert int(v['nb_frames'])==count and abs(float(a['duration'])-s['duration'])<.05
    log=sp.run(['ffmpeg','-hide_banner','-xerror','-i',fn,'-af','ebur128=peak=true','-f','null','-'],stderr=sp.PIPE,check=True).stderr.decode()
    peak=float(re.findall(r'Peak:\s+([-\d.]+) dBFS',log)[-1]); assert peak < -.5
    loud=float(re.findall(r'I:\s+([-\d.]+) LUFS',log)[-1])
    report[fn]=dict(frames=count,width=w,seconds=float(v['duration']),audio=float(a['duration']),peak=peak,LUFS=loud,sha256=hashlib.sha256(Path(fn).read_bytes()).hexdigest())
cmd=['ffmpeg','-v','error','-i','hug.mp4','-vf','scale=180:320','-pix_fmt','rgb24','-f','rawvideo','-']
frames=np.frombuffer(sp.check_output(cmd),np.uint8).reshape(count,320,180,3)
report['exact_adjacent_duplicates_180px']=int(np.all(frames[1:]==frames[:-1],axis=(1,2,3)).sum())
def grid(t,name,n):
    im=Image.new('RGB',(180*n,320*(len(t)//n)))
    for i,a in enumerate(t):
        im.paste(Image.fromarray(frames[round((a+s['intro'])*fps)]),(180*(i%n),320*(i//n)))
    im.save(name,quality=94)
grid([-.61,.68,1.3,3.59,5.76,6.6,7.62,8.56,10.35,12.9,14.2,16.48,17.8,18.25,18.63,19.8,21.3,21.73,22.51,24.1],'sheet.jpg',5)
grid([6.46,6.97,7.3,7.62,8.1,8.6,17.83,18.12,18.38,18.55,18.9,19.3],'contact.jpg',6)
sp.run(['ffmpeg','-loglevel','error','-y','-ss','21.1','-i','hug.mp4','-frames:v','1','-q:v','2','cover.jpg'],check=True)
print(report)
Path('review.json').write_text(json.dumps(report,indent=2)+'\n')

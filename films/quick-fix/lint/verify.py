from render import *
import re
check()
def probe(p):
 return json.loads(subprocess.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,duration,nb_frames','-of','json',p]))['streams']
v,a=probe('lint.mp4')
assert (v['width'],v['height'])==size and int(v['nb_frames'])==round(fps*total)
assert all(abs(float(s['duration'])-total)<.05 for s in [v,a])
assert abs(float(probe('roller.gif')[0]['duration'])-5)<.05
r=subprocess.run('ffmpeg -nostdin -hide_banner -xerror -i lint.mp4 -af ebur128=peak=true -f null -'.split(),stderr=subprocess.PIPE,check=True)
summary=r.stderr.decode().split('Summary:')[-1]
print(v,a,summary)
assert float(re.search(r'Peak:\s*([-\d.]+)',summary)[1])<-1

# Compare decoded images around the cut, including the upper band of each shot.
from PIL import ImageChops, ImageStat
indices=sorted(set([0,lead-1,lead]+[lead+round(a*fps)+1 for a,*_ in shots]))
select='+'.join(f'eq(n,{i})' for i in indices)
samples=subprocess.check_output(['ffmpeg','-v','error','-i','lint.mp4','-vf',f"select='{select}'",'-fps_mode','passthrough','-pix_fmt','rgb24','-f','rawvideo','-'])
stride=size[0]*size[1]*3
assert len(samples)==len(indices)*stride
for j,i in enumerate(indices):
 actual=Image.frombytes('RGB',size,samples[j*stride:(j+1)*stride])
 diff=ImageChops.difference(actual,movie_frame(i))
 assert max(ImageStat.Stat(diff).mean)<10,i
 assert max(ImageStat.Stat(diff.crop((30,54,460,112))).mean)<10,i
print('Checked title cut and shot starts:',indices)

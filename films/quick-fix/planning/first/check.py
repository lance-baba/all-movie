from motion import path
import subprocess as sp,json
from pathlib import Path
from PIL import Image,ImageDraw
for k,limit in [('r',84),('b',57),('y',29),('Y',84)]:
    prev=-23
    for c,y in path(k):
        assert Path('layers/%d_%03d.png'%(c,y)).is_file()
        assert prev<=y and y+13<=limit
        prev=y
assert [path(k)[-1][1] for k in 'rbyY']==[70,42,14,70]
movie='first-stop.mp4'
streams=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',movie]))['streams']
assert len(streams)==2 and all(abs(float(s['duration'])-28.5)<.04 for s in streams)
assert int(streams[0]['nb_frames'])==684
print('684 frames. 28.5s.',flush=True)
times=[2,5,6.1,7.3,8.8,10.5,12.5,13.56,14.34,14.94,16.09,17.85,22.53,24.39,25.55,27.9]
ids=[round(t*24) for t in times]
cmd=['ffmpeg','-v','error','-xerror','-i',movie,'-vf','select='+ '+'.join('eq(n\\,%d)'%i for i in ids)+',scale=216:384','-fps_mode','passthrough','-f','rawvideo','-pix_fmt','rgb24','-']
raw=sp.check_output(cmd)
out=Image.new('RGB',(864,1536))
N=216*384*3
assert len(raw)==16*N
for j in range(16):
    im=Image.frombytes('RGB',(216,384),raw[j*N:(j+1)*N])
    out.paste(im,(j%4*216,j//4*384))
out.save('review.jpg',quality=92)

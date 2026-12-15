"""Assemble 348 unique, independently rendered pictures. No frame interpolation."""
from pathlib import Path
import sys,subprocess as sp,json,hashlib,base64
from io import BytesIO
from PIL import Image
import numpy as np
def sha(f):return hashlib.sha256(f.read_bytes()).hexdigest()
def b64(b):return base64.b64encode(b).decode()
def run(*args):sp.run(list(map(str,args)),check=True)
def read(f):return json.loads(f.read_text())
root=Path(__file__).resolve().parent
cache,audio,dest=map(lambda a:Path(a).resolve(),sys.argv[1:])
doc=read(root/'cut-plan.json')
bind=read(cache/'binding.json')
assert bind['proof']==doc['proof']==sha(root/doc['study']/'review/proof.json')
assert bind['approval']==sha(root/doc['study']/'review/approval.json')
assert all(sha(root/f)==digest for f,digest in bind['sources'].items())
dest.mkdir()
records=[]
frames=[]
for i,(a,b) in enumerate(doc['cuts']):
    take={}
    for phase in ['test','controls','trial']:
        folder=cache/(phase+str(i))
        entry=read(folder/'record.json')
        assert entry['binding']==bind and entry['shot']==i
        for f,checksum in entry['files'].items():assert sha(folder/f)==checksum
        take[phase]=entry
    ims=[np.array(Image.open(next((cache/f'controls{i}'/str(m)).glob('*.ppm'))),dtype=np.float32) for m in [0,1,2,4,8,16,32]]
    take['deltas']=[round(float(abs(p-ims[0]).mean()),4) for p in ims[1:]]
    assert min(take['deltas'])>0
    n=(b+1-a)//2
    assert a==len(frames)*2 and len(take['trial']['files'])==n+1
    frames.extend([folder/(str(j)+'.ppm') for j in range(n)])
    records.append(take)
assert len(frames)==348 and len({sha(f) for f in frames})==348
movie=dest/'flight.mp4'
with sp.Popen(['ffmpeg','-v','error','-f','image2pipe','-framerate','12','-vcodec','ppm','-i','-','-i',str(audio),
        '-vf','transpose=1,crop=540:960,format=yuv420p,hqdn3d=1.8:1.2:2.1:1.6',
        '-c:v','libx264','-threads','3','-preset','slow','-crf','17','-g','36','-force_key_frames','3,6,11,16,21,26',
        '-profile:v','high','-level','3.1','-c:a','copy','-t','29','-movflags','+faststart',str(movie)],stdin=sp.PIPE) as proc:
    for f in frames:proc.stdin.write(f.read_bytes())
    proc.stdin.close()
    assert not proc.wait()
streams=json.loads(sp.check_output(['ffprobe','-v','error','-show_entries','stream=codec_name,width,height,duration,avg_frame_rate,nb_frames,channels','-of','json',movie]))['streams']
v,a=streams
assert (int(v['nb_frames']),v['avg_frame_rate'],v['width'],v['height'],v['codec_name'],a['codec_name'],a['channels'])==(348,'12/1',540,960,'h264','aac',2)
assert float(v['duration'])==float(a['duration'])==29
run('ffmpeg','-xerror','-loglevel','error','-i',movie,'-f','null','-')
def upright(f):
    with Image.open(f) as im:return im.transpose(Image.Transpose.ROTATE_270).crop((2,64,542,1024))
upright(frames[32]).save(dest/'cover.jpg',quality=93,optimize=True)
template=(root/'watch.html').read_text()
def html(file,screen,extra,link,label,script):
    page=template.replace('@@SCREEN@@',screen).replace('@@AUDIO@@',extra).replace('@@LINK@@',link).replace('@@LABEL@@',label).replace('@@LOAD@@',script)
    (dest/file).write_text(page)
html('index.html','<video id="media" controls playsinline webkit-playsinline preload="metadata" poster="cover.jpg"></video>','','frames.html','备用播放器',
     "player.src=unpack('"+b64(movie.read_bytes())+"','video/mp4');")
# MP4-independent phone fallback. Each atlas contains exactly one second.
sheets=[]
for j in range(29):
    pic=Image.new('RGB',(1080,1440))
    for k in range(12):pic.paste(upright(frames[j*12+k]).resize((270,480),Image.Resampling.LANCZOS),(270*(k%4),480*(k//4)))
    f=BytesIO();pic.save(f,'WEBP',quality=78,method=3)
    sheets.append(b64(f.getvalue()))
script="""const ctx=document.querySelector('canvas').getContext('2d');
const sheets=DATA.map(s=>{let im=new Image;im.src=unpack(s,'image/webp');return im});
let last=-1;
function draw(){let i=Math.min(347,Math.floor(player.currentTime*12)),k=i%12,im=sheets[Math.floor(i/12)];
if(last!==i && im.naturalWidth){ctx.drawImage(im,k%4*270,Math.floor(k/4)*480,270,480,0,0,270,480);last=i}
requestAnimationFrame(draw)}
draw();
""".replace('DATA',json.dumps(sheets))
script+="player.src=unpack('"+b64(audio.read_bytes())+"','audio/mp4');"
html('frames.html','<canvas width="270" height="480"></canvas>','<audio controls id="media"></audio>','./','标准播放器',script)
(cache/'report.json').write_text(json.dumps(dict(streams=streams,records=records,files={p.name:sha(p) for p in dest.iterdir()}),indent=2)+'\n')
print(streams)

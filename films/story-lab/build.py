"""Generate two phone cuts from the approved film. Only frames 0..35 differ."""
import subprocess as sp, tempfile, os
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

here = Path(__file__).resolve().parent
film = here.parent / 'hug-cinema' / 'hug.mp4'
out = here / 'site'
font = ImageFont.truetype(os.environ.get('SONG_FONT','/usr/share/fonts/opentype/noto/NotoSerifCJK-Bold.ttc'),157,index=2)
def ff(*args):
    return sp.check_output(['ffmpeg','-y','-loglevel','error',*map(str,args)])

# Same title positions, typeface, opacity and entrance as hug-cinema/finish.py.
def type_layer(i):
    layer=Image.new('RGBA',(720,1280))
    brush=ImageDraw.Draw(layer)
    for j,c in enumerate('就抱一下'):
        u=min(1,max(0,(i-1.38*j+2)/6))
        u=u*u*(3-2*u)
        brush.text((360,369+168*j+36*(1-u)),c,font=font,anchor='mm',fill=(255,240,204,int(255*u)))
    layer.save('%02d.png'%i)

def hashes(path):
    data=ff('-i',path,'-map','0:v','-f','framemd5','-')
    return [ln.split(b',')[-1] for ln in data.splitlines() if not ln.startswith(b'#')]

with tempfile.TemporaryDirectory() as tmp:
    os.chdir(tmp)
    for i in range(36): type_layer(i)
    opts=['-an','-r','24','-c:v','libx264','-bf','0','-crf','19','-g','48','-profile:v','main','-preset','veryfast','-pix_fmt','yuv420p','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709','-video_track_timescale','12288']
    shrink='scale=360:640:flags=lanczos,setsar=1'
    ff('-i',film,'-vf',shrink,'-frames:v',36,*opts,'window.mp4')
    # Use a detail of the brush stroke as a preview. Crop above the original subtitles.
    ff('-i',film,'-framerate',24,'-i','%02d.png','-filter_complex',
       '[0:v]trim=start_frame=45:end_frame=81,setpts=PTS-STARTPTS,crop=540:960:135:48,scale=720:1280,eq=brightness=-0.028:saturation=0.90[bg];'
       '[bg][1:v]overlay=shortest=1:format=auto,'+shrink+'[v]','-map','[v]','-frames:v',36,*opts,'jacket.mp4')
    ff('-i',film,'-vf','trim=start_frame=36,setpts=PTS-STARTPTS,'+shrink,*opts,'tail.mp4')
    for code,lead in [('a','window'),('b','jacket')]:
        Path('join.txt').write_text(f"file '{lead}.mp4'\nduration 1.5\nfile 'tail.mp4'\n")
        ff('-f','concat','-i','join.txt','-i',film,'-map','0:v','-map','1:a','-c','copy','-movflags','+faststart',out/(code+'.mp4'))
    a,b=[hashes(out/p) for p in ('a.mp4','b.mp4')]
    assert len(a)==len(b)==624 and a[36:]==b[36:] and all(x!=y for x,y in zip(a[:36],b[:36]))
    for name in ('a.mp4','b.mp4'):
        lines=sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts','-of','csv=p=0',out/name]).splitlines()
        assert sorted(map(int,lines))==[512*i for i in range(624)],name
    def audio(p):return ff('-i',p,'-map','0:a','-c','copy','-f','adts','-')
    assert audio(film)==audio(out/'a.mp4')==audio(out/'b.mp4')
    print('624 frames each, 36 alternate frames, 588 identical decoded frames, original AAC preserved.')

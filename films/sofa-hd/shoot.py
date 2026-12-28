"""Render actual animated geometry at 12 Hz. Stream frames directly to the encoder."""
from pathlib import Path
import os, subprocess as sp,sys,itertools,json
from PIL import Image
b=Path(os.environ['B'])
w,h=720,1280
cuts=json.load(open('profile.json'))['cuts'] if Path('profile.json').exists() else []
def render(seq,mode):
    folder=b/'stills'
    folder.mkdir(exist_ok=True)
    env=dict(os.environ,WIDTH=str(w),SPP=os.getenv('SPP','2'),PUPIL=os.getenv('PUPIL','1'),MOVIE_PIPE='1',RIG='1')
    with (b/(mode+'.log')).open('w') as logs:
        for loc,grp in itertools.groupby(seq,lambda z:z>=599):
            group=list(grp)
            with sp.Popen(['./film', *map(str,group)],cwd=b,env=env,stdout=sp.PIPE,stderr=logs) as p:
                for i in group:
                    raw=p.stdout.read(w*h*3)
                    assert len(raw)==w*h*3, (i,p.wait())
                    if mode=='checks' or i in keys:
                        Image.frombytes('RGB',(w,h),raw).resize((360,640)).save(folder/f'{i:03d}.jpg',quality=84)
                    if mode!='checks':
                        yield raw
                    if i%40==0:print(i,flush=True)
                assert p.wait()==0
def sheet(seq,name,col=6,ww=176):
    from PIL import ImageDraw
    hh=ww*16//9
    im=Image.new('RGB',(col*ww,(hh+18)*((len(seq)+col-1)//col)),(26,29,33))
    pen=ImageDraw.Draw(im)
    for j,i in enumerate(seq):
        a=Image.open(b/'stills'/f'{i:03d}.jpg')
        x,y=(j%col)*ww,(j//col)*(hh+18)
        im.paste(a.resize((ww,hh),Image.Resampling.LANCZOS),(x,y))
        pen.text((x+5,y+hh+2),f'{i:03d}   {i/12:.2f}s',fill=(248,216,154))
    im.save(name,quality=94)
keys=sorted(set(i for a,z in cuts for i in (a,(a+z)//2,z)))
if __name__=='__main__':
    mode=sys.argv[1]
    sp.run(['python','-B','../../skills/cinematic/gate.py','.','plan'], check=True)
    if mode=='checks':
        seq=list(map(int,sys.argv[2:])) or [(a+z)//2 for a,z in cuts]
        list(render(seq,mode));sheet(seq,b/'check.jpg',min(len(seq),6),198)
    elif mode in ('movie','pilot'):
        seq=range(720) if mode=='movie' else list(range(123,135))+list(range(295,303))+list(range(619,632))
        cmd=['ffmpeg','-hide_banner','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{h}','-framerate','12','-i','pipe:0']
        caption="subtitles=minute/zh.srt:force_style='Fontname=Noto Sans CJK SC,Bold=1,Fontsize=13.7,Outline=1.12,Shadow=0.21,MarginV=29,Alignment=2'"
        if mode=='movie':
            cmd+=['-i','minute/voice/read.wav','-metadata','title=只卖不租 · 先别费劲 · 动画预览','-metadata','comment=Motion adapted from Schulz et al. (2025), Reach-to-Grasp Kinematics Dataset, doi:10.6084/m9.figshare.30018508.v1, CC BY 4.0 https://creativecommons.org/licenses/by/4.0/ . Poses remapped and adjusted. See CREDITS.md.','-c:a','aac','-b:a','144k','-ar','48000','-vf','hqdn3d=2.5:1.8:2.0:1.5,'+caption,'-force_key_frames',','.join(str(round(a/12,5)) for a,z in cuts)]
        cmd+=['-threads','2','-c:v','libx264','-preset','fast','-crf','19','-maxrate','3500k','-bufsize','5000k','-profile:v','main','-pix_fmt','yuv420p','-g','24','-bf','2','-movflags','+faststart','-video_track_timescale','12000',str(Path('sofa-720.mp4') if mode=='movie' else b/'pilot.mp4')]
        with sp.Popen(cmd,stdin=sp.PIPE) as enc:
            for raw in render(seq,mode): enc.stdin.write(raw)
            enc.stdin.close()
            assert enc.wait()==0
        if mode=='movie':sheet(keys,'review/frames.jpg',6,154)

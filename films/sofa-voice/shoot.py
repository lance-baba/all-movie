"""Re-render only visible speaking shots, by the original camera and scene binaries.
Keep non-speaking shots as original compressed GOPs, including every product close-up.
The temporary working media are held in a private RAM directory.
"""
from pathlib import Path
import tempfile,subprocess as sp,os,sys,json,hashlib,shutil
import numpy as np
from PIL import Image
here=Path.cwd()
D=Path(os.environ.get('D','/workspace/scratch/sofa60-set'))
old=here.parent/'sofa-hd'
work=Path(os.environ.get('T','/tmp/sofa-post'))
infile=old/'sofa-720.mp4'
audio=Path(sys.argv[1]).resolve()
if not audio.exists():raise SystemExit('Run master.py first to generate an AAC mix')
target=here/'film.mp4'
if target.exists():raise SystemExit('Save the old version before another bake')
check=lambda args,**kw:sp.run(list(map(str,args)),check=True,**kw)
check(['python','-B','../../skills/cinematic/gate.py','.','plan'])
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
sets=json.loads(Path('../../lab/sofa60/review/render.json').read_text())['sets']
cuts=json.loads(Path('profile.json').read_text())['cuts']
for scene,j in [('sunroom','3'),('lift','5')]:
    assert sha(D/j/'volume.bin')==sets[scene]['volume.bin']
ff=['ffmpeg','-nostdin','-v','error','-y']
# Use complete shots and real native scene, so motion blur, hands, shadows, DOF
# and subtitle rasterization match the same project. Never re-encode the other GOPs.
refresh={'Offer','Deal','Try','Proud','Ask','Sold','Panic','Realize','Suggest','Sell','Lend','Phone','Answer','Bargain','Rule','Decoy','Measure','One'}
board=[s.split('\t')[1] for s in Path('board.tsv').read_text().splitlines()]
assert len(board)==len(cuts)
piece=[]
for k,(first,last) in enumerate(cuts):
    re=board[k] in refresh
    if piece and piece[-1][2]==re and first!=599:piece[-1][1]=last
    else:piece.append([first,last,re])
probe=['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts_time,flags','-of','json']
idxs={round(12*float(q['pts_time'])) for q in json.loads(sp.check_output(probe+[infile]))['packets'] if 'K' in q['flags']}
assert all(a in idxs for a,b,re in piece)
print(piece,flush=True)
env=dict(os.environ,OMP_NUM_THREADS='4',MOVIE_PIPE='1',WIDTH='720',SPP='2',PUPIL='1',RIG='1',ADAPT='1',TMPDIR='/dev/shm')
exe=work/'actor'
check(['g++','-march=native','-ffast-math','-O3','-std=c++17','-fopenmp','-w','-I/tmp/headers/usr/include','-Igeometry','-I.','-I'+str(D),'-I../../lib/cinema','-I../../lab/daylight','main.cpp','-l:libembree4.so.4','-o',exe],env=env)
style="subtitles=zh.srt:force_style='Fontname=Noto Sans CJK SC,Bold=1,Fontsize=13.7,Outline=1.12,Shadow=0.21,MarginV=29,Alignment=2'"
with tempfile.TemporaryDirectory(dir='/dev/shm',prefix='dub_') as td:
    tmp=Path(td)
    for dst,src in [('lift.bin',D/'5/volume.bin'),('sunroom.bin',D/'3/volume.bin'),('mouth',here/'mouth.f32')]:
        (tmp/dst).symlink_to(src)
    def stream(p):
        result=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts_time,size,pos,flags','-of','json',p]))
        return result['packets']
    # Raw output in RAM allows a second rate-control pass without retracing.
    for a,b,re in piece:
        if not re:continue
        print('Animation',a,b,flush=True)
        with (tmp/f'{a}.rgb').open('wb') as f,(work/f'blocking-{a}.log').open('w') as log:
            check([exe,*range(a,b+1)],cwd=tmp,env=env,stdout=f,stderr=log)
        assert (tmp/f'{a}.rgb').stat().st_size==720*1280*3*(b+1-a)
        if a==0:
            with (tmp/'0.rgb').open('rb') as framefile:
                framefile.seek(720*1280*3*15)
                Image.frombytes('RGB',(720,1280),framefile.read(720*1280*3)).save('watch/cover.jpg',quality=94,subsampling=0)
        if a in (0,172,385,645):
            imgs=[]
            with (tmp/f'{a}.rgb').open('rb') as file:
                for number in np.linspace(0,b-a,6,dtype=int):
                    file.seek(720*1280*3*number)
                    imgs.append(Image.frombytes('RGB',(720,1280),file.read(720*1280*3)).resize((144,256)))
            sheet=Image.new('RGB',(6*144,256))
            for n,img in enumerate(imgs):sheet.paste(img,(144*n,0))
            sheet.save(work/f'render-{a}.jpg',quality=86)
    # Exact PTS/DTS via the approved frame order for copied segments or new order for retakes.
    def encode(crf):
        manifest=[]
        for a,b,repeat in piece:
            name=tmp/f'part-{a}.mp4'
            if repeat:
                keys=','.join(str(round((k-a)/12,7)) for k,e in cuts if a<=k<=b)
                vf=f'hqdn3d=2.5:1.8:2.0:1.5,setpts=PTS+{a},'+style+f',setpts=PTS-{a}'
                check(ff+['-f','rawvideo','-s','720x1280','-pix_fmt','rgb24','-framerate','12','-i',tmp/f'{a}.rgb','-vf',vf,'-an','-c:v','libx264','-threads',3,'-preset','fast','-crf',crf,'-maxrate','3500k','-bufsize','5000k','-profile:v','main','-pix_fmt','yuv420p','-force_key_frames',keys,'-g',24,'-bf',2,'-video_track_timescale','12000',name])
            else:
                # Cut closed GOP packets at IDRs before demux rather than rough keyframe seeking.
                check(ff+['-ss',str(a/12),'-i',infile,'-an','-frames:v',str(b-a+1),'-c:v','copy','-video_track_timescale','12000',name])
            pkts=stream(name)
            if sorted(round(float(x['pts_time'])*12) for x in pkts)!=list(range(b-a+1)):
                raise ValueError((a,b,len(pkts),pkts[0],pkts[-1]))
            manifest.extend([f"file '{name.name}'",f'duration {(b-a+1)/12:.9f}'])
        (tmp/'list.txt').write_text('\n'.join(manifest)+'\n')
        comment='AI 合成中文配音及原创动画。手势改编自 Schulz et al. (2025), Reach-to-Grasp Kinematics Dataset, https://doi.org/10.6084/m9.figshare.30018508.v1, CC BY 4.0 https://creativecommons.org/licenses/by/4.0/'
        check(ff+['-f','concat','-safe','1','-i',tmp/'list.txt','-i',audio,'-map','0:v','-map','1:a','-map_metadata','-1','-c','copy','-video_track_timescale','12000','-movflags','+faststart','-metadata','title=只卖不租 · 先别费劲','-metadata','artist=先别费劲','-metadata','comment='+comment,'-metadata:s:a:0','language=zho',tmp/'out.mp4'])
        return tmp/'out.mp4'
    for crf in (19,20.35,21.95):
        movie=encode(crf)
        test=stream(movie)
        assert sorted(round(float(x['pts_time'])*12) for x in test)==list(range(720))
        check(ff+['-xerror','-i',movie,'-f','null','-'])
        stat=movie.stat().st_size
        print('Encoded',crf,stat,flush=True)
        if stat+1350000<shutil.disk_usage(here).free:break
    else:raise RuntimeError('Out of disk')
    shutil.copyfile(movie,target)
    Path('review/render.json').write_text(json.dumps(dict(crf=crf,original=sha(infile),master=sha(target),mix=sha(audio),ranges=piece,refreshed=sorted(refresh),audio_bytes=audio.stat().st_size),ensure_ascii=False,indent=1)+'\n')

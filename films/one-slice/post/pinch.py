"""Replace four whole GOPs at their original timestamps. Keep all other samples intact."""
import os,sys,subprocess as sp,hashlib,json
from pathlib import Path
from PIL import Image,ImageFilter
from retake import b,subtitle

first,stop=864,1056
reference=Path(sys.argv[1]).resolve()
assert reference.is_file() and reference!=Path('film.mp4').resolve()
def run(*argv):
    sp.run(['ffmpeg','-nostdin','-v','error','-y',*argv],check=True)
def digest(path,stream):
    cmd=['ffmpeg','-v','error','-threads','2','-i',str(path),'-map','0:'+stream,'-c','copy','-f','framehash','-']
    return [a.split(',')[-1].strip() for a in sp.check_output(cmd,text=True).splitlines() if not a.startswith('#')]

sp.run([sys.executable,'../../skills/cinematic/gate.py','.','plan'],check=True)
patch=b/'pinch-gop.mp4'
log=b/'pinch.log'
env=dict(os.environ,MOVIE_PIPE='1',WIDTH='640',SPP='2',PUPIL='1',OMP_NUM_THREADS='4')
assert not any(env.get(k) for k in ('CHECK','ONLY_HANDS','ARM_LOG'))
if '--reuse' not in sys.argv:
    cmd=['ffmpeg','-nostdin','-loglevel','error','-y','-filter_threads','2','-f','rawvideo',
         '-pix_fmt','rgb24','-s','640x360','-framerate','24','-i','pipe:0',
         '-vf','scale=out_color_matrix=bt709,format=yuv420p','-colorspace','bt709',
         '-c:v','libx264','-threads','2','-preset','veryfast','-crf','18.3','-g','48',
         '-video_track_timescale','12288',patch]
    with log.open('w') as fp, sp.Popen([b/'film',*map(str,range(first,stop))],env=env,cwd=b,stdout=sp.PIPE,stderr=fp) as movie, sp.Popen(cmd,stdin=sp.PIPE) as encoder:
        for i in range(first,stop):
            assert [movie.stdout.readline() for _ in range(3)]==[b'P6\n',b'640 360\n',b'255\n']
            im=Image.frombytes('RGB',(640,360),movie.stdout.read(640*360*3)).filter(ImageFilter.GaussianBlur(.46))
            encoder.stdin.write(subtitle(im,i/24).tobytes())
        encoder.stdin.close()
        assert movie.wait()==encoder.wait()==0
def records(path):
    return [s for s in path.read_text().splitlines() if s.split(' ')[0] in ('LENS','ROUTE','TIME')]
old=records(b/'before/all.log')
new=records(log)
assert len(new)==3*(stop-first) and len(old)==4320*3
(b/'all.log').write_text('\n'.join(old[:3*first]+new+old[3*stop:])+'\n')
print('patch rendered',flush=True)
manifest=b/'splice.ffconcat'
out=b/'revision.mp4'
# Input B-frames have two ticks of decode lead. ffconcat outpoint is in DTS.
manifest.write_text(f"""ffconcat version 1.0
file '{reference}'
outpoint 35.916666
duration 36
file '{patch}'
duration 8
file '{reference}'
inpoint 44
""")
run('-f','concat','-auto_convert','0','-safe','0','-i',manifest,'-i',reference,'-map','0:v:0','-map','1:a:0','-c','copy','-bsf:v','setts=pts=PTS-STARTPTS:dts=DTS-STARTPTS',
    '-metadata','title=先别费劲 · 第一集 我就吃一片 · 薄片取放修订','-movflags','+faststart',out)
orig,after=digest(reference,'v'),digest(out,'v')
print('frames',len(orig),len(after),flush=True)
assert len(after)==len(orig)==4320
assert digest(reference,'a')==digest(out,'a')
assert orig[:first]==after[:first] and orig[stop:]==after[stop:]
assert digest(patch,'v')==after[first:stop]
print('All packet checks passed')
out.replace('film.mp4')

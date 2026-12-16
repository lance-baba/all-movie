"""One approved, silent technical trial. Never a master or a batch."""
import os,sys,subprocess as sp,hashlib,time,json
from pathlib import Path
from inspect_pass import run,trajectory,digest,check,read,sha,HERE,FRAMES
from capture import compile_at
from PIL import Image
LOCK='6b008751d822fdfc114984757503135730acf05370f5d1163a1f798c1f4c3b07'
FR=range(720)
def shoot(cache,out):
    ev=read(HERE/'evidence.json')
    check(digest(ev)==LOCK and read(HERE/'pilot-plan.json')==dict(screen=LOCK,frames=[0,719],fps=24,scope='pilot only',reply='可以，按你的建议去做，开始30秒一镜到底的动态试拍，保持纯代码路线，注意保持静帧的画质，自己审核通过后再给我看。'),'unsigned study')
    out.mkdir(parents=True,exist_ok=False)
    run('submit',cache,out/'proof')
    start=time.monotonic()
    compile_at(out)
    env={k:v for k,v in os.environ.items() if k not in ('PROOF','SHAPES','HEAVEN_REFERENCE')}
    env['OMP_NUM_THREADS']='4'
    movie=out/'trial.mp4'
    encode='ffmpeg -loglevel error -f rawvideo -pix_fmt rgb24 -s 1600x900 -r 24 -i - -vf scale=out_color_matrix=bt709 -colorspace bt709 -color_primaries bt709 -color_trc bt709 -pix_fmt yuv420p -c:v libx264 -threads 2 -preset fast -crf 16 -maxrate 22M -bufsize 24M -g 24 -movflags +faststart'.split()
    hashes={}
    with (out/'track.csv').open('wb') as log, sp.Popen([out/'heaven','1600','9',*map(str,FR)],env=env,stderr=log,stdout=sp.PIPE) as proc, sp.Popen(encode+[movie],stdin=sp.PIPE) as enc:
        for f in FR:
            raw=proc.stdout.read(4320000)
            check(len(raw)==4320000,'short read')
            h=hashlib.sha256(raw).hexdigest()
            if f in FRAMES:check(h==ev['rgb'][f'{f:03}-hero'],'reference drift '+str(f))
            hashes[str(f)]=h
            enc.stdin.write(raw)
            if f%4==1:Image.frombytes('RGB',(1600,900),raw).resize((360,203)).save(out/f'{f}.jpg',quality=94)
            print(f,round(time.monotonic()-start,1),flush=True)
        enc.stdin.close()
        check(not proc.stdout.read() and proc.wait()==0 and enc.wait()==0,'renderer or encoder failed')
    log=(out/'track.csv').read_text()
    check(trajectory(log)==ev['path'] and [int(x.split()[1]) for x in log.splitlines() if x.startswith('done ')]==list(FR),'path or frame order')
    check(len(set(hashes.values()))==len(FR),'duplicate')
    (out/'trial.json').write_text(json.dumps(dict(screen=LOCK,rgb=hashes,seconds=round(time.monotonic()-start,2),video=sha(movie)),indent=2))
if __name__=='__main__':shoot(*map(Path,sys.argv[1:]))

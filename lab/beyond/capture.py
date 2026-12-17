"""Capture independent, continuously integrated stills from the 24 Hz flight."""
import hashlib, os, subprocess, sys, json
from pathlib import Path
from PIL import Image
from build import build, lighting
HERE = Path(__file__).resolve().parent
FRAMES = [48, 87, 194, 231, 473, 553, 776, 888]
VIEWS = ['hero','clay','clayLeft','side','clear','mobile']
def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()
def signature():
    lighting.verify()
    return {p.name:sha(p) for p in [HERE/n for n in ('build.py','capture.py','world.in','skin.in')]}
def capture(d):
    d.mkdir()
    build(d)
    src=signature()
    env=dict(PATH=os.environ['PATH'],OMP_NUM_THREADS='4')
    cmd=[d/'heaven','1600','9']
    with (d/'path').open('wb') as err:
        subprocess.run(cmd,env=dict(env,ROUTE='1'),stderr=err,check=True)
    with (d/'forms.log').open('wb') as err:
        buf=subprocess.check_output(cmd,env=dict(env,FORMS='1'),stderr=err)
        Image.frombytes('RGB',(640,1080),buf).save(d/'forms.png')
    with (d/'take.log').open('wb') as log,subprocess.Popen(cmd+list(map(str,FRAMES)),env=dict(env,CHECKS='1'),stdout=subprocess.PIPE,stderr=log) as p:
        for f in FRAMES:
            for i,view in enumerate(VIEWS):
                w=384 if i else 1600
                im=Image.frombytes('RGB',(w,w*9//16),p.stdout.read(w*w*27//16))
                im.save(d/f'{f}-{view}.png',compress_level=2)
            print(f,flush=True)
        if p.stdout.read() or p.wait(): raise ValueError('render failure')
    if src!=signature():raise ValueError('changed source')
    (d/'source.json').write_text(json.dumps(src))
if __name__=='__main__':capture(Path(sys.argv[1]).resolve())

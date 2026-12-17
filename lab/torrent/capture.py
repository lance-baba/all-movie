"""Compare identical camera/time/sampling. Arguments: executable output-dir [study|old|new]."""
import os,sys,subprocess,hashlib
from pathlib import Path
from PIL import Image
binary,folder=sys.argv[1:3]
out=Path(folder)
out.mkdir(parents=True,exist_ok=True)
for mode in sys.argv[3:] or ['study','old','new']:
    env=os.environ.copy()
    for key in ('ORIGINAL','GORGE','CLEAR','CHECKS','ROUTE','FORMS'):
        env.pop(key,None)
    frames=[194,220,242]
    if mode=='study':
        env['GORGE']='1'
        frames=[0,1]
    elif mode=='old':env['ORIGINAL']='1'
    elif mode=='new':env['CHECKS']='1'
    else:raise ValueError(mode)
    with subprocess.Popen([binary,'1280','4',*map(str,frames)],env=env,stdout=subprocess.PIPE) as proc:
        for f in frames:
            for tag in (['','-clay','-side-clay','-side','-clear','-low'] if mode=='new' else ['']):
                width=384 if tag else 1280
                size=(width,width*9//16)
                data=proc.stdout.read(size[0]*size[1]*3)
                image=Image.frombytes('RGB',size,data)
                name=f'{mode}-{f}{tag}.jpg'
                image.save(out/name,quality=96,subsampling=0)
                print(name,hashlib.sha256(data).hexdigest(),flush=True)
        if proc.stdout.read(1) or proc.wait():raise RuntimeError(mode)

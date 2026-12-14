"""Independent cold control for a real change. No layer input or recorder in this build."""
from bake import P, clock, os, sp, sys, scene, sha, read, check, json
import numpy as np
from PIL import Image
from finish import finish
def direct(cache,out):
    out.mkdir(exist_ok=False)
    old=(scene/'resolve.cpp').read_text()
    check(old.count('i<135000')==1,'unexpected original rain')
    source=(scene/'main.cpp').read_text().replace('#include "resolve.cpp"',old.replace('i<135000','i<270000'))
    (out/'twice.cpp').write_text(source)
    sp.run(['g++','-std=c++17','-w','-O3','-march=native','-ffast-math','-fopenmp',
        '-I.','-I'+str(cache),'-I../../lib/cinema','-I../daylight',out/'twice.cpp',
        '-l:libembree4.so.4','-o',out/'twice'],cwd=scene,check=True)
def test(cache,bin,root,out):
    direct(cache,out)
    rows=read(root/'layers.json')['frames']
    tests=[]
    for i in (0,35,55,71):
        ref=out/f'full-{i}.ppm'
        result=out/f'fast-{i}.ppm'
        start=clock()
        sp.run([out/'twice','5','1600','7',ref,'0',str(int(i==71)),str(i/71)],
                cwd=cache/'5',check=True)
        elapsed=clock()-start
        fast=finish(bin,root,rows[i],result,1,1,270000)
        delta=np.abs(np.asarray(Image.open(ref),np.int16)-np.asarray(Image.open(result),np.int16))
        item=dict(frame=i,full=sha(ref),deferred=fast['rgb'],secondsFull=elapsed,secondsDeferred=fast['seconds'],
                  channelsDifferent=int(np.count_nonzero(delta)),maxDifference=int(delta.max()))
        check(item['full']!=rows[i]['rgb'],'edit had no effect')
        print(item,flush=True)
        tests.append(item)
    (out/'independent.json').write_text(json.dumps(tests,indent=2)+'\n')
    check(all(x['full']==x['deferred'] for x in tests),'rain differs')
if __name__=='__main__':test(*(P(v).resolve() for v in sys.argv[1:]))

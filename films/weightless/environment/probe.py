"""Three consecutive exposure-centred samples at each risk point, before motion trial."""
from motion_build import *
from meter import choose,regions,rgb
import numpy as np
def ready(exe):
    binding=validate()
    binding['renderer']=sha(exe/'pilot')
    check(binding==json.loads((exe/'binding.json').read_text()),'binding drift')
    return binding
def shoot(exe,i,width,spp,start,count,folder,mask=0,**flags):
    folder.mkdir(parents=True)
    opts={k:v for k,v in os.environ.items() if k not in ('GEOMETRY','ADAPT','BRACKET')}
    sp.run(['bash',film/'try.sh',str(i),str(width),str(spp),str(start),str(count),str(folder),str(mask)],env=dict(opts,pilot=str(exe),CROWNS=str(cache/'4/mesh.bin'),**flags),check=True)
def geometry(exe,out,i):
    d=out/('geometry'+str(i));d.mkdir()
    sp.run([exe/'pilot',str(i),'448','0','1','0',d],cwd=d,env=dict(os.environ,GEOMETRY='1',CROWNS=str(cache/'4/mesh.bin'),C17_FPS='12',C17_SPP='1',V10_START='0',V10_SPAN='1',V10_CLOCK='0'),check=True)
    def mesh(f):return np.memmap(f,mode='r',dtype='<f4').reshape(-1,3,10)
    a,b=mesh(cache/str(i)/'mesh.bin'),mesh(d/'mesh.bin')
    check(a.shape==b.shape and np.array_equal(a[33258:],b[33258:]),'terrain changed')
    check(np.array_equal(a[:33258,:,3:],b[:33258,:,3:]),'wardrobe')
    err=float(abs(a[:33258,:,:3]-b[:33258,:,:3]).max())
    check(err<1.e-5,'pose changed')
    return dict(terrain='exact',actor_max_m=err,faces=len(a),sha=sha(d/'mesh.bin'))
def probe(exe,out):
    report=dict(binding=ready(exe),code=sha(Path(__file__)),sets={})
    out.mkdir()
    for i in [4,2,3]:
        name=list(regions)[i-2]
        row=report['sets'][name]=dict(geometry=geometry(exe,out,i))
        start={2:2,3:29,4:42}[i]
        row['frames']=[start,start+1,start+2]
        d=out/name
        shoot(exe,i,448,1,start,3,d,BRACKET='1')
        def read(s):return [rgb(d/(str(k)+'.ppm.'+str(s))) for k in row['frames']]
        ref=read(49)
        row['tiers']=choose(name,lambda s:zip(read(s),ref))
        row['samples']={p.name:sha(p) for p in sorted(d.glob('*.ppm.*'))}
        print(name,row['tiers']['selected'],flush=True)
        shoot(exe,i,448,1,max(0,start-4),12,out/('test'+str(i)))
        (out/'probes.json').write_text(json.dumps(report,indent=2)+'\n')
if __name__=='__main__':probe(*[Path(x).resolve() for x in sys.argv[1:]])

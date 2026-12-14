"""One exact replay exception, limited to the 72 user-viewed Haiyan frames."""
from car import *
from motion import review
from PIL import Image
def ship(d,kit,binary,ref):
    repo=here.parents[1];lab=repo/'lab'
    gold=json.loads((lab/'haiyan-motion/review/audit.json').read_text())['rawFrameHashes']
    known=json.loads((lab/'haiyan-cold/review/sprint.json').read_text())
    inputs=known['run']['inputs']
    wd=kit/'source'
    manifest=json.loads((lab/'haiyan-speed/review/integration.json').read_text())['binding']['inputs']
    for name in ('5/volume.bin','letters','motion'):need(sha(wd/name)==manifest[name],name)
    need(sha(binary)==known['run']['programSha'],'cold program')
    need(len(gold)==72 and all(sha(ref/f'{i}.ppm')==h for i,h in enumerate(gold)),'original frames')
    probes=[0,35,55,60,71];box=[280,410,777,684]
    def read(p):
        with Image.open(p) as im:return np.asarray(im,dtype=np.float32)
    elapsed=time.monotonic()
    meta={}
    def calc(i,level):
        out=d/level/f'{i}.ppm'
        if not out.exists():
            sp.run([wd/'motion','5','1600','1' if level=='single' else '7',out,'0','0',str(i/71)],cwd=wd/'5',check=True)
    def probe(level):
        folder=d/level
        if level in ['single','master']:
            folder.mkdir()
            for i in probes:calc(i,level)
        else:
            sp.run([sys.executable,lab/'haiyan-cold/run.py',kit,binary,folder,'2' if level=='sprint' else '5'],check=True)
            meta[level]=json.loads((folder/'run.json').read_text())
            hashes=[sha(folder/f'{i}.ppm') for i in range(72)]
            if level=='sprint':
                need(hashes==[f['sha'] for f in known['frames']],'different sprint take')
                meta['matches']=len(hashes)
        scores={i:metric(read(ref/f'{i}.ppm'),read(folder/f'{i}.ppm'),box) for i in probes}
        print(level,scores,flush=True)
        return scores
    def finish(level):
        if level in ['single','master']:
            for i in range(72):calc(i,level)
        movie=d/('4-'+level+'.mp4')
        sp.run(['ffmpeg','-v','error','-n','-framerate','24','-i',d/level/'%d.ppm','-vf','scale=1280:640:flags=lanczos',
                '-c:v','libx264','-crf','13','-pix_fmt','yuv420p',movie],check=True)
        return movie
    attempts,movie=climb(['single','sprint','quality','master'],probe,finish,[32.9,2,27,6],probes,lambda p:review(p,72,4))
    save(d/'4.json',dict(shot=4,elapsed=time.monotonic()-elapsed,attempts=attempts,movie=movie.name,hash=sha(movie),runs=meta))
if __name__=='__main__':ship(*(Path(a).resolve() for a in sys.argv[1:]))

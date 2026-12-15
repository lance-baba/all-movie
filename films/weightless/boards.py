"""Assemble only the stills exported by studio submit, with the 29s original score."""
from pathlib import Path
import base64,sys,json,hashlib,subprocess as sp,shutil
from PIL import Image
from tempfile import TemporaryDirectory
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def data(p):return base64.b64encode(p.read_bytes()).decode()
def run(*args):sp.run(list(map(str,args)),check=True)
def build(submitted,score,out):
    sets=('forest','alps','dunes','reef','sunset')
    proof=Path(__file__).resolve().parents[2]/'lab/weightless/review/proof.json'
    files=json.loads(proof.read_text())
    out.mkdir()
    for name in sets:
        source=submitted/(name+'.webp')
        if sha(source)!=files['review/'+name+'-hero.webp']:raise ValueError('export mismatch')
        with Image.open(source) as p:
            photo=p.transpose(Image.Transpose.ROTATE_270)
            photo.save(out/(name+'.jpg'),quality=97,subsampling=0,optimize=True)
    with TemporaryDirectory() as td:
        tmp=Path(td)
        entries=[]
        for i,(name,count) in enumerate(zip((*sets,sets[0]),[144,120,120,120,120,72])):
            target=tmp/(str(i)+'.mp4')
            run('ffmpeg','-nostdin','-v','error','-loop',1,'-framerate',24,'-i',out/(name+'.jpg'),
                '-vf','crop=792:1408,scale=720:1280:flags=lanczos,format=yuv420p','-frames:v',count,
                '-c:v','libx264','-profile:v','high','-level','4.0','-crf',14,'-preset','veryfast','-threads',3,target)
            entries.append("file '"+str(target)+"'")
        (tmp/'cut.txt').write_text('\n'.join(entries)+'\n')
        run('ffmpeg','-nostdin','-v','error','-f','concat','-safe',0,'-i',tmp/'cut.txt','-i',score,
            '-c','copy','-movflags','+faststart','-t',29,out/'boards.mp4')
    text=Path(__file__).with_name('index.template').read_text()
    text=text.replace('@@MEDIA@@',data(out/'boards.mp4')).replace('@@PROOF@@',sha(proof)[:12])
    (out/'index.html').write_text(text)
if __name__=='__main__':build(*(Path(a).resolve() for a in sys.argv[1:]))

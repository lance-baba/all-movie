"""Extra internal risk frames. No edits to camera, lights or production timeline."""
from pathlib import Path
import os,subprocess,sys,hashlib,json
from PIL import Image
from review import check,check_path_lock
from check_research import verify_source
from lighting import verify

FRAMES=(201,209,214,220,226,235,242,244)
def inspect(folder,out):
    verify()
    receipt=json.loads((folder/'report.json').read_text())
    verify_source(receipt)
    out.mkdir(parents=True,exist_ok=False)
    env=dict(os.environ,OMP_NUM_THREADS='4')
    for key in ('PROOF','SHAPES','HEAVEN_REFERENCE'):
        env.pop(key,None)
    p=subprocess.run([folder.resolve()/'heaven','1600','9',*map(str,FRAMES)],
                     env=env,check=True,capture_output=True)
    check_path_lock(p.stderr.decode())
    size=1600*900*3
    check(len(p.stdout)==size*len(FRAMES),'wrong output length')
    rgb={f:p.stdout[i*size:(i+1)*size] for i,f in enumerate(FRAMES)}
    hashes={f:hashlib.sha256(data).hexdigest() for f,data in rgb.items()}
    check(hashes[214]==receipt['rgb']['214-hero'],'anchor changed')
    for f,data in rgb.items():
        Image.frombytes('RGB',(1600,900),data).save(out/f'{f}.png')
    (out/'fingerprints.json').write_text(json.dumps(hashes,indent=2)+'\n')
    print('HOLD: local risk frames, no motion or release.')
if __name__=='__main__':
    inspect(*map(Path,sys.argv[1:]))
    sys.exit(3)

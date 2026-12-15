"""Verify the exact published experiment, offline from a local copy of the web folder."""
from pathlib import Path
import hashlib,json,sys,struct,gzip,math
from PIL import Image
root=Path(__file__).resolve().parent
site=Path(sys.argv[1])
def read(name):return json.loads((root/name).read_text())
def need(ok,what):
    if not ok:raise ValueError(what)
def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
arch=read('../environment/motion-report.json')
report=read('measure.json');results=read('comparison.json')
manifest=read('assets.json')
need(report['default']=='no adapter' and len(report['results'])==3,'environment')
need(set(results)==set(manifest)=={rec['scene'] for rec in report['results']}=={'dunes','alps','reef'},'sets')
for f in ('index.html','flight.wgsl','review.js','gpu.js','assets.json'):
    need(sha(site/f)==sha(root/f),f)
for rec in report['results']:
    name=rec['scene']; n=['alps','dunes','reef'].index(name)+2
    expected=manifest[name]
    blob=site/(name+'.dat')
    need(sha(blob)==expected['sha256'] and blob.stat().st_size==expected['bytes']==rec['packedBytes'],'asset digest')
    raw=gzip.decompress(blob.read_bytes())
    magic,z,w,h,ai,av,ti,tv=struct.unpack_from('<8I',raw,0)
    need(magic==0x76313031 and z==n and ai==33258*3,'header')
    need(2*w*h+(ai+ti)//3==arch['probes']['sets'][name]['geometry']['faces']==rec['triangles'],'topology')
    at=32+4*(w+h+2+2*(w+1)*(h+1)+480*144+ti+ai)+tv*8
    step=96+av*8
    need(at+60*step==len(raw)==expected['unpacked']==rec['rawBytes'],'payload')
    cameras=set()
    for k in range(60):
        vals=struct.unpack_from('<24f',raw,at+k*step)
        need(all(map(math.isfinite,vals)) and abs(vals[7]-(k+.5)/12)<1e-5,'clock')
        need((vals[11],vals[15],vals[19])==(n,w,h),'set')
        cameras.add(vals[:3])
    need(len(cameras)==60,'motion')
    need(not rec['errors'] and rec['identity']['fallback'] and rec['identity']['architecture']=='swiftshader','backend')
    need(len(rec['times_ms'])==rec['frames']==60 and all(x>0 for x in rec['times_ms']),'times')
    need(rec['fps']==round(60000/sum(rec['times_ms']),3),'fps')
    check=results[name]
    need(len(check['samples'])==10 and check['same_pose_error']<.1 and check['shift_55cm_error']>.1,'comparison')
    for side,key in [('gpu','webgpu_webp'),('cpu','ref_webp')]:
        p=site/(name+'-'+side+'.webp')
        need(sha(p)==check[key] and Image.open(p).size==(540,960),p)
    print(name,rec['fps'],'fps',check['ssim'],'mean Y SSIM')
print('PASS reproducibility of files and timing records only. Not hardware certification.')

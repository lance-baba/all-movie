"""Only export a registered, reviewed master. Does not publish or grant approval."""
import argparse,hashlib,json,subprocess,sys,tempfile
from pathlib import Path
from fractions import Fraction
from dispatch import ROOT,need,route
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def match(film,src):
    need(src.is_file() and not src.is_symlink() and src.suffix=='.mp4','need regular MP4')
    sums=film/'SHA256SUMS'
    digest=sha(sums)
    result=json.loads((film/'review/results.json').read_text())
    need(result['digest']==digest,'changed package')
    for key in ('normal_speed_review','art_direction'):
        row=result[key]
        need(row['passed'] is True and row['digest']==digest,'unsigned package')
    h=sha(src)
    need(sums.read_text().splitlines().count(h+'  '+src.name)==1,'unreviewed bytes')
    return h
import release_gate as gate

def deliver(film,src,out):
    try:return _deliver(film,src,out)
    except (KeyError,TypeError,IndexError) as e:raise ValueError("HOLD malformed proof "+str(e)) from e

def _deliver(film,src,out):
    need(out.suffix=='.mp4' and not out.exists() and not out.is_symlink(),'need a new MP4 path')
    kind=route(film)
    need(kind in ('audit-release','web-release'),'historical profile cannot issue a new release')
    cfg=gate.read(film/'profile.json')
    if kind=='audit-release':
        cfg['height']=cfg['width']//2
    else:
        scope=gate.read(gate.file(film,'scope.json'))
        need(scope['scope']=='production','pilot cannot release')
        need(scope['probes']==gate.read(gate.file(film,'metrics.json'))['screen'],'screen mismatch')
    h=gate.verify(film,src,kind,cfg)
    if kind=='audit-release':
        subprocess.run([sys.executable,ROOT/'lib/actions/archive.py','release',film],check=True)
        need(match(film,src)==h,'archive and signed master differ')
    else:
        m=gate.read(film/'metrics.json')
        need(m['sha256']==h and m['frames']==cfg['frames'] and m['fps']==cfg['fps']
             and m['dimensions']==[cfg['width'],cfg['height']],'web metrics drift')
        need(gate.read(film/'acceptance/batch.json')['screen']==m['screen'],'batch screen drift')
    with tempfile.TemporaryDirectory(dir=out.parent) as t:
        dst=Path(t)/'master.mp4'
        import shutil
        shutil.copyfile(src,dst)
        need(sha(dst)==h,'file changed while staging')
        gate.technical(dst,cfg)
        need(sha(dst)==h==sha(src),'master changed')
        out.hardlink_to(dst)
    print('Export only, no upload',h)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('film','src','out'):p.add_argument(k,type=Path)
    a=p.parse_args()
    try:deliver(a.film,a.src,a.out)
    except (ValueError,KeyError,TypeError,IndexError,OSError,subprocess.CalledProcessError) as e:
        sys.exit('HOLD '+str(e))
if __name__=='__main__':main()

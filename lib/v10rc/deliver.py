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
def deliver(film,src,out):
    need(route(film)=='audit-release','historical profile cannot issue a new release')
    need(out.suffix=='.mp4' and not out.exists(),'need a new MP4 path')
    subprocess.run([sys.executable,ROOT/'lib/actions/archive.py','release',film],check=True)
    cfg=json.loads((film/'profile.json').read_text())
    h=match(film,src)
    with tempfile.TemporaryDirectory(dir=out.parent) as t:
        dst=Path(t)/'master.mp4'
        import shutil
        shutil.copyfile(src,dst)
        need(sha(dst)==h,'file changed while staging')
        data=json.loads(subprocess.check_output(['ffprobe','-v','error','-count_frames',
              '-show_streams','-of','json',dst]))
        video,=[s for s in data['streams'] if s['codec_type']=='video']
        need(Fraction(video['avg_frame_rate'])==Fraction(video['r_frame_rate'])==cfg['fps']
             and int(video['nb_read_frames'])==cfg['frames']
             and video['width']==cfg['width'] and video['height']==cfg['width']//2,'not approved master spec')
        subprocess.run(['ffmpeg','-xerror','-v','error','-i',dst,'-f','null','-'],check=True)
        need(match(film,src)==h,'master changed')
        out.hardlink_to(dst)
    print('Export only, no upload',h)
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for k in ('film','src','out'):p.add_argument(k,type=Path)
    a=p.parse_args()
    try:deliver(a.film,a.src,a.out)
    except (ValueError,KeyError,OSError,subprocess.CalledProcessError) as e:sys.exit('HOLD '+str(e))

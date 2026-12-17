"""Compatibility entry. Never accept a local final.json as production authority."""
import sys
from pathlib import Path
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]/'lib/v10rc'))
from deliver import deliver

def export(cache,dest):
    # Keep the original no-overwrite behavior without exposing partial output.
    import tempfile, shutil
    if dest.exists() or dest.is_symlink():
        raise ValueError('HOLD destination exists')
    with tempfile.TemporaryDirectory(dir=dest.parent) as t:
        out=Path(t)/'site'
        out.mkdir()
        deliver(HERE,cache/'web/wake.mp4',out/'wake.mp4')
        shutil.copyfile(HERE/'index.html',out/'index.html')
        shutil.copyfile(cache/'web/poster.jpg',out/'poster.jpg')
        out.rename(dest)
if __name__=='__main__':
    try:export(*map(Path,sys.argv[1:]))
    except Exception as e:sys.exit('HOLD '+str(e))

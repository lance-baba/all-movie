"""Route new masters by supported adapter. Never treat calibration as a film approval."""
import hashlib,json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
def need(ok,msg):
    if not ok:raise ValueError("HOLD production: "+msg)
def route(film):
    film=film.resolve()
    path=film/'profile.json'
    need(path.is_file() and not path.is_symlink(),'missing profile')
    history=json.loads((Path(__file__).with_name('historical.json')).read_text())
    key=hashlib.sha256(path.read_bytes()).hexdigest()
    if film==ROOT/'films'/film.name and history.get(film.name)==key:
        return 'historical'
    cfg=json.loads(path.read_text())
    if cfg.get('engine')=='sky-v10':
        need(cfg.get('workflow')=='V10' and cfg.get('media')=='motion'
             and cfg.get('height',0)*16==9*cfg.get('width',0),'invalid web profile')
        return 'web-release'
    need(cfg.get('engine')=='cinema-08-09' and cfg.get('workflow')=='V9.5'
         and cfg.get('media')=='motion','unregistered motion pipeline, no release adapter')
    need(cfg.get('fps')==24 and cfg.get('strata',0)>=7,'invalid production profile')
    return 'audit-release'
def coverage(rows,used):
    need({ident for ident,_ in used}=={str(i) for i in range(len(rows))},'rough cut omits shot')
def risk(rows,cuts,used,window):
    coverage(rows,used)
    for i,(row,(a,b)) in enumerate(zip(rows,cuts)):
        peak=row['peak']
        need((str(i),peak-window(a,b,peak).start) in used,'rough cut misses risk frame '+str(i))

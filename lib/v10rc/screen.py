"""Internal screening. Never infer realism or user consent from an image statistic."""
from pathlib import Path
import re,hashlib,json,html,shutil,tempfile
import numpy as np
from PIL import Image
from quality import guard, form
from street.checks import problems,response,cast

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]

def read(path):
    return json.loads(path.read_text())

def sha(path):
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()

def require(ok,why):
    if not ok:raise ValueError('internal review: '+why)

def reduced(path):
    with Image.open(path) as im:
        return np.array(im.convert('RGB').resize((128,64),Image.Resampling.LANCZOS),dtype='f')

def delta(x,y):
    return float(np.abs(x-y).mean())

def screen_images(hero,side,phone,rejected):
    a,b,c=map(reduced,(hero,side,phone))
    reasons=[]
    if a.mean(2).std()<5 or (a.mean(2)<4).mean()>.75 or (a.mean(2)>251).mean()>.75:
        reasons.append('blank or clipped frame')
    if delta(a,b)<2:reasons.append('no distinct side view')
    if delta(a,c)>4:reasons.append('unrelated phone view')
    for path in rejected:
        if delta(a,reduced(path))<3:
            reasons.append('near duplicate of rejected '+path.name)
    return reasons

def street(study,raw,proof):
    path=study/'review/street.json'
    require(path.is_file(),'missing measurements for rain')
    report=read(path)
    require(report['proof']==proof,'stale street report')
    row=report['full']
    for k in ('mesh.bin','volume.bin','volume.cfg','side.ppm','on.ppm','reflection.ppm'):
        require(row['inputs'][k]==raw[k.removesuffix('.ppm')],'wrong street evidence '+k)
    m=row['observations']
    seen=response(study/'review/rain-on.webp',study/'review/rain-reflection.webp')
    require(m['blue_patch']==cast(study/'review/rain-on.webp'),'wrong coat response')
    require(m['reflection_area']==seen,'wrong reflection response')
    require(not problems(m) and not row['issues'],'street defects')
    return sha(path)

def assess(study,cfg,rec,proof):
    refs=read(HERE/'references.json')
    bad=[]
    for entry in refs:
        p=ROOT/entry['path']
        if entry['role']=='rejected' and p.suffix in ('.jpg','.webp','.png'):
            require(sha(p)==entry['sha256'],'changed negative reference')
            bad.append(p)
    require(bad,'empty rejection history')
    require(set(cfg['sets'])==set(rec['sets']) and cfg['sets'],'set coverage')
    reports={}
    veto=read(HERE/'veto.json')
    for name in cfg['sets']:
        require(re.fullmatch('[a-zA-Z0-9_-]+',name),'unsafe set name')
        raw=rec['sets'][name]
        frames=[study/'review'/(name+'-'+k+'.webp') for k in ('hero','side','phone')]
        reasons=screen_images(*frames,bad)
        for row in veto:
            if raw['hero']==row['hero'] or raw['on']==row['on']:
                reasons.append(row['reason'])
        if name=='rain':
            try:reports[name]=street(study,raw,proof)
            except ValueError as e:reasons.append(str(e))
        require(not reasons,name+' / '+' / '.join(reasons))
    coach_header='../../lib/v10rc/coach/grand.h'
    locked=(study/'lock.json').is_file() and coach_header in read(study/'lock.json')['files']
    # Scope this two-set protocol to the study and its replays. Importing a
    # coupe into a different layout must not force these cameras or shot IDs.
    if study.resolve()==ROOT/'lab/carriage' or (locked and set(cfg['sets'])=={'harbor','court'}):
        from coach.audit import verify
        path=study/'review/reuse.json'
        require(path.is_file(),'missing independent carriage replay')
        verify(read(path),cfg,rec['sets'],proof)
        reports['reuse']=[sha(path),sha(HERE/'coach/audit.py')]
    # Production profiles are checked by studio.check_source before this step.
    if cfg.get('engine')=='cinema-08-09':
        reports['objects']=guard.machine(study,cfg,rec,proof)
        if proof not in (guard.CARRIAGE,read(guard.HERE/'assets.json')['haiyan-v2']['proof']):
            reports['form']=form.review(study,cfg,final=True)
    return reports

def ready(study,cfg,rec,proof,criteria):
    extra=assess(study,cfg,rec,proof)
    p=study/'review/internal.json'
    require(p.is_file(),'missing editorial inspection')
    log=read(p)
    require(log['proof']==proof and set(log['sets'])==set(cfg['sets']),'different batch')
    for name,entry in log['sets'].items():
        require(entry['decision']=='submit' and entry['blockers']==[],'withheld '+name)
        require(isinstance(entry['reviewer'],str) and entry['reviewer'].strip(),'missing reviewer')
        for k in (*criteria,'hero','phone','side'):
            note=entry['notes'][k]
            require(isinstance(note,str) and note.strip(),'missing review '+name+'/'+k)
        require(len(set(entry['notes'].values()))>=8,'copied review notes')
    if 'objects' in extra:
        extra['objects']=guard.editorial(study,cfg,proof,extra['objects'])
    return [sha(p),extra,sha(Path(__file__)),sha(HERE/'street/checks.py'),
            sha(HERE/'references.json'),sha(HERE/'veto.json')]

def package(study,output,cfg,rec,proof,criteria):
    # Export approved-for-review pixels only. Never copy a scratch site wholesale.
    key=ready(study,cfg,rec,proof,criteria)
    require(not output.exists(),'choose a fresh destination')
    output.parent.mkdir(parents=True,exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        folder=Path(tmp)/'review'
        folder.mkdir()
        body=['<!doctype html><meta charset="utf-8"><meta name="viewport" content="width=device-width">',
              '<title>静帧审阅</title><style>body{margin:0;background:#101315;color:#eee;font:16px system-ui}img{width:100%;display:block}figure{max-width:1600px;margin:1em auto}</style>']
        for name in cfg['sets']:
            path=folder/(name+'.webp')
            shutil.copyfile(study/'review'/(name+'-hero.webp'),path)
            require(sha(path)==read(study/'review/proof.json')['review/'+name+'-hero.webp'],'changed hero')
            body.append(f'<figure><figcaption>{html.escape(name)}</figcaption><img src="{path.name}"></figure>')
        require(sha(study/'review/proof.json')==proof and ready(study,cfg,rec,proof,criteria)==key,'changed during export')
        (folder/'index.html').write_text('\n'.join(body))
        folder.rename(output)

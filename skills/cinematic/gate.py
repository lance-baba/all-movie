"""Fail closed on missing locks, evidence, checks or approval. No remote writes."""
import argparse,hashlib,json,sys
from pathlib import Path
from math import isfinite

def require(ok,msg):
    if not ok: raise ValueError(msg)

def check(root,mode):
    base_checks(root,mode)
    cfg=json.loads((root/'profile.json').read_text())
    lock=json.loads((root/'lock.json').read_text())
    attached=None
    if cfg.get('study') and cfg.get('media')!='stills':
        attached=json.loads((root/cfg['study']/'profile.json').read_text()).get('workflow')
    if 'V9.5' in (cfg.get('workflow'),lock.get('workflow'),attached):
        sys.path.insert(0,str(Path(__file__).resolve().parents[2]/'lib/v95'))
        from accept import check95
        check95(root,mode,cfg,lock)

def base_checks(root,mode):
    def read(name):
        return json.loads((root/name).read_text())
    def evidence(name):
        p=root/name
        require(p.is_file() and p.stat().st_size>0,'missing '+name)
        return p
    import stills
    if mode in ('stills','art'):
        stills.evidence(root,mode=='art')
        return
    if not stills.legacy(root):
        if mode=='setup':
            stills.pinned(root)
            return
        stills.before_motion(root)
    elif mode=='setup':
        raise ValueError('historical project')
    lock=read('lock.json')
    for name in ('WORKSHEET.md','profile.json'):
        require(name in lock['files'],'unlocked '+name)
    for name,digest in lock['files'].items():
        require(hashlib.sha256(evidence(name).read_bytes()).hexdigest()==digest,'changed '+name)
    cfg=read('profile.json')
    require(cfg['fps']>0 and cfg['frames']>0 and cfg['engine']==lock['engine'],'profile mismatch')
    start=0
    require(cfg['cuts'],'no cuts')
    for first,last in cfg['cuts']:
        require(start==first<=last,'gap or overlap at '+str(start))
        start=last+1
    require(start==cfg['frames'],'wrong duration')
    if mode=='plan': return
    result=read('review/results.json')
    for k in ('decode','cuts','audio','frames','playback'):
        evidence(result['technical'][k])
    require(result['digest']==hashlib.sha256(evidence('SHA256SUMS').read_bytes()).hexdigest(),'delivery changed')
    require(result['lock']==hashlib.sha256(evidence('lock.json').read_bytes()).hexdigest(),'lock changed')
    evidence('REVIEW.md')
    if cfg['features']:
        metrics=read('review/switches.json')
        for name,code in cfg['features'].items():
            seen=set()
            for frame,scene in cfg['samples'][name].items():
                value,area=metrics[frame][code]
                require(isfinite(value) and value>0 and 0<area<=1,'zero response '+name)
                require(0<=int(frame)<start and scene,'invalid sample')
                evidence('review/%03d-%s.webp'%(int(frame),code))
                seen.add(scene)
            require(len(seen)>=2,'need two sets '+name)
    require(result['technical_pass'] is True,'technical checks pending')
    if mode!='preview':
        for key in ('normal_speed_review','art_direction'):
            require(result[key]['passed'] is True,'no approval for '+key)
            evidence(result[key]['record'])
        if mode=='library':
            for name in cfg['features']:
                evidence(result['reuse'][name])
            require(result['reuse_approved'] is True,'no library signoff')

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('project',type=Path)
    p.add_argument('mode',choices=['setup','stills','art','plan','preview','release','library'])
    args=p.parse_args()
    try:check(args.project,args.mode)
    except (KeyError,OSError,ValueError,TypeError,AttributeError) as exc:
        sys.exit('HOLD '+str(exc))
    print('PASS '+args.mode)

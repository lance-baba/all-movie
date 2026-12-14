"""Cinematic 1.7 RC. Dispatch, measure and rerender, never issue release approval."""
from pathlib import Path
import json,hashlib,time
import numpy as np

def need(ok,reason):
    if not ok:raise ValueError(reason)
def sha(p):
    with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def save(p,obj):
    p.write_text(json.dumps(obj,ensure_ascii=False,indent=2,allow_nan=False)+'\n')
def metric(a,b,rect,stride=1):
    need(a.shape==b.shape and a.ndim==3 and a.shape[2]==3,'bad samples')
    d=np.float32(a)-np.float32(b)
    def score(x):
        need(x.size>0,'empty region')
        return [round(float(10*np.log10(65025/max(float((x*x).mean()),1e-10))),4),
                round(float(abs(x).mean()),4)]
    x,y,r,t=rect
    need(0<=x<r<=a.shape[1]*stride and 0<=y<t<=a.shape[0]*stride,'region')
    return [*score(d),*score(d[y//stride:t//stride,x//stride:r//stride])]
def judge(scores,limits):
    need(len(limits)==4 and np.isfinite(limits).all() and min(limits)>=0,'limits')
    need(len(scores)>=3,'insufficient coverage')
    values=np.array(list(scores.values()))
    need(values.shape==(len(scores),4) and np.isfinite(values).all(),'scores')
    need(np.all(values>=0) and np.all(values[:,1::2]<=255),'metric range')
    db,err,local,mae=limits
    issues=[]
    if values[:,0].min()<db:issues.append('full PSNR')
    if values[:,1].max()>err:issues.append('full MAE')
    if values[:,2].min()<local:issues.append('detail PSNR')
    if values[:,3].max()>mae:issues.append('detail MAE')
    return issues
def check_motion(state):
    need(all(np.isfinite(state[k]) for k in ('min','median','max')),'motion metrics')
    need(0<=state['min']<=state['median']<=state['max'],'motion range')

def climb(levels,probe,finish,limits,frames,trajectory):
    """Each tier renders its probes, then completes only if its worst probe passes."""
    need(levels and len(levels)==len(set(levels)), 'tier list')
    frames=set(frames)
    log=[]
    for name in levels:
        t=time.monotonic()
        values=probe(name)
        need(set(values)==set(frames),'missing probe')
        errors=judge(values,limits)
        item=dict(tier=name,probes=values,errors=errors)
        if not errors:
            movie=finish(name)
            checks,issues=trajectory(movie)
            check_motion(checks)
            item['motion']=checks
            errors.extend(issues)
        item['seconds']=time.monotonic()-t
        log.append(item)
        if not errors:return log,movie
    raise ValueError('HOLD '+json.dumps(log))

def verify_attempts(report,levels,targets,limits,review_motion=None):
    """Replay the gate from the measurement log without trusting a selected tier."""
    log=report['attempts']
    need(0<len(log)<=len(levels),'attempt count')
    for index,item in enumerate(log):
        need(item['tier']==levels[index],'skipped tier')
        need(set(item['probes'])=={str(i) for i in targets},'probe coverage')
        errors=judge(item['probes'],limits)
        if errors:
            need(item['errors']==errors,'bad score decision')
        else:
            state=item['motion']
            check_motion(state)
            if review_motion:
                need(item['errors']==review_motion(state),'motion decision')
        need(bool(item['errors'])==(index<len(log)-1),'unresolved or spurious retry')
        need(np.isfinite(item['seconds']) and item['seconds']>0,'missing wall time')
    return log[-1]['tier']

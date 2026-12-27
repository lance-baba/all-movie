"""Build versioned grasp references from Schulz et al. See ../CREDITS.md."""
from pathlib import Path
import hashlib, json, argparse, collections
import numpy as np
import pandas as pd
from scipy.ndimage import median_filter, gaussian_filter1d
from scipy.interpolate import interp1d

ROOT = Path(__file__).resolve().parent.parent
OBJECTS = ('stick','ball','screw','box','knife','glass','assembly','disk')
STREAMS = [
 (58597369,'1fc188ff3b667873621c6f92f17846f1'), (58597384,'cba402b4626361d60e1afe7f906fdc51'),
 (58597381,'814449c7ae5c32800775448ea8576100'), (58597390,'0b3f958f18bb756b4373d37f4c18a13e'),
 (58597387,'b99fe9ac02c1d524997104ccc7e814aa')]
def unit(a):
    return a/np.maximum(np.linalg.norm(a,axis=-1,keepdims=True),1e-8)

def trial(t):
    # Some rows at the start still name the previous target. Never use row zero.
    if t.trial_success.min()!=1:return 'failed'
    ts=t.glove_timestamps.to_numpy()/1000.
    if np.any(np.diff(ts)<=0):return 'clock'
    active=t.hand_active.to_numpy()==1
    if active.sum()<20:return 'no_reach'
    label=t.target_object[active].dropna().astype(int)
    if not len(label):return 'missing_label'
    obj=label.mode().iloc[0]
    if obj not in range(8) or (label==obj).mean()<.9:return 'label_change'
    # Board channels are spatial slots, not object IDs. Block 0 uses a fixed box.
    slot=3 if int(t.block.iloc[0])==0 else int(t.trial_number.iloc[0])
    m=t[[f'board_data_{k}' for k in range(8)]].to_numpy()
    board=m[:,slot]
    baseline=np.nanmedian(board[:50])
    if not np.isfinite(baseline) or baseline>135:return 'bad_baseline'
    # Lifted object leaves the rangefinder reading the distant background.
    high=median_filter(((board>baseline+80)&(board<2000)).astype('uint8'),size=15)>0
    blocks=np.flatnonzero(np.diff(np.r_[0,high,0])).reshape(-1,2)
    if not len(blocks):return 'no_lift'
    i,j=max(blocks,key=lambda r:r[1]-r[0])
    if j>=len(ts) or ts[j]-ts[i]<.6 or active[i:j].mean()<.85:return 'unstable_lift'
    evidence=np.mean((m[i:j]>np.nanmedian(m[:50],axis=0)+80)&(m[i:j]<2000),axis=0)
    if evidence[slot]<.8 or np.delete(evidence,slot).max()>.5:return 'ambiguous'
    if not (board[j:j+25]<baseline+40).sum()>=5:return 'no_return'
    first,last=np.flatnonzero(active)[[0,-1]]
    if ts[i]-ts[first]<.20 or ts[last]-ts[j]<.16:return 'incomplete'
    q=t.iloc[:,:75].to_numpy(dtype=float).reshape(-1,5,5,3)*1000
    if not np.isfinite(q).all():return 'missing'
    # Fit an anatomical palm frame for each measurement. 0 = thumb CMC proxy, 6/21 = MCP.
    q=q-q[:,0,0,None,None,:]
    x=unit(q[:,4,1]-q[:,1,1])
    y=unit(np.cross(q[:,2,1],x))
    z=unit(np.cross(x,y))
    q=q@np.stack([x,y,z],axis=-1)[:,None]
    # Time warp each phase separately, including a short hold.
    knots=ts[[first,i,j,last]]
    times=np.interp(np.arange(65),[0,25,39,64],knots)
    path=interp1d(ts,gaussian_filter1d(q,1.7,axis=0),axis=0)(times)
    if np.linalg.norm(np.diff(path[:,:,1:],axis=2),axis=-1).min()<4:return 'degenerate'
    if np.linalg.norm(np.diff(path[:,:,-1],axis=0),axis=-1).max()>65:return 'jump'
    return int(obj),slot,np.diff(knots),path

def distance(q):
    return np.linalg.norm(q[...,0,-1,:]-q[...,1,-1,:],axis=-1)

def run(root):
    buckets=[[] for _ in OBJECTS]
    report={'source':'https://doi.org/10.6084/m9.figshare.30018508.v1','license':'CC BY 4.0',
            'attempts':0,'rows':0,'excluded':collections.Counter(),'files':[],'objects':{}}
    for p,(fid,md5) in enumerate(STREAMS,1):
        file=root/f'p{p}.csv'
        with file.open('rb') as f:
            if hashlib.file_digest(f,'md5').hexdigest()!=md5:
                raise ValueError(f'Bad source digest for {file}')
        data=pd.read_csv(file)
        assert list(data.columns[:75])==[f'SensorID_{i}_{a}' for i in range(25) for a in 'xyz']
        assert data.participant.eq(p).all()
        report['rows']+=len(data)
        report['files'].append(dict(id=fid,md5=md5,rows=len(data)))
        for key,values in data.groupby(['block','trial_number','rep_number','attempt_number']):
            report['attempts']+=1
            ans=trial(values)
            if isinstance(ans,str):
                report['excluded'][ans]+=1
            else:
                obj,slot,duration,path=ans
                buckets[obj].append(([p,*map(int,key),slot],duration,path))
        print(p,[len(x) for x in buckets],report['excluded'],flush=True)
    output={}
    for name,records in zip(OBJECTS,buckets):
        keys,durations,xyz=zip(*records)
        xyz=np.stack(xyz)
        durations=np.stack(durations)
        # Equal subject weight for the reference shape. Keep one real trial intact.
        lengths=np.linalg.norm(xyz[:,:,2,1],axis=-1).mean(axis=1)
        norm=xyz/lengths[:,None,None,None,None]
        pts=norm[:,:, :,2:,:]
        owners=np.array(keys)[:,0]
        med=np.median([np.median(pts[owners==p],axis=0) for p in np.unique(owners)],axis=0)
        error=((pts-med)**2).mean((1,2,3,4))
        best=int(np.argmin(error))
        apertures=distance(xyz)
        report['objects'][name]=dict(accepted=len(xyz),people=len(np.unique(owners)),representative=keys[best],
            median_seconds=np.median(durations,axis=0).round(3).tolist(),
            median_reach_max_gap_mm=round(float(np.median(apertures[:,:25].max(1))),1),
            median_hold_gap_mm=round(float(np.median(np.median(apertures[:,29:36],axis=1))),1),
            selected_seconds=durations[best].round(3).tolist())
        variations={}
        for pid in np.unique(owners):
            which=np.flatnonzero(owners==pid)
            k=int(which[np.argmin(error[which])])
            key=f'p{pid}'
            variations[key]=dict(representative=keys[k],selected_seconds=durations[k].round(3).tolist())
            output[f'{name}_{key}']=(xyz[k]*100).round().astype('<i2')
        report['objects'][name]['variants']=variations
        report['objects'][name]['default']=f'p{owners[best]}'
    report['accepted']=sum(map(len,buckets))
    print('used',report['accepted'])
    assert sum(report['excluded'].values())+report['accepted']==report['attempts']
    (ROOT/'research'/'counts.json').write_text(json.dumps(report,indent=2)+'\n')
    np.savez_compressed(ROOT/'grasps.npz',**output)

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('root',type=Path)
    run(parser.parse_args().root)

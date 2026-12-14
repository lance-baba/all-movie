"""Read-only paired offline audit. No frame from this program goes to the tracer."""
from pathlib import Path
import csv, hashlib, json, sys
import numpy as np
from compare import load, regions, subset

base=Path(__file__).resolve().parent
lab=base.parent
control=json.loads((lab/'haiyan-motion/review/audit.json').read_text())
seconds=json.loads((lab/'haiyan-speed/review/results.json').read_text())['reference']['timeEstimate']
def sha(p):
    with p.open('rb') as fp:return hashlib.file_digest(fp,'sha256').hexdigest()
def check(ok,msg):
    if not ok:raise ValueError(msg)
def stats(data):
    return [round(float(fn(data)),6) for fn in (np.min,np.mean,np.max)]
def green(im):
    return [int(np.sum((p[:,:,1]-p[:,:,0]>65)&(p[:,:,1]>200))) for p in
            (im[387:430,418:465],im[365:417,745:818])]
def luma(x):
    return x[:,:,0]*.2126+x[:,:,1]*.7152+x[:,:,2]*.0722
def blocks(im):
    return im.reshape(100,8,200,8).mean(axis=(1,3),dtype=np.float64)
def similarity(a,b):
    # Luma SSIM with non-overlapping 8x8 windows, population moments.
    x,y=blocks(a),blocks(b)
    xx,yy=x*x,y*y
    return float(np.mean((2*x*y+6.5025)*(2*(blocks(a*b)-x*y)+58.5225)/
                 ((xx+yy+6.5025)*(blocks(a*a)+blocks(b*b)-xx-yy+58.5225))))
def edges(y):
    return np.abs(np.diff(y,axis=0)).mean()+np.abs(np.diff(y,axis=1)).mean()
def psnr(d):
    return float(-10*np.log10(max(float(np.mean(d*d,dtype=np.float64))/65025,1e-12)))
def reasons(rows):
    failures=[]
    for key,fn in dict(PSNR=lambda r:r['dB']<40,MAE=lambda r:r['mae']>1.5,
                       detail=lambda r:min(r['roiDB'].values())<33,
                       temporal=lambda r:r.get('deltaMAE',0)>2).items():
        faulty=[r['frame'] for r in rows if fn(r)]
        if faulty:failures.append([key,len(faulty),faulty[0]])
    signs=np.array([r['green'] for r in rows])
    if np.max(signs[:60])>=np.min(signs[60:]):failures.append(['green',None,60])
    return failures
def audit(ref,out):
    run=json.loads((out/'run.json').read_text())
    for name,h in run['source'].items():check(sha(base/name)==h,'changed '+name)
    with (out/'times.csv').open() as file:times=list(csv.DictReader(file))
    check([int(t['frame']) for t in times]==list(range(72)),'frame count/order')
    check(int(times[0]['history'])==0,'nonempty history at start')
    check(all(int(t['history'])>0 for t in times[1:]),'no reprojection')
    sums={k:round(sum(float(t[k]) for t in times),5)
          for k in ['geometry','bvh','trace','refine','fog','rain','post','total']}
    check(0<=run['render']-sums['total']<3,'clock')
    rois={k:b for k,b in regions.items() if k!='all'}
    rows=[]
    for i in range(72):
        a,b=ref/f'{i}.ppm',out/f'{i}.ppm'
        check(sha(a)==control['rawFrameHashes'][i],'bad reference '+str(i))
        orig,test=load(a),load(b)
        check(orig.shape==test.shape==(800,1600,3),'shape')
        d=test-orig
        y,z=luma(orig),luma(test)
        row=dict(frame=i,sha=sha(b),dB=round(psnr(d),5),mae=round(float(np.abs(d).mean()),5),
                 ssim=round(similarity(y,z),7),edgeRatio=round(float(edges(z)/edges(y)),6),
                 green=green(test),roiDB={},roiMAE={})
        for k,rect in rois.items():
            part=subset(d,*rect)
            row['roiDB'][k]=round(psnr(part),4)
            row['roiMAE'][k]=round(float(np.abs(part).mean()),4)
        if i:
            row.update(deltaMAE=round(float(np.abs(d-prev).mean()),5),
                       step=round(float(np.abs(test-last).mean()),5))
        else:
            still=load(lab/'haiyan/review/haiyan-hero.webp')
            row.update(stillMAE=float(abs(still-test).mean()),stillDB=psnr(still-test))
        prev,last=d,test
        rows.append(row)
    check(len(set(r['sha'] for r in rows))==72,'duplicate')
    aggregate={k:stats([r[k] for r in rows if k in r]) for k in ['dB','mae','ssim','deltaMAE','edgeRatio','step']}
    for k in ['roiDB','roiMAE']:aggregate[k]={key:stats([r[k][key] for r in rows]) for key in rois}
    rollup=dict(originalSecondsEstimate=seconds,ratio=seconds/run['total'],run=run,phaseTotals=sums,
                originalMatches=sum(r['sha']==control['rawFrameHashes'][i] for i,r in enumerate(rows)),
                warnings=reasons(rows),summary=aggregate,ranges='min/mean/max',boxes=rois,frames=rows)
    return rollup
if __name__=='__main__':
    result=audit(*map(Path,sys.argv[1:3]))
    dst=Path(sys.argv[3])
    dst.write_text(json.dumps(result,indent=2)+'\n')
    print(result['ratio'],result['warnings'],result['summary'],flush=True)

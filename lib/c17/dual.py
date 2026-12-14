"""Cinematic 1.7. Two tracks, one clock. No release signatures."""
from pathlib import Path
from fractions import Fraction
import argparse,json,os,subprocess as sp,sys,time
import numpy as np
from gate import need,climb,verify_attempts,metric,sha,save

HERE=Path(__file__).resolve().parent
RATES=(24,30,48,60)
SPP=(1,4,9,16,25,36,49)
# Calibrated for the Qingling adapter only. Encoded 8-bit RGB before bloom.
LIMITS={'preview':[20,16,18,21],'production':[25,8,23,10]}
def plan(doc,track,fps=None):
    need(track in LIMITS,'track')
    if fps is None:fps=12 if track=='preview' else 24
    need(type(fps)==int and (fps==12 if track=='preview' else fps in RATES),'fps')
    need(doc['adapter']=='qingling','unregistered adapter')
    w=doc['previewWidth' if track=='preview' else 'width']
    need(type(w)==int and w%16==0 and 160<=w<=4096,'width')
    need(len(doc['shots'])==len(doc['cuts'])>0,'coverage')
    need(type(doc['tickRate'])==int and doc['tickRate']>0,'tick rate')
    rows=[]
    tick=0
    for i,((a,b),row) in enumerate(zip(doc['cuts'],doc['shots'])):
        need(a==tick and b>=a and type(a)==type(b)==int,'timeline')
        tick=b+1
        frames=Fraction((tick-a)*fps,doc['tickRate'])
        need(frames.denominator==1 and frames>=4,'fractional or short cut')
        n=int(frames)
        peak=int(Fraction(str(row['peak']))*fps)
        need(0<=row['peak'] and peak<n,'peak')
        risk=row['risk']
        need(risk in ('ordinary','motion','reflection','occlusion','lettering'),'unsupported risk, use original master')
        need(type(row['camera'])==int and 0<=row['camera']<=6,'camera')
        x,y,u,v=row['box']
        need(0<=x<u<=1 and 0<=y<v<=1,'region')
        box=[int(x*w),int(y*w/2),int(u*w),int(v*w/2)]
        levels=[1,4] if track=='preview' else list(SPP[1:])
        rows.append(dict(i=i,camera=row['camera'],risk=risk,levels=levels,box=box,frames=n,
                         start=sum(j['frames'] for j in rows),fps=fps,width=w,
                         probes=sorted({0,(n-1)//2,n-1,peak})))
    return dict(track=track,fps=fps,limits=LIMITS[track],shots=rows)

def issues(state):
    errs=[]
    need(np.isfinite(state['exposure']) and state['exposure']>=0,'exposure')
    if state['min']<.03:errs.append('freeze')
    if state['max']>max(4*state['median'],12):errs.append('jump')
    if state['exposure']>10:errs.append('flash')
    return errs

def review(movie,row):
    info=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_streams','-of','json',movie]))['streams'][0]
    fps,n,w=(row[k] for k in ('fps','frames','width'))
    need([info['width'],info['height'],int(info['nb_frames']),Fraction(info['avg_frame_rate'])]==[w,w//2,n,fps],'video spec')
    times=sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries','packet=pts','-of','csv=p=0',movie]).splitlines()
    need(sorted(int(t)*Fraction(info['time_base'])*fps for t in times)==list(range(n)),'cadence')
    data=sp.check_output(['ffmpeg','-v','error','-xerror','-i',movie,'-vf','scale=320:160','-pix_fmt','gray','-f','rawvideo','-'])
    y=np.frombuffer(data,np.uint8).reshape(n,160,320).astype(np.float32)
    delta=np.diff(y,axis=0)
    step=abs(delta).mean((1,2))
    state=dict(min=float(step.min()),median=float(np.median(step)),max=float(step.max()),
               exposure=float(abs(delta.mean((1,2))).max()))
    return state,issues(state)

def render(row,root,bin,limits):
    # The station retains a temporal ring buffer. Meter the actual resolved
    # frames inside the same pass instead of rendering a second probe window.
    fps,n,w=(row[k] for k in ('fps','frames','width'))
    folder=root/str(row['i'])
    folder.mkdir()
    def movie(spp):return folder/f'{spp}.mp4'
    def probe(spp):
        grid=folder/str(spp)
        grid.mkdir()
        env=dict(os.environ,OMP_NUM_THREADS='4',C17_FPS=str(fps),C17_SPP=str(spp),
                 C17_CHECK=','+','.join(map(str,row['probes']))+',',C17_METERS=str(grid))
        cmd=[bin/'take',str(row['camera']),'0',str(n-1),str(n),str(w),'0']
        with sp.Popen(cmd,env=env,cwd=bin/'6',stdout=sp.PIPE) as p:
            sp.run(['ffmpeg','-v','error','-n','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w//2}',
                    '-framerate',str(fps),'-i','pipe:0','-pix_fmt','yuv420p','-c:v','libx264','-threads','2',
                    '-crf','14','-g',str(fps),'-video_track_timescale','24000',movie(spp)],stdin=p.stdout,check=True)
            need(p.wait()==0,'render failed')
        scores={}
        for i in row['probes']:
            pixels=np.fromfile(grid/f'{i}.rgb',np.uint8).reshape(w//16,w//8,2,3)
            scores[i]=metric(pixels[:,:,0,:],pixels[:,:,1,:],row['box'],8)
        print(row['i'],spp,scores,flush=True)
        return scores
    log,path=climb(row['levels'],probe,movie,limits,row['probes'],lambda p:review(p,row))
    record=dict(attempts=log,sha256=sha(path),file=str(path.relative_to(root)))
    save(folder/'record.json',record)
    return record

def binding(bin):
    need(sha(bin/'binding.json')==sha(HERE/'station/binding.json'),'unregistered build')
    b=json.loads((bin/'binding.json').read_text())
    need(set(b)==set(['take','main.cpp','resolve.cpp','letters','grid.h','tracer.h','mountain.h','6/volume.bin','6/volume.cfg','6/mesh.bin','6/direction.bin']),'binding')
    for name,h in b.items():need(sha(bin/name)==h,name)
    return sha(bin/'binding.json')

def run(profile,track,fps,bin,root):
    profile_hash=sha(profile)
    p=plan(json.loads(profile.read_text()),track,fps)
    root.mkdir()
    t=time.monotonic()
    doc=dict(plan=p,profile=profile_hash,binding=binding(bin),shots=[])
    for row in p['shots']:
        doc['shots'].append(render(row,root,bin,p['limits']))
    doc['seconds']=time.monotonic()-t
    need(sha(profile)==profile_hash and binding(bin)==doc['binding'],'changed during rendering')
    save(root/'report.json',doc)
    print('seconds',doc['seconds'])


def validate(profile,track,fps,doc,root=None):
    expected=plan(json.loads(profile.read_text()),track,fps)
    need(doc['plan']==expected and doc['profile']==sha(profile),'timeline or track changed')
    need(doc['binding']==sha(HERE/'station/binding.json'),'foreign renderer')
    need(np.isfinite(doc['seconds']) and doc['seconds']>0,'timing')
    need(len(expected['shots'])==len(doc['shots']),'missing shot')
    for row,record in zip(expected['shots'],doc['shots']):
        chosen=verify_attempts(record,row['levels'],row['probes'],expected['limits'],issues)
        need(record['file']==f"{row['i']}/{chosen}.mp4",'tier changed')
        if root is None:continue
        folder=root/str(row['i'])
        need(json.loads((folder/'record.json').read_text())==record,'shot record')
        for attempt in record['attempts']:
            grid=folder/str(attempt['tier'])
            w=row['width']
            for i in row['probes']:
                raw=np.fromfile(grid/f'{i}.rgb',np.uint8).reshape(w//16,w//8,2,3)
                values=metric(raw[:,:,0,:],raw[:,:,1,:],row['box'],8)
                need(values==attempt['probes'][str(i)],'changed probe')
            if 'motion' in attempt:
                state,errs=review(folder/f"{attempt['tier']}.mp4",row)
                need(state==attempt['motion'] and errs==attempt['errors'],'changed motion')
        movie=root/record['file']
        need(not movie.is_symlink() and sha(movie)==record['sha256'],'changed take')
    return expected

def check(profile,track,fps,root):
    doc=json.loads((root/'report.json').read_text())
    validate(profile,track,fps,doc,root)
    print('PASS technical checks only',track,doc['plan']['fps'],'fps')
    return doc

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('profile',type=Path)
    parser.add_argument('track',choices=list(LIMITS))
    parser.add_argument('--fps',type=int)
    parser.add_argument('--bin',type=Path)
    parser.add_argument('--out',type=Path)
    parser.add_argument('--check',type=Path)
    a=parser.parse_args()
    if a.check:
        need(not a.out and not a.bin,'check only')
        check(a.profile,a.track,a.fps,a.check.resolve())
        sys.exit(0)
    if not a.bin and not a.out:print(json.dumps(plan(json.loads(a.profile.read_text()),a.track,a.fps),indent=2))
    else:
        need(a.bin and a.out,'need --bin and --out')
        run(a.profile,a.track,a.fps,a.bin.resolve(),a.out.resolve())
        check(a.profile,a.track,a.fps,a.out.resolve())

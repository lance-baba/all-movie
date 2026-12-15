"""One optical pipeline per environment, one scheduler and gate for both tracks."""
from fractions import Fraction
import math
from prepare import *
from compile import manifest
sys.path.insert(0,str(ROOT/'lib/c17'))
from dual import issues,review,RATES
from gate import climb,metric,verify_attempts,judge
from contextlib import ExitStack
import numpy as np

VERSION='10-rc1'
LIMITS={'station':([20,16,18,21],[25,8,23,10]),
        'harbor':([23,10,20,14],[28,6,25,8]),
        'court':([23,10,20,14],[28,6,25,8])}
def plan(profile,track,fps=None):
    doc=read(profile)
    need(set(doc)=={'version','shots'} and doc['version']==VERSION,'not a V10 profile')
    need(track in ('preview','production'),'track')
    pro=track=='production'
    if fps is None:fps=24 if pro else 12
    need(type(fps)==int and (fps in RATES if pro else fps==12),'frame rate')
    need(type(doc['shots'])==list and doc['shots'],'empty timeline')
    start=0
    rows=[]
    for i,s in enumerate(doc['shots']):
        need(set(s)=={'set','camera','at','seconds','peak','box'},'unknown or missing shot field')
        name=s['set']
        need(name in LIMITS,'unsupported set, go through stills and art first')
        engine='qingling' if name=='station' else 'ignition'
        camera=s['camera']
        need(type(camera)==int and 0<=camera<=6,'camera')
        if engine=='ignition':need((camera<4)==(name=='harbor'),'wrong set')
        lo,hi=read(LAB/engine/'profile.json')['cuts'][camera]
        need(all(type(v) in (float,int) and math.isfinite(v) for v in [s['at'],s['seconds'],s['peak'],*s['box']]),'number')
        duration,at,peak=(Fraction(str(s[k])) for k in ('seconds','at','peak'))
        relative=at if engine=='qingling' else at-Fraction(lo,24)
        window=Fraction(hi+1-lo,24)
        need(relative>=0 and relative+duration<=window,'outside camera path')
        need(0<=peak<duration and duration>=Fraction(1,2),'risk time or duration')
        need((duration*12).denominator==(duration*fps).denominator==1,'subframe cut')
        n=int(duration*fps)
        w=960 if pro else 640
        x,y,u,v=s['box']
        need(0<=x<u<=1 and 0<=y<v<=1 and u-x>=.1 and v-y>=.1,'detail box')
        probes={0,(n-1)//2,n-1,int(peak*fps)}
        # Never leave more than one second between measurements.
        probes.update(range(fps,n,fps))
        rows.append(dict(i=i,scene=name,camera=camera,clock=float(at),origin=float(relative/window),
                         span=float(duration/window),width=w,start=start,frames=n,fps=fps,
                         limits=LIMITS[name][int(pro)],levels=[4,9,16,25,36,49] if pro else [1,4],
                         box=[int(x*w),int(y*w/2),int(u*w),int(v*w/2)],probes=sorted(probes)))
        start+=n
    return dict(version=VERSION,track=track,profile=sha(profile),fps=fps,frames=start,shots=rows)
def verify_build(cache):
    expected=read(HERE/'reference.json')
    need(read(cache/'binding.json')==expected==manifest(cache),'renderer, scene or lighting drift')
    return sha(cache/'binding.json')

def measurements(row,folder):
    w=row['width']
    before,after={},{}
    for i in row['probes']:
        d=np.fromfile(folder/f'{i}.rgb',np.uint8).reshape(w//16,w//8,3,3)
        for j,result in enumerate((before,after),1):
            result[i]=metric(d[:,:,0,:],d[:,:,j,:],row['box'],8)
    return before,after

def choose(tier,base,corrected,limits):
    """Never switch reconstruction within a shot. Keep the original on a tie."""
    if tier==1:
        need(base==corrected,'preview mismatch')
        return 'base'
    if tier==49:return 'direct'
    def quality(samples):
        judge(samples,limits)
        values=np.asarray(list(samples.values()))*[1,-1,1,-1]
        return np.concatenate([values.mean(0),values.min(0)])
    gain=quality(corrected)-quality(base)
    return 'recover' if (gain>=0).all() and (gain>0).any() else 'base'

def encode(cmd,paths,row,cwd,e):
    # Same traced frames, two independent encoders. Never add extra time samples.
    w,n,fps=(row[k] for k in ('width','frames','fps'))
    with ExitStack() as stack:
        writers=[stack.enter_context(sp.Popen([
            'ffmpeg','-nostdin','-v','error','-n','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w//2}',
            '-framerate',str(fps),'-i','pipe:0','-c:v','libx264','-pix_fmt','yuv420p','-threads:v','1',
            '-crf','14','-g',str(fps),'-video_track_timescale','24000','-movflags','+faststart',path],
            stdin=sp.PIPE)) for path in paths]
        reader=stack.enter_context(sp.Popen(cmd,cwd=cwd,env=e,stdout=sp.PIPE))
        size=w*w//2*3
        for _ in range(n):
            for proc in writers:
                frame=reader.stdout.read(size)
                need(len(frame)==size,'incomplete camera read')
                proc.stdin.write(frame)
        need(not reader.stdout.read(1) and reader.wait()==0,'adapter failed')
        for proc in writers:
            proc.stdin.close()
            need(proc.wait()==0,'encoder failed')

def shoot(row,cache,out):
    name=row['scene']
    program=cache/('platform' if name=='station' else 'drive')/'take'
    cwd=cache/{'station':'station/6','harbor':'drive/2','court':'drive/3'}[name]
    w,n,fps=row['width'],row['frames'],row['fps']
    folder=out/str(row['i'])
    folder.mkdir()
    pairs={}
    def movie(spp):return folder/f"{spp}-{pairs[str(spp)]['choice']}.mp4"
    def render(spp):
        meters=folder/str(spp)
        meters.mkdir()
        e=dict(env(),C17_FPS=str(fps),C17_SPP=str(spp),V10_CLOCK=str(row['clock']),
               V10_START=str(row['origin']),V10_SPAN=str(row['span']),
               C17_CHECK=','+','.join(map(str,row['probes']))+',',C17_METERS=str(meters))
        cmd=[program,str(row['camera']),'0',str(n-1),str(n),str(w),'0']
        names=['base'] if spp==1 else ['direct'] if spp==49 else ['recover','base']
        encode(cmd,[folder/f'{spp}-{v}.mp4' for v in names],row,cwd,e)
        base,corrected=measurements(row,meters)
        pick=choose(spp,base,corrected,row['limits'])
        pairs[str(spp)]=dict(base=base,recover=corrected,choice=pick)
        scores=base if pick=='base' else corrected
        print(name,spp,pick,scores,flush=True)
        return scores
    attempts,path=climb(row['levels'],render,movie,row['limits'],row['probes'],lambda p:review(p,row))
    record=dict(attempts=attempts,pairs=pairs,file=str(path.relative_to(out)),movie=sha(path))
    write(folder/'record.json',record)
    return record

def batch(profile,track,fps,cache,out):
    p=plan(profile,track,fps)
    source=verify_build(cache)
    out.mkdir()
    start=time.monotonic()
    shots=[]
    for row in p['shots']:
        shots.append(shoot(row,cache,out))
    need(verify_build(cache)==source and sha(profile)==p['profile'],'inputs changed')
    write(out/'report.json',dict(plan=p,renderer=source,shots=shots,seconds=round(time.monotonic()-start,3)))

def verify(profile,track,fps,doc,root=None):
    """Recompute decisions. With a work tree, remeasure probes and decode shots."""
    p=plan(profile,track,fps)
    need(doc['plan']==p and doc['renderer']==sha(HERE/'reference.json'),'stale plan or renderer')
    need(len(doc['shots'])==len(p['shots']),'incomplete cut')
    need(math.isfinite(doc['seconds']) and doc['seconds']>0,'wall time')
    for row,item in zip(p['shots'],doc['shots']):
        spp=verify_attempts(item,row['levels'],row['probes'],row['limits'],issues)
        pairs=item['pairs']
        need(set(pairs)=={str(a['tier']) for a in item['attempts']},'unpaired samples')
        for a in item['attempts']:
            tier=str(a['tier'])
            pair=pairs[tier]
            base,corrected=pair['base'],pair['recover']
            need(set(base)==set(corrected)==set(a['probes']),'bad comparison')
            choice=choose(a['tier'],base,corrected,row['limits'])
            need(choice==pair['choice'] and (base if choice=='base' else corrected)==a['probes'],'regressed selection')
            path=f"{row['i']}/{tier}-{choice}.mp4"
            if a['tier']==spp:need(item['file']==path,'unbound output')
            if root is None:continue
            samples=measurements(row,root/str(row['i'])/tier)
            need(json.loads(json.dumps(samples))==[base,corrected],'altered evidence')
            if 'motion' in a:
                state,errors=review(root/path,row)
                need(state==a['motion'] and errors==a['errors'],'motion changed')
        if root is not None:
            path=root/item['file']
            need(not path.is_symlink() and sha(path)==item['movie'],'file changed')
            need(read(path.parent/'record.json')==item,'changed record')
    return p

def filmstrip(doc,out):
    # Concat only the checked streams. No skipped/duplicated timestamps.
    manifest=out/'takes.txt'
    manifest.write_text(''.join("file '"+s['file']+"'\n" for s in doc['shots']))
    movie=out/'trial.mp4'
    run(['ffmpeg','-nostdin','-v','error','-n','-f','concat','-safe','1','-i',manifest,
         '-c','copy','-movflags','+faststart',movie])
    return movie

def pixels(movie,p):
    import hashlib
    ref=p['shots'][0]
    # Verify container timing separately at every edit boundary. A story cut is not a flash.
    times=sp.check_output(['ffprobe','-v','error','-select_streams','v','-show_entries',
        'packet=pts_time','-of','csv=p=0',movie]).splitlines()
    need(len(times)==p['frames'] and all(abs(t*p['fps']-i)<.001 for i,t in enumerate(sorted(map(float,times)))),'cut timestamps')
    w=ref['width']
    with sp.Popen(['ffmpeg','-nostdin','-v','error','-xerror','-i',movie,'-an','-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE) as proc:
        digest=hashlib.sha256()
        for i in range(p['frames']):
            frame=proc.stdout.read(w*w//2*3)
            need(len(frame)==w*w//2*3,'wrong dimensions')
            digest.update(frame)
        need(not proc.stdout.read(1) and proc.wait()==0,'decode error')
    return digest.hexdigest()

def calibration(plan,entry):
    if plan['profile']==sha(HERE/'trial.json') and plan['track']=='preview':
        need(entry['rgb']==read(HERE/'calibration.json')['preview'],'unmatched calibration pixels')

def match_cut(doc,out,movie):
    """Check the final cut against decoded shot pixels, even with a rewritten receipt."""
    import hashlib
    joined=hashlib.sha256()
    for item in doc['shots']:
        with sp.Popen(['ffmpeg','-v','error','-xerror','-i',out/item['file'],'-an',
                       '-pix_fmt','rgb24','-f','rawvideo','-'],stdout=sp.PIPE) as proc:
            while block:=proc.stdout.read(1024*1024):
                joined.update(block)
            need(proc.wait()==0,'shot decoding')
    actual=pixels(movie,doc['plan'])
    need(actual==joined.hexdigest(),'final cut does not contain the selected takes')
    return actual

def receipt(profile,track,fps,out):
    doc=read(out/'report.json')
    p=verify(profile,track,fps,doc,out)
    movie=filmstrip(doc,out)
    entry=dict(status='technical trial only',report=sha(out/'report.json'),movie=sha(movie),rgb=match_cut(doc,out,movie))
    calibration(p,entry)
    write(out/'receipt.json',entry)
    return entry
def audit(profile,track,fps,out):
    doc=read(out/'report.json')
    p=verify(profile,track,fps,doc,out)
    movie=out/'trial.mp4'
    entry=read(out/'receipt.json')
    need(entry==dict(status='technical trial only',report=sha(out/'report.json'),movie=sha(movie),rgb=match_cut(doc,out,movie)),'invalid receipt')
    calibration(p,entry)
    return entry

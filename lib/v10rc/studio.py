"""Triad study and shot gates. Does not write approvals. Run from a trusted checkout."""
import argparse
import screen
import hashlib
import json
import math
from pathlib import Path
import re
import subprocess as sp
import sys
import tempfile
from PIL import Image

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[1]
CHECK=ROOT/'skills/cinematic/gate.py'
CRITERIA=('scale','surface','lighting','composition','realism')
BAKE=('mesh.bin','volume.bin','volume.cfg')

def need(test,reason):
    if not test: raise ValueError(reason)

def read(p):
    return json.loads(p.read_text(encoding='utf-8'))

def sha(p):
    with p.open('rb') as f: return hashlib.file_digest(f,'sha256').hexdigest()

def digest(obj):
    return hashlib.sha256(json.dumps(obj,sort_keys=True,allow_nan=False).encode()).hexdigest()

def check_source(study):
    sp.run([sys.executable,CHECK,study,'stills'],check=True)
    cfg=read(study/'profile.json')
    proof=study/'review/proof.json'
    rec=read(study/'review/render.json')
    need(cfg['width']>=1600 and cfg['strata']>=7,'study quality')
    files=read(proof)
    for rel,h in files.items():
        need(sha(study/rel)==h,'stale study '+rel)
    for name,s in rec['sets'].items():
        for k in BAKE: need(re.fullmatch('[a-f0-9]{64}',s[k]),'missing bake '+name)
        for k in ('hero','side','on',*cfg['switches'],'lamps','air','phone',*(['rain'] if name=='rain' else [])):
            rel='review/'+name+'-'+k+'.webp'
            need(rel in files,'unbound '+rel)
            w=cfg['width'] if k=='hero' else 390 if k=='phone' else cfg['controlWidth']
            with Image.open(study/rel) as im:
                need(im.size==(w,w//2),'wrong size '+rel)
                if k=='phone':continue
                raw=f'P6\n{w} {w//2}\n255\n'.encode()+im.convert('RGB').tobytes()
                need(hashlib.sha256(raw).hexdigest()==s[k],'unrelated frame '+rel)
    return cfg,rec,sha(proof)

def explicit(r,fields):
    need(r['passed'] is True and all(isinstance(r[x],str) and r[x].strip()
        for x in ('reviewer','source','feedback')),'missing explicit review')
    for k in fields:
        need(r[k] is True and isinstance(r['notes'][k],str) and r['notes'][k].strip(),
             'missing or rejected '+k)

def shotlist(data,cfg):
    need(data['sets']==cfg['sets'],'set mapping changed')
    rows=data['shots']
    need(data['fps']==24 and data['width']==cfg['width'] and data['strata']==cfg['strata'],'quality drift')
    need(len(rows)==len(data['cuts']) and rows,'missing shots')
    pos=0
    for i,(row,(a,b)) in enumerate(zip(rows,data['cuts'])):
        need(row['id']==i and row['set'] in cfg['sets'],'unknown/duplicate shot')
        need(type(a)==type(b)==type(row['peak'])==int and pos==a<=row['peak']<=b,'cut gap or risk frame')
        need(row['risk'].strip() and all(type(row[k]) in (float,int) and 0<=row[k]<=1
             for k in ('start','stop')),'camera / risk missing')
        pos=b+1
    need(data['frames']==pos,'wrong total')
    return rows

def bind_motion(study,path,data,cfg,key,cache=None):
    if 'motionRenderer' not in data:
        return key,cfg
    need(data['motionRenderer']=='procedural-v1' and len(cfg['sets'])==1,'unknown motion renderer')
    root=path.resolve().parent
    need(path.name=='profile.json' and (root/data['study']).resolve()==study.resolve(),'wrong motion study')
    sp.run([sys.executable,CHECK,root,'plan'],check=True)
    lock=root/'lock.json'
    renderer=read(lock)['renderer']
    if cache is not None:
        need(sha(cache/'motion')==renderer,'motion binary drift')
        sid=str(next(iter(cfg['sets'].values())))
        for f in ('mesh.bin','volume.cfg'):
            need(sha(cache/'rest'/f)==sha(cache/sid/f),'rest pose drift '+f)
    return digest([key,sha(lock)]),dict(cfg,moving=renderer)

def plan(study,path,cache):
    cfg,rec,proof=check_source(study)
    inspection=screen.ready(study,cfg,rec,proof,CRITERIA)
    sp.run([sys.executable,CHECK,study,'art'],check=True)
    approval=study/'review/approval.json'
    for name in cfg['sets']:explicit(read(approval)['sets'][name],CRITERIA)
    data=read(path)
    need(data['proof']==proof,'wrong proof')
    rows=shotlist(data,cfg)
    for f in ('lens','letters'):
        need(sha(cache/f)==rec[f],'wrong '+f)
    for name,i in cfg['sets'].items():
        for k in BAKE:
            need(sha(cache/str(i)/k)==rec['sets'][name][k],'cache drift '+name+'/'+k)
    key=digest([sha(Path(__file__)),sha(approval),sha(path),proof,inspection])
    key,cfg=bind_motion(study,path,data,cfg,key,cache)
    return data,rows,key,cfg

def window(a,b,peak):
    n=min(b-a+1,72)
    start=max(a,min(peak-n//2,b+1-n))
    return range(start,start+n)

def samples(a,b,peak):
    return sorted({a,(a+b)//2,b,peak})

def render(cache,cfg,row,a,b,f,dest,mask=0):
    sid=cfg['sets'][row['set']]
    # At the endpoint select the exact saved pose. Keep time for weather.
    u=row['start'] if f==a else row['stop'] if f==b else row['start']+(row['stop']-row['start'])*(f-a)/(b-a)
    w,s=(cfg['controlWidth'],cfg['controlStrata']) if mask else (cfg['width'],cfg['strata'])
    program=cache/('motion' if 'moving' in cfg else 'lens')
    if 'moving' in cfg:need(sha(program)==cfg['moving'],'renderer changed during shoot')
    sp.run([program,str(sid),str(w),str(s),dest,str(max(0,mask)),'1' if u==1 else '0',str(u)],
           check=True,cwd=cache/str(sid),stderr=sp.DEVNULL)

def film(cache,cfg,row,a,b,frames,path,raw=None):
    with tempfile.TemporaryDirectory() as tmp:
        im=Path(tmp)/'frame.ppm'
        with sp.Popen(['ffmpeg','-v','error','-n','-f','image2pipe','-framerate','24',
                '-vcodec','ppm','-i','-','-c:v','libx264','-crf','15','-pix_fmt','yuv420p',
                '-movflags','+faststart',path],stdin=sp.PIPE) as proc:
            for f in frames:
                if raw is not None:im=raw/(str(f)+'.ppm')
                render(cache,cfg,row,a,b,f,im)
                if raw is not None:print('rendered',f,flush=True)
                proc.stdin.write(im.read_bytes())
            proc.stdin.close()
            need(proc.wait()==0,'encode failed')

def evidence(row,a,b):
    files=[str(f)+'.ppm' for f in samples(a,b,row['peak'])]
    flags=[-1,1,2,4,8,16,32]+([128] if row['set']=='rain' or row.get('weather') else [])
    return files+['control'+str(m)+'.ppm' for m in flags]+['pilot.mp4'],flags

def pilot(cache,cfg,row,a,b,folder,key):
    folder.mkdir(parents=True,exist_ok=False)
    risk=row['peak']
    files,masks=evidence(row,a,b)
    frames=window(a,b,risk)
    raw=folder if 'moving' in cfg else None
    for f in samples(a,b,risk):
        if raw is None or f not in frames:render(cache,cfg,row,a,b,f,folder/(str(f)+'.ppm'))
    for m in masks:render(cache,cfg,row,a,b,risk,folder/('control'+str(m)+'.ppm'),m)
    film(cache,cfg,row,a,b,frames,folder/'pilot.mp4',raw)
    doc={'key':key,'shot':row['id'],'files':{f:sha(folder/f) for f in files}}
    (folder/'record.json').write_text(json.dumps(doc,indent=2)+'\n')

def video(path,n,w):
    info=json.loads(sp.check_output(['ffprobe','-v','error','-count_frames','-select_streams','v:0',
        '-show_entries','stream=width,height,nb_read_frames,avg_frame_rate','-of','json',path]))['streams'][0]
    need((info['width'],info['height'],int(info['nb_read_frames']),info['avg_frame_rate'])==
        (w,w//2,n,'24/1'),'pilot quality drift')

def validate(folder,row,a,b,key,cfg):
    p=folder/'record.json'
    doc=read(p)
    need(doc['key']==key and doc['shot']==row['id'],'wrong trial')
    names,masks=evidence(row,a,b)
    need(set(doc['files'])==set(names),'incomplete shot proof')
    for name in names:
        file=folder/name
        need(not file.is_symlink() and sha(file)==doc['files'][name],'changed trial '+name)
        if name.endswith('.ppm'):
            w=cfg['controlWidth'] if name.startswith('control') else cfg['width']
            with Image.open(file) as im:need(im.size==(w,w//2),'resolution drop')
    for m in masks[1:]:
        need(doc['files']['control'+str(m)+'.ppm']!=doc['files']['control-1.ppm'],'zero response '+str(m))
    video(folder/'pilot.mp4',len(window(a,b,row['peak'])),cfg['width'])
    r=read(folder/'review.json')
    need(r['record']==sha(p) and r['speed']==1 and type(r['speed'])!=bool,'wrong review or speed')
    explicit(r,(*CRITERIA,'movement','continuity'))
    return sha(p)

def clearance(root,rows,data,key,cfg):
    need({str(i) for i in range(len(rows))}=={p.name for p in root.iterdir() if p.is_dir() and p.name!='edit'},'shot coverage mismatch')
    records=[validate(root/str(i),r,*data['cuts'][i],key,cfg) for i,r in enumerate(rows)]
    need(len(set(records))==len(rows),'duplicate evidence')
    rough=read(root/'edit/rough.json')
    edl=read(root/'edl.json')
    need(rough['edl']==sha(root/'edl.json') and edl['shots'],'unrelated rough cut')
    used=set()
    total=0
    for clip in edl['shots']:
        ident=clip['file'].split('/')[0]
        need(ident in {str(i) for i in range(len(rows))} and clip['file']==ident+'/pilot.mp4',
             'unknown pilot')
        a,b=data['cuts'][int(ident)]
        need(edl['sources'][clip['file']]==sha(root/clip['file']) and
             0<=clip['in']<clip['out']<=len(window(a,b,rows[int(ident)]['peak'])),'pilot mismatch')
        need(clip['cue'].strip() and type(clip['in'])==type(clip['out'])==int,'invalid cut')
        for f in range(clip['in'],clip['out']): used.add((ident,f))
        total+=clip['out']-clip['in']
    import dispatch
    dispatch.risk(rows,data["cuts"],used,window)
    need(total==rough['frames'] and edl['shots']==[
        {k:v for k,v in row.items() if k not in ('sound','first')} for row in rough['shots']],'edit mismatch')

    need(rough['key']==key and rough['records']==records and rough['speed']==1
        and type(rough['speed'])!=bool and rough['fps']==24 and rough['observations'].strip()
        and rough['video']==sha(root/'edit/rough.mp4'),'rough cut unreviewed')
    video(root/'edit/rough.mp4',rough['frames'],960)
    need(len(used)>=min(sum(min(b-a+1,72) for a,b in data['cuts']),15*24) and rough['reviewer'].strip(),'short or unsigned rough')

def audit_release(film):
    # V9.5.1 invokes this before a new project reaches the historical release gates.
    path=film/'profile.json'
    data=read(path)
    study=(film/data['study']).resolve()
    cfg,rec,proof=check_source(study)
    inspection=screen.ready(study,cfg,rec,proof,CRITERIA)
    sp.run([sys.executable,CHECK,study,'art'],check=True)
    approval=study/'review/approval.json'
    for name in cfg['sets']:explicit(read(approval)['sets'][name],CRITERIA)
    need(data['proof']==proof,'study changed')
    key=digest([sha(Path(__file__)),sha(approval),sha(path),proof,inspection])
    rows=shotlist(data,cfg)
    key,cfg=bind_motion(study,path,data,cfg,key)
    clearance(film/'trials',rows,data,key,cfg)
    receipt=read(film/'takes/batch.json')
    need(receipt['key']==key and receipt['plan']==sha(path),'stale batch')
    for i,(a,b) in enumerate(data['cuts']):
        path=film/'takes'/f'{i}.mp4'
        need(sha(path)==receipt['shots'][str(i)],'changed take')
        video(path,b-a+1,cfg['width'])

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('command',choices=['stills','screen','submit','pilot','check','batch','audit-release'])
    ap.add_argument('study',type=Path)
    for opt in ('plan','cache','trials','output'):ap.add_argument('--'+opt,type=Path)
    ap.add_argument('--shot',type=int)
    args=ap.parse_args()
    if args.study.resolve() in ((ROOT/'lab/leap').resolve(), (ROOT/'lab/ascentfilm').resolve(), (ROOT/'lab/wake').resolve()):
        need(args.command in ('screen','pilot','check') and args.cache,'leap: one technical pilot only')
        cache=args.cache.resolve()
        driver='check.py' if args.command=='check' else 'pilot.py'
        command=[sys.executable,'-B',str(args.study.resolve()/driver),str(cache/'ref'),str(cache/'replay')]
        if args.command!='screen':
            need(args.trials and args.shot==0,'leap: --trials and --shot 0 required')
            command.append(str(args.trials.resolve()))
        if args.command=='check':
            need(args.output,'leap: --output required')
            command.extend([str(cache/'score.wav'),str(args.output.resolve())])
        sp.run(command,check=True)
        return
    # One scoped pilot. No flight batch or release.
    if args.study.resolve() in [(ROOT/'lab/heaven'/n).resolve() for n in ('flight','rush','crown')]+[(ROOT/'lab/ascend').resolve(),(ROOT/'lab/beyond').resolve()]:
        if args.command in ('pilot','check'):
            need(args.study.resolve().name in ('flight','crown'),'unapproved study: stills only')
            need(args.cache and args.trials and args.shot==0,'flight pilot requires --cache --trials --shot 0')
            driver='pilot.py' if args.command=='pilot' else 'audit_trial.py'
            sp.run([sys.executable,'-B',str(args.study.resolve()/driver),
                    str(args.cache.resolve()),str(args.trials.resolve())],check=True)
            return
        need(args.command in ('screen','submit') and args.cache,'flight stills require --cache')
        sp.run([sys.executable,'-B',str(args.study.resolve()/'inspect_pass.py'),args.command,
                str(args.cache.resolve()),*([str(args.output.resolve())] if args.output else [])],check=True)
        return
    if args.command in ('screen','submit') and (args.study/'proof.json').exists() and not (args.study/'profile.json').exists():
        import sky_screen
        import veto_sky
        veto_sky.enforce(args.study,args.command)
        return sky_screen.run(args.study,args.command,args.output)
    if args.command=='audit-release':
        audit_release(args.study)
        return
    if args.command=='stills':
        print('PASS technical only',check_source(args.study)[2])
        return
    if args.command in ('screen','submit'):
        cfg,rec,proof=check_source(args.study)
        if args.command=='screen':
            screen.assess(args.study,cfg,rec,proof)
            print('No automatic veto. Internal visual review still required.')
        else:
            need(args.output,'need --output')
            screen.package(args.study,args.output,cfg,rec,proof,CRITERIA)
            print('Local stills for review only. No upload or motion approval.')
        return
    need(args.cache and args.plan and args.trials,'need --cache --plan --trials')
    cache=args.cache.resolve()
    data,rows,key,cfg=plan(args.study,args.plan,cache)
    print('batch key',key)
    if args.command in ('pilot','batch'):
        import release_gate
        from dispatch import route
        project=args.plan.resolve().parent
        need(args.plan.name=='profile.json' and route(project)=='audit-release','registered profile required')
        release_gate.verify(project,None,'audit-release',dict(data,height=data['width']//2),
                            'stills' if args.command=='pilot' else 'rough')
    if args.command=='pilot':
        i=args.shot
        need(i is not None and 0<=i<len(rows),'select one shot')
        pilot(cache,cfg,rows[i],*data['cuts'][i],args.trials/str(i),key)
        return
    clearance(args.trials,rows,data,key,cfg)
    if args.command=='batch':
        need(args.output,'need --output')
        args.output.mkdir(exist_ok=False,parents=True)
        for i,(a,b) in enumerate(data['cuts']):
            film(cache,cfg,rows[i],a,b,range(a,b+1),args.output/f'{i}.mp4')
        receipt=dict(key=key,plan=sha(args.plan),shots={str(i):sha(args.output/f'{i}.mp4') for i in range(len(rows))})
        (args.output/'batch.json').write_text(json.dumps(receipt,indent=2)+'\n')
    print('PASS production preflight only')

if __name__=='__main__':
    try:main()
    except (ValueError,KeyError,TypeError,OSError,IndexError,AttributeError,sp.CalledProcessError) as e:
        sys.exit('HOLD '+str(e))

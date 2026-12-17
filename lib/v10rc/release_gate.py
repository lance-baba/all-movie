"""V10 release protocol. Only trusted, isolated reviewers hold signing keys.
Untrusted project code and workflow inputs cannot select the trust store."""
import hashlib, json, math, re, subprocess as sp
from fractions import Fraction
from pathlib import Path
from dispatch import need, ROOT

TRUST = Path('/etc/all-movie/v10-reviewers')
STAGES = {
    'stills': ('calibration','form','capture','replay','screen','submit','protected_regions','visual_refs'),
    'rough': ('rough_audio','rough_muted','pilot','risk_review','sampling'),
    'release': ('batch','motion','actions','playback','art','audio','package')
}

def sha(path):
    with path.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()

def file(root, name):
    p=root/name
    need(p.is_file() and p.resolve()==root.resolve()/name and p.stat().st_size>0,'missing/unsafe '+name)
    return p

def read(p):
    return json.loads(p.read_text(),parse_constant=lambda x: (_ for _ in ()).throw(ValueError(x)))

def signed(stage, data, sig):
    need(TRUST.is_file() and TRUST.resolve()==TRUST and TRUST.stat().st_mode & 0o022==0,
         'external review trust unavailable')
    # No shell, signing command, fallback identity or project-provided key.
    sp.run(['/usr/bin/ssh-keygen','-Y','verify','-f',str(TRUST),'-I','v10-'+stage,
            '-n','all-movie-v10-'+stage,'-s',str(sig)],input=data,check=True,stdout=sp.DEVNULL)

def technical(src, cfg, sound=True):
    need(src.is_file() and not src.is_symlink() and src.suffix=='.mp4','regular MP4 required')
    info=json.loads(sp.check_output(['ffprobe','-v','error','-count_frames','-show_streams',
                                    '-show_format','-of','json',str(src.resolve())]))
    streams=info['streams']
    v,=[s for s in streams if s['codec_type']=='video']
    need(len(streams)==1+int(sound),'unexpected streams')
    fps,n=cfg['fps'],cfg['frames']
    need((v['width'],v['height'])==(cfg['width'],cfg['height']) and
         Fraction(v['avg_frame_rate'])==Fraction(v['r_frame_rate'])==fps and
         int(v['nb_read_frames'])==n and abs(float(v['duration'])-n/fps)<1/fps,'video spec')
    if sound:
        a,=[s for s in streams if s['codec_type']=='audio']
        need(abs(float(a['duration'])-n/fps)<.08,'audio drift')
    pts=sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_entries',
                         'frame=pts_time','-of','json',str(src.resolve())])
    rows=json.loads(pts)['frames']
    need(len(rows)==n and all(abs(float(row['pts_time'])-i/fps)<.0001 for i,row in enumerate(rows)),'frame clock')
    sp.run(['ffmpeg','-nostdin','-xerror','-v','error','-i',str(src.resolve()),'-map','0','-f','null','-'],check=True)

def sampling(plan, log):
    risks=plan['risks']
    need(risks and risks==sorted(set(risks)) and all(type(x)==int and 0<=x<plan['frames'] for x in risks),'risk frames')
    for name,tiers in [('preview',[1,4]),('production',[4,9,16,25,36,49])]:
        limit=plan['limits'][name]
        need(math.isfinite(limit) and limit>0,'invalid approved limit')
        runs=log[name]
        need(0<len(runs)<=len(tiers),'sampling evidence')
        for i,row in enumerate(runs):
            need(row['spp']==tiers[i] and set(row['errors'])==set(map(str,risks)),'tier or risk coverage')
            errors=list(row['errors'].values())
            need(all(type(e) in (int,float) and math.isfinite(e) and e>=0 for e in errors),'invalid sample error')
            need((max(errors)<=limit)==(i==len(runs)-1),'incorrect sampling decision')
    need(log['production'][-1]['spp']==plan['spp'],'wrong production tier')

def video_hash(p):
    return sp.check_output(['ffmpeg','-v','error','-xerror','-i',p,'-map','0:v:0','-c','copy','-f','hash','-'])

def visual_refs(root, rows, risks):
    """Reviewer signs the reference comparison, not a count of attachments."""
    from PIL import Image
    need(isinstance(rows,list) and rows,'visual comparison absent')
    covered=set()
    for row in rows:
        need(isinstance(row,dict) and row.get('decision')=='approve','visual reject')
        for key in ('subject','structure','material','difference'):
            need(isinstance(row.get(key),str) and row[key].strip(),'missing '+key)
        refs=row.get('sources')
        need(isinstance(refs,list) and len(refs)>=2 and
             all(isinstance(u,str) and re.fullmatch(r'https://[^/ ]+/[^ ]+',u) for u in refs)
             and len(set(refs))==len(refs),'reference sources')
        frames=row.get('frames')
        need(isinstance(frames,list) and frames and all(type(i)==int and i in risks for i in frames),'reference frames')
        covered.update(frames)
        digest=row.get('board')
        need(isinstance(digest,str) and re.fullmatch('[a-f0-9]{64}',digest),'board digest')
        board=file(root,digest+'.png')
        need(sha(board)==digest,'changed visual board')
        with Image.open(board) as image:
            need(image.format=='PNG' and min(image.size)>=320,'visual board format')
            image.verify()
    need(covered==set(risks),'visual coverage')

def verify(film,src,kind,cfg,until='release'):
    need(until in STAGES,'unknown stage')
    film=film.resolve()
    need(film.is_relative_to(ROOT) and not (film/'acceptance').is_symlink(),'project outside repository')
    root=film/'acceptance'
    plan=read(file(root,'plan.json'))
    need(plan['scope']=='production' and plan['project']==film.relative_to(ROOT).as_posix()
         and plan['adapter']==kind and plan['profile']==sha(file(film,'profile.json')),'wrong scope/project')
    need(all(type(plan[k])==int and plan[k]==cfg[k] for k in ('width','height','fps','frames')),'plan drift')
    need(plan['fps'] in (24,30,48,60) and plan['frames']>0 and plan['width']>=1280,'quality floor')
    if kind=='audit-release':
        need(plan['spp']==cfg['strata']**2 and
             all(shot['peak'] in plan['risks'] for shot in cfg['shots']),'archive sampling/risk mismatch')
    else:
        need(plan['scopeHash']==sha(file(film,'scope.json')),'scope drift')
    commit=sp.check_output(['git','-C',ROOT,'rev-parse','HEAD'],text=True).strip()
    need(commit==plan['source'],'source revision drift')
    sp.run(['git','-C',ROOT,'diff','--quiet','HEAD','--'],check=True)
    need(not sp.check_output(['git','-C',ROOT,'ls-files','--others','--exclude-standard','-z','--','.',':(exclude)'+plan['project']+'/acceptance/**']),'untracked project files')
    previous=sha(root/'plan.json')
    used=set()
    evidence={}
    for stage,fields in STAGES.items():
        p=file(root,stage+'.json')
        raw=p.read_bytes()
        obj=json.loads(raw)
        need(obj['stage']==stage and obj['previous']==previous and obj['decision']=='approve'
             and set(obj['files'])==set(fields),'stage order or incomplete '+stage)
        signed(stage,raw,file(root,stage+'.json.sig'))
        for field in fields:
            suffix='.mp4' if field in ('rough_audio','rough_muted','pilot') else '.json'
            f=file(root,field+suffix)
            h=sha(f)
            need(obj['files'][field]==h and h not in used,'changed/repeated '+field)
            used.add(h)
            if suffix=='.json':
                item=read(f)
                need(item['stage']==field and item['plan']==sha(root/'plan.json') and
                     item['passed'] is True and item['records'],'invalid '+field)
                if field=='visual_refs':
                    visual_refs(root,item['records'],plan['risks'])
                evidence[field]=item
        if stage=='rough':
            rough=plan['rough']
            need(rough['fps']==12 and rough['frames']==math.ceil(plan['frames']*12/plan['fps']),'rough coverage')
            for name,audio in [('rough_audio',True),('rough_muted',False)]:
                technical(file(root,name+'.mp4'),rough,audio)
            need(video_hash(root/'rough_audio.mp4')==video_hash(root/'rough_muted.mp4'),'different rough cuts')
            need(plan['pilot']['fps']==plan['fps'] and plan['pilot']['frames']>0,'pilot clock')
            technical(file(root,'pilot.mp4'),plan['pilot'])
            sampling(plan,evidence['sampling']['records'])
            need(evidence['risk_review']['records']==plan['risks'],'rough omits risks')
        if stage=='release':
            need(obj['name']==src.name and obj['movie']==sha(src) and obj['movie']==evidence['batch']['movie'],'master substitution')
            for k in ('playback','art','audio','package','motion'):
                need(evidence[k]['movie']==obj['movie'],'wrong movie '+k)
            need(evidence['playback']['speed']==1 and evidence['playback']['frames']==plan['frames'],'playback')
            need(evidence['batch']['spp']==plan['spp'],'batch sampling')
            need(evidence['motion']['frames']==plan['frames'],'motion coverage')
        previous=hashlib.sha256(raw).hexdigest()
        if stage==until:return obj['movie'] if stage=='release' else previous

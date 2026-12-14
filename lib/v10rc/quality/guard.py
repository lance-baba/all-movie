"""Asset pins, independent form evidence, and repeat checks at the normal entry points."""
from pathlib import Path
import json
import re
import hashlib
from PIL import Image
import numpy as np
from .shapes import measure, validate, digest, need

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
CARRIAGE = '64e51326a28cedf1d3129f6a4c1e31bb6aaf55a420e1e465072be9b19cb25686'
VIEWS = ('hero','side','phone','on','reflection','surface','bounce','occlusion','lamps','air','rain')

def sha(file):
    with file.open('rb') as f:
        return hashlib.file_digest(f,'sha256').hexdigest()

def read(file):
    return json.loads(file.read_text())

def fingerprint(data):
    return digest(json.dumps(data,sort_keys=True,allow_nan=False).encode())

def check_sheet(path, observed):
    with Image.open(path) as im:
        need(im.mode=='L' and im.size==(1152,240) and digest(im.tobytes())==observed['mask'],
             'changed shape sheet '+path.name)

def inputs():
    files=['guard.py','shapes.py','capture.py','replay.py','assets.json','crew.h','fabric.h']
    return {f:sha(HERE/f) for f in files}

def library():
    """An edit in ANY protected source, pose, camera, control or reference invalidates the receipt."""
    assets=read(HERE/'assets.json')
    result=read(HERE/'checked.json')
    need(result['inputs']==inputs(),'changed control code or assets, replay required')
    need(set(result['objects'])==set(assets),'incomplete replay')
    checked=set()
    for key,item in assets.items():
        base=ROOT/item['study']
        r=base/'review'
        if base not in checked:
            for rel,h in read(base/'lock.json')['files'].items():
                need(sha(base/rel)==h,'protected source drift '+rel)
            for rel,h in read(r/'proof.json').items():
                need(sha(base/rel)==h,'protected study drift '+rel)
            checked.add(base)
        need(sha(r/'proof.json')==item['proof'],'different reference batch '+key)
        capture=read(r/'render.json')['sets'][item['scene']]
        check=result['objects'][key]
        need(check['geometry']==item['observed']['geometry'] and check['mesh']==capture['mesh.bin'],
             'different geometry '+key)
        need(check['on']==capture['on'] and check['side']==capture['side'],'different views '+key)
        if item['role']=='rejected':
            need(check['result']=='rejected','lost rejection '+key)
            continue
        need(item['role']=='reference' and check['result']=='retained','unverified reference '+key)
        validate(item['observed'],item['spec'])
        check_sheet(HERE/(key+'.png'),item['observed'])
        for view in set(VIEWS)-{'phone'}:
            expected=item.get('isolated',{}).get(view,capture[view])
            need(check[view]==expected,'protected control drift '+key+'/'+view)
        if item['scene']=='haiyan':
            need(check['hero']==capture['hero'],'ship pixels changed')
        else:
            need(check['hero']==item['isolated']['hero'] and check['delta']['max']<=1
                 and check['delta']['changed_channels']<=1,'crew drift '+key)
            need(check['shared_mae']>2 and check['split_mae']<.5,'fabric coupling '+key)
    return assets,sha(HERE/'checked.json')

def inventory(cfg, proof, assets):
    # The only retrofitted study was locked before subjects were declared.
    boat=assets['haiyan-v2']
    if proof==boat['proof']:
        return {'haiyan':{'ship':dict(boat['spec'],reference='haiyan-v2',mode='fixed')}}
    subjects=cfg.get('subjects')
    need(isinstance(subjects,dict) and set(subjects)==set(cfg['sets']), 'inventory for every set')
    for name,items in subjects.items():
        need(isinstance(items,dict) and items,'missing subjects '+name)
        intervals=[]
        for key,spec in items.items():
            need(re.fullmatch('[a-zA-Z0-9_-]+',key), 'unsafe subject id')
            i,j=spec['faces']
            need(type(i) is type(j) is int and 0<=i<j and
                 all(j<=a or i>=b for a,b in intervals),'overlapping or invalid ranges')
            intervals.append((i,j))
            mode=spec['mode']
            if mode=='new':
                need(not spec.get('reference'),'ambiguous new subject')
                continue
            ref=assets[spec['reference']]
            need(mode in ('fixed','adapt') and ref['role']=='reference','invalid reuse')
            need(spec['kind']==ref['spec']['kind'],'wrong reference kind')
    return subjects

def machine(study,cfg,rec,proof):
    assets,receipt=library()
    if proof==CARRIAGE and set(cfg['sets'])=={'harbor','court'}:
        # Preserve the already-signed two-layout study and its own coach audit.
        return [receipt,proof]
    subjects=inventory(cfg,proof,assets)
    root=study/'review/objects'
    report=read(root/'measured.json')
    need(report['inventory']==fingerprint(subjects),'different inventory')
    need(report['checker']==sha(HERE/'shapes.py'),'stale shape algorithm')
    need(set(report['sets'])==set(subjects),'incomplete inspection')
    for name,items in subjects.items():
        row=report['sets'][name]
        current=rec['sets'][name]
        need(row['mesh']==current['mesh.bin'],'stale shape '+name)
        need(set(row['objects'])==set(items),'missing subject '+name)
        for key,spec in items.items():
            data=row['objects'][key]
            check_sheet(root/name/(key+'.png'),data)
            validate(data,spec)
            for ref in assets.values():
                if ref['role']=='rejected':
                    need(data['geometry']!=ref['observed']['geometry'],'rejected asset geometry')
            if spec['mode']=='new':
                continue
            ref=assets[spec['reference']]
            origin=ROOT/ref['study']/'review'
            baseline=read(origin/'render.json')['sets'][ref['scene']]
            if spec['mode']=='fixed':
                need(data==ref['observed'],'protected shape drift '+key)
                for view in VIEWS:
                    if view=='phone':
                        need(sha(study/'review'/(name+'-phone.webp'))==
                             sha(origin/(ref['scene']+'-phone.webp')),'protected phone drift')
                    else:
                        allowed={baseline[view]}
                        if view in ref.get('isolated',{}):
                            allowed.add(ref['isolated'][view])
                        need(current[view] in allowed,'protected view drift '+key+'/'+view)
            else:
                # Same asset, new shot. A resize outside the original range requires
                # a new asset, not a silent relaxation in the scene file.
                validate(data,ref['spec'])
    rerun=read(root/'recheck.json')
    need(rerun==dict(proof=proof,controls=receipt,measurements=sha(root/'measured.json')),
         'repeat all controls on this batch')
    return [receipt,sha(root/'measured.json'),sha(root/'recheck.json')]

def editorial(study,cfg,proof,machine_key):
    if proof==CARRIAGE and set(cfg['sets'])=={'harbor','court'}:
        return machine_key
    subjects=inventory(cfg,proof,read(HERE/'assets.json'))
    path=study/'review/objects/inspection.json'
    log=read(path)
    need(log['proof']==proof and log['controls']==machine_key,'stale object inspection')
    need(isinstance(log['reviewer'],str) and log['reviewer'].strip(),'missing reviewer')
    need(set(log['sets'])==set(subjects),'missing comparison')
    for name,items in subjects.items():
        notes=log['sets'][name]
        need(set(notes)==set(items),'incomplete object review')
        for key in items:
            row=notes[key]
            need(row['decision']=='retain' and row['blockers']==[], 'withheld object '+key)
            fields=('silhouette','proportion','function','comparison','collateral')
            values=[row[k].strip() for k in fields]
            need(all(values) and len(set(values))==len(fields),'missing or copied observations')
    return [*machine_key,sha(path)]

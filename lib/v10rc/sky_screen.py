"""Local technical and internal review only. Recheck every view on submission."""
import json
from pathlib import Path
import numpy as np
from PIL import Image
import sky
from sky import need,read,digest

FIELDS=('geometry','material','lighting','scale','continuity','phone','model_look_absent')
def sample(folder,i,name):
    with Image.open(folder/f'{i}-{name}.png') as im:
        return np.asarray(im.resize((320,180),Image.Resampling.LANCZOS),dtype='f')
def assess(folder):
    key=sky.check(folder)
    need(read(folder/'replay.json')=={'key':key},'mandatory clean replay missing or stale')
    metrics={}
    for i,t,title,risk in sky.plan():
        ref=sample(folder,i,'on')
        score=lambda n:round(float(np.abs(ref-sample(folder,i,n)).mean()),4)
        m=dict(air=score('clear'),parallax=score('side'),resolution=score('hero'),
               clip=round(float((ref.min(axis=2)>251).mean()),4),sigma=round(float(ref.mean(axis=2).std()),4))
        need(m['air']>.5 and m['parallax']>1 and m['resolution']<15
             and m['clip']<.1 and m['sigma']>10,'no response, clipping or resolution drift '+title+str(m))
        metrics[str(i)]=m
    return {'batch':key,'metrics':metrics,'policy':sky.sha(Path(__file__))}
def decision(review,screen):
    need(review.get('screen')==digest(screen),'wrong review batch')
    need(set(review['scenes'])==set(screen['metrics']),'missing scene review')
    for i,r in review['scenes'].items():
        need(type(r['reviewer']) is str and r['reviewer'].strip(),'no reviewer')
        for field in FIELDS:
            item=r[field]
            need(item['passed'] is True and type(item['note']) is str and item['note'].strip(),
                 'scene '+i+' veto or pending '+field)
def run(folder,cmd,out):
    screen=assess(folder)
    if cmd=='screen':
        (folder/'screen.json').write_text(json.dumps(screen,indent=2))
        template={'screen':digest(screen),'scenes':{i:{'reviewer':'',**{f:{'passed':False,'note':''} for f in FIELDS}} for i in screen['metrics']}}
        (folder/'blank-review.json').write_text(json.dumps(template,indent=2))
        print('TECHNICAL ONLY. No art approval.',screen)
        return
    need(cmd=='submit' and out and not out.exists(),'fresh local stills directory required')
    need(read(folder/'screen.json')==screen,'screen changed')
    decision(read(folder/'review.json'),screen)
    out.mkdir(parents=True)
    for i in screen['metrics']:
        for view in ('hero','side','phone'):
            name=f'{i}-{view}.png'
            with Image.open(folder/name) as im:
                Image.frombytes('RGB',im.size,im.tobytes()).save(out/name)
    print('Local review only. No motion or release.')

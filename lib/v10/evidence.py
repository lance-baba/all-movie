"""Replay decisions from the pinned reports. Does not sign a production release."""
from shoot import *

def archived(name,track):
    review_dir=HERE/'review'
    report=review_dir/(name+'-report.json')
    receipt=read(review_dir/(name+'-receipt.json'))
    doc=read(report)
    profile='alternate.json' if name=='alternate' else 'trial.json'
    verify(HERE/profile,track,None,doc)
    calibration(doc['plan'],receipt)
    need(receipt['report']==sha(report) and receipt['status']=='technical trial only','wrong receipt')
    for k in ('movie','rgb'):
        need(len(receipt[k])==64 and int(receipt[k],16)>0,'missing digest')
    return doc,receipt

def verify_archive():
    pre,p=archived('preview','preview')
    fresh,f=archived('independent','preview')
    pro,q=archived('production','production')
    alt,_=archived('alternate','preview')
    need(alt['plan']['frames']==36 and len(alt['shots'])==3,'alternate plan')
    for a,b in zip(pre['plan']['shots'],alt['plan']['shots']):
        need(a['camera']!=b['camera'] and a['scene']==b['scene'],'alternate camera')
    need(pre['plan']==fresh['plan'] and p['report']!=f['report'],'missing separate build')
    need((p['movie'],p['rgb'])==(f['movie'],f['rgb']),'calibration changed')
    need(pre['plan']['frames']==54 and pro['plan']['frames']==108,'coverage')
    for a,b in zip(pre['shots'],fresh['shots']):
        need(a['movie']==b['movie'] and a['pairs']==b['pairs'],'independent run drift')
    for a,b in zip(pre['plan']['shots'],pro['plan']['shots']):
        need(all(a[k]==b[k] for k in ('scene','camera','clock','origin','span')),'camera drift')
        need(a['frames']*2==b['frames'],'clock drift')
    browser=read(HERE/'review/mobile.json')
    need(browser['canvas_last']==107 and browser['midcut_switch'],'mobile fallback')
    for key,w,n in [('low',640,54),('high',960,108)]:
        need(browser[key][:4]==[4.5,w,w//2,n] and browser[key][-1] is None,'mobile timing')
    check=read(HERE/'review/screening.json')
    need(check['production']==q['movie'] and check['preview']==p['movie'],'screening drift')
    need(check['status']=='technical trial only','unexpected release')
    for row,s in zip(pro['plan']['shots'],pro['shots']):
        a=s['attempts'][-1]
        print(row['scene'],s['file'],len(a['probes']),'probes')
    print('PASS pinned reports only, 54/54 matching preview, 108 production. Use demo for new rendering.')

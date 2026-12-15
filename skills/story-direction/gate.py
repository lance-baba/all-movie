"""Verify evidence, never infer whether a film is good from a score."""
import hashlib,json,sys,subprocess
from pathlib import Path

def check(ok,problem):
    if not ok:
        raise SystemExit('HOLD · '+problem)
def filled(seq,n):
    return isinstance(seq,list) and len(seq)==n and all(isinstance(s,str) and s.strip() for s in seq)
stage,base,*args=sys.argv[1:]
check(stage in ['plan','review','handoff'],'stage')
read=lambda name:json.loads((Path(base)/name).read_text())
p=read('brief.json')
digest=hashlib.sha256((Path(base)/'brief.json').read_bytes()).hexdigest()
check(2<=len(set(p['motives']))<=3 and filled(p['audience'],3) and filled(p['answers'],7),'brief')
check(filled(p['hooks'],2) and p['choice'].strip(),'opening')
shots=p['shots']
times=[row[0] for row in shots]+[p['duration']]
check(times[0]==0 and all(a<b for a,b in zip(times,times[1:])) and all(filled(row[1:],2) for row in shots),'timeline')
# The hero's first consequential choice and the rule's first payoff are distinct.
keys=('world','person','want','rule')
ctx=p.get('context',{})
for key in keys:
    item=ctx.get(key)
    check(isinstance(item,list) and len(item)==2 and item[0] in times[:-1] and filled(item[1:],1),'context '+key)
for key in ('decision','payoff'):
    check(ctx.get(key) in times[:-1],key+' shot')
check(max(ctx[k][0] for k in keys[:3])<=ctx['decision'],'missing motive before choice')
check(ctx['rule'][0]<ctx['payoff'],'rule shown too late')
check(filled([ctx.get('open'),ctx.get('confusion')],2) and ctx['open']!=ctx['confusion'],'separate suspense from confusion')
print('brief_sha256',digest)
if stage!='plan':
    r=read('review.json')
    check(len(args)==1 and r.get('brief_sha256')==digest,'brief changed or missing video')
    with open(args[0],'rb') as f:
        check(hashlib.file_digest(f,'sha256').hexdigest()==r['sha256'],'stale review')
    v=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-of','json',args[0]]))['streams']
    check(len(v)==1 and v[0]['codec_type']=='video' and abs(float(v[0]['duration'])-times[-1])<.09,'silent duration')
    check(r['independent'] is True and r['method'].strip() and r['retelling'].strip(),'reader')
    check(filled(r['evidence'],7) and r['exit'].strip() and r['revision'].strip(),'review incomplete')
    check(r['understood']==[True]*7,'repair comprehension')
    check(all(x is True for x in r['understood']),'ambiguous assessment')
    for key in keys:
        item=r.get('context',{}).get(key,{})
        check(filled([item.get('quote')],1) and item.get('clear') is True,'context not established: '+key)
    check(filled([r.get('prediction'),r.get('interest')],2),'missing viewer prediction or interest')
    if stage=='handoff':
        check(r.get('viewer_context_clear') is True and r.get('viewer_wants_more') is True,'viewer confusion or attention unresolved')
        check(filled([r.get(k) for k in ['viewer','realtime','attention']],3) and r.get('director') is True,'真人反馈、原速复核、吸引力结论或导演签核缺失')
print(stage,'记录齐备')

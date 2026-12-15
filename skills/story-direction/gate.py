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
check(2<=len(set(p['motives']))<=3 and filled(p['audience'],3) and filled(p['answers'],7),'brief')
check(filled(p['hooks'],2) and p['choice'].strip(),'opening')
shots=p['shots']
times=[row[0] for row in shots]+[p['duration']]
check(times[0]==0 and all(a<b for a,b in zip(times,times[1:])) and all(filled(row[1:],2) for row in shots),'timeline')
if stage!='plan':
    r=read('review.json')
    with open(args[0],'rb') as f:
        check(hashlib.file_digest(f,'sha256').hexdigest()==r['sha256'],'stale review')
    v=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-of','json',args[0]]))['streams']
    check(len(v)==1 and v[0]['codec_type']=='video' and abs(float(v[0]['duration'])-times[-1])<.09,'silent duration')
    check(r['independent'] is True and r['method'].strip() and r['retelling'].strip(),'reader')
    check(filled(r['evidence'],7) and r['exit'].strip() and r['revision'].strip(),'review incomplete')
    check(r['understood']==[True]*7,'repair comprehension')
    if stage=='handoff':
        check(all(str(r.get(k) or '').strip() for k in ['viewer','realtime','attention']) and r.get('director') is True,'真人反馈、原速复核、吸引力结论或导演签核缺失')
print(stage,'记录齐备')

import hashlib,json,subprocess,tempfile,sys
from pathlib import Path
root=Path(__file__).resolve().parent
p=json.loads((root/'examples/portrait/brief.json').read_text())
with tempfile.TemporaryDirectory() as dest:
 d=Path(dest)
 def save(name,obj):
  path=d/name
  path.write_text(json.dumps(obj))
  return hashlib.sha256(path.read_bytes()).hexdigest()
 def run(stage,expected='记录齐备'):
  cmd=[sys.executable,root/'gate.py',stage,d]
  if stage!='plan':cmd.append(d/'A.mp4')
  out=subprocess.run(cmd,capture_output=True,text=True)
  assert expected in out.stdout+out.stderr and (out.returncode==0)==(expected=='记录齐备'),out
  print(stage,expected)
 subprocess.run(['ffmpeg','-v','error','-f','lavfi','-i','color=size=16x16:rate=1:duration=38',d/'A.mp4'],check=True)
 brief=save('brief.json',p)
 run('plan')
 r=dict(brief_sha256=brief,sha256=hashlib.sha256((d/'A.mp4').read_bytes()).hexdigest(),independent=True,
        method='test',retelling='test',exit='test',revision='test',evidence=['test']*7,understood=[True]*7,
        context={k:dict(quote='test',clear=True) for k in ('world','person','want','rule')},prediction='test',interest='test')
 save('review.json',r)
 run('review')
 run('handoff','viewer confusion')
 r.update(viewer_context_clear=True,viewer_wants_more=True,viewer='test',attention='test',realtime='test',director=True)
 save('review.json',r)
 run('handoff')
 r['context']['world']['clear']=False
 save('review.json',r)
 run('review','not established')
 p['choice']='edit'
 save('brief.json',p)
 run('review','brief changed')
 p['context']['rule'][0]=28
 save('brief.json',p)
 run('plan','too late')

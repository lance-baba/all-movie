import subprocess,json,re
from fit import cfg,positions
from pathlib import Path
from PIL import Image
result={}
for name,c in cfg.items():
 traces=[positions(name,j/24) for j in range(144)]
 h=c['object'][1]
 for trace in traces:
  for y,blocked,edge,touch in trace:
   assert y-h/2>=edge-1e-5
  if len(trace)>1:assert trace[0][0]==c['target']
 assert len(traces[-1])==len(c['plans'])
 assert traces[-1][-1][0]-h/2>=1280
 assert any(t and t[-1][-1] for t in traces)
 last=positions(name,c['plans'][-1][1])[-1]
 assert last[0]-h/2==last[2] and last[0]>c['target']
 # negative control: move obstacle outside travel path
 saved=c['fixed'][0];c['fixed'][0]=850
 assert positions(name,c['plans'][0][1])[0][0]==c['target']
 c['fixed'][0]=saved
 if name=="meal":
  plans=c["plans"];c["plans"]=plans[1:]
  assert positions(name,plans[1][1])[0][0]==c["target"]
  c["plans"]=plans
 path=name+'.mp4'
 v,a=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_entries','stream=width,height,duration,nb_frames,codec_name','-of','json',path]))['streams']
 assert (v['width'],v['height'],int(v['nb_frames']))==(720,1280,588)
 assert all(abs(float(s['duration'])-24.5)<.03 for s in (v,a))
 log=subprocess.run(['ffmpeg','-hide_banner','-xerror','-i',path,'-af','ebur128=peak=true','-f','null','-'],stderr=subprocess.PIPE,check=True).stderr.decode().split('Summary:')[-1]
 peak=float(re.search(r'Peak:\s*([-\d.]+)',log)[1])
 assert peak<-1
 result[name]=dict(stream=v,peak=peak,LUFS=float(re.search(r'I:\s*([-\d.]+)',log)[1]),shortfall_px=last[0]-c['target'],poses=len(traces))
 print(result[name],flush=True)
 subprocess.run(['ffmpeg','-v','error','-y','-i',path,'-vf','fps=1,scale=144:256,tile=5x5','-frames:v','1','-q:v','2',name+'-review.jpg'],check=True)
Path('checks.json').write_text(json.dumps(result,indent=2))

# Temporal experiment. Bind the entire dynamic binary, empty bakes, cached
# pilot rays and native raster separately from the original reference lock.
cmd=sys.argv[1]
w=cfg['experiment']['raster']
trials=d/'trials'
limits=dict(raw,width=w)
paths=[d/'run',P('lock.json')]+[d/str(i)/k for i in (2,3) for k in S.BAKE]
trialKey=S.digest([key]+[S.sha(f) for f in paths])
def check():
 S.clearance(trials,shots,cfg,trialKey,limits)
 for i in range(len(shots)):
  m=S.read(trials/str(i)/'record.json')['rays']
  for name,digest in m.items():S.need(S.sha(d/'rays'/str(i)/name)==digest,'changed pilot rays')
 print('PASS experimental check',trialKey)
if cmd in ('check','batch'):check()
if cmd=='rough':
 edl={'sources':{},'shots':[]}
 for i,shot in enumerate(shots):
  source=str(i)+'/pilot.mp4'
  edl['sources'][source]=S.sha(trials/source)
  edl['shots'].append({'file':source,'in':0,'out':72,'cue':shot['risk']})
 write(trials/'edl.json',edl)
 run(sys.executable,'../../lib/v95/movie.py','rough',trials/'edl.json',trials,trials/'edit')
for i in map(int,sys.argv[2:]):
 row=shots[i];a,b=cfg['cuts'][i];risk=row['peak'];wd=d/str(raw['sets'][row['set']])
 window=S.window(a,b,risk)
 path=d/'rays'/str(i)
 path.mkdir(exist_ok=True,parents=True)
 def film(mode,l,h,p=path,n=w,flag=0,spp=1,**kwargs):
  run(d/'run',i,mode,n,a,b,l,h,p,flag,spp,cwd=wd,**kwargs)
 def encode(lo,hi,dest):
  with sp.Popen(['ffmpeg','-v','error','-y','-f','image2pipe','-framerate','24','-vcodec','ppm','-i','-','-c:v','libx264','-threads','3','-preset','veryfast','-crf','13','-pix_fmt','yuv420p','-movflags','+faststart',dest],stdin=sp.PIPE) as proc:
   film('resolve',lo,hi,stdout=proc.stdin)
   proc.stdin.close()
   S.need(proc.wait()==0,'encode')
  S.video(dest,hi-lo+1,w)
 if cmd=='pilot':
  p=trials/str(i);p.mkdir(parents=True,exist_ok=True)
  S.need(not (p/'record.json').exists(),'use fresh pilot folder')
  film('trace',max(a,min(window)-7),min(b,max(window)+7))
  encode(min(window),max(window),p/'pilot.mp4')
  files,masks=S.evidence(row,a,b)
  for f in S.samples(a,b,risk):
   film('trace',max(a,f-7),min(b,f+7))
   with (p/(str(f)+'.ppm')).open('wb') as fp:film('resolve',f,f,stdout=fp)
  for mask in masks+([128] if i<4 else []):
   temp=d/'ctrl'/str(i)/str(mask);temp.mkdir(parents=True,exist_ok=True)
   m=max(0,mask);size=raw['controlWidth']
   film('trace',risk,risk,temp,size,m,2)
   with (p/('control'+str(mask)+'.ppm')).open('wb') as fp:
    film('resolve',risk,risk,temp,size,m,1,stdout=fp)
  hashes={name:S.sha(p/name) for name in files}
  assert all(hashes['control'+str(m)+'.ppm']!=hashes['control-1.ppm'] for m in masks[1:])
  write(p/'record.json',dict(key=trialKey,shot=i,files=hashes,rays={x.name:S.sha(x) for x in sorted(path.glob('*.bin'))},rainOff=S.sha(p/'control128.ppm') if i<4 else None))
  print('pilot',i,'ready',flush=True)
 if cmd=='batch':
  out=d/'takes';out.mkdir(exist_ok=True)
  film('trace',a,b)
  encode(a,b,out/(str(i)+'.mp4'))
  print('take',i,'ready',flush=True)

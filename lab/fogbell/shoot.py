"""Production path. The project gate is required for every imaging command."""
from pathlib import Path
import hashlib,json,os,shutil,subprocess as sp,sys
d=Path(os.environ['D']).resolve()
r=Path.cwd()
site=d/'site'
cfg=json.loads(Path('profile.json').read_text())
study=Path(cfg['study'])
def sha(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def call(*args,**kw):sp.run(list(map(str,args)),check=True,**kw)
def gate():call(sys.executable,'../../skills/cinematic/gate.py','.','plan')
def verify():
 global mesh
 from shared import mesh_inputs
 mesh=mesh_inputs(d)
 rec=json.loads((study/'review/render.json').read_text())
 for k in ['letters','grid.h','tracer.h','diffuse.inc','dolly.inc']:
  if sha(d/k)!=rec['tracer' if k=='tracer.h' else k]:raise ValueError('shader cache '+k)
 for k in ['volume.bin','volume.cfg','direction.bin']:
  if sha(d/'7'/k)!=rec['sets']['headland'][k]:raise ValueError('set changed '+k)
def build():
 from shared import prepare
 prepare(d)
 verify()
 call('g++','-Wno-narrowing','-std=c++17','-O3','-march=native','-ffast-math','-fopenmp','-I'+str(d),'-I.','-I../../lib/cinema','-I../daylight','main.cpp','-l:libembree4.so.4','-o',d/'take')
 summary={f:sha(d/f) for f in ['take','set.inc','letters','grid.h','tracer.h','diffuse.inc','dolly.inc']}
 summary['lock']=sha(r/'lock.json')
 (d/'build.json').write_text(json.dumps(summary,indent=2)+'\n')
def encode(i,a,b,w,name,bits=0):
 lo,hi=cfg['cuts'][i]
 assert lo<=a<=b<=hi and w%8==0
 cmd=[str(d/'take'),*map(str,[cfg['cameras'][i],lo,hi,a,b,w,bits])]
 path=d/(name+'.mp4')
 with sp.Popen(cmd,stdout=sp.PIPE,cwd=d/'7',**mesh) as raw:
  try:
   call('ffmpeg','-nostdin','-hide_banner','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w//2}','-r',24,'-i','-','-vf','scale=out_color_matrix=bt709:out_range=tv,format=yuv420p','-c:v','libx264','-threads',2,'-preset','fast','-crf',14,'-g',24,'-color_trc','bt709','-colorspace','bt709','-color_primaries','bt709','-movflags','+faststart',path,stdin=raw.stdout)
  finally:raw.stdout.close()
  if raw.wait():raise RuntimeError('capture failed '+name)
 assert int(sp.check_output(['ffprobe','-v','error','-show_entries','stream=nb_frames','-of','csv=p=0',path]))==b-a+1
 (d/(name+'.json')).write_text(json.dumps([sha(r/'lock.json'),i,a,b,w,bits,sha(path)])+'\n')
def assemble():
 site.mkdir(exist_ok=True)
 paths=[]
 for i,(a,b) in enumerate(cfg['cuts']):
  p=d/f'shot{i}.mp4'
  if json.loads((d/f'shot{i}.json').read_text())!=[sha(r/'lock.json'),i,a,b,cfg['width'],0,sha(p)]:
   raise ValueError('stale '+p.name)
  paths.append(f"file '{p.name}'\n")
 (d/'timeline.txt').write_text(''.join(paths))
 keys=','.join(str(a/24) for a,b in cfg['cuts'])
 call(sys.executable,'sound.py')
 call('ffmpeg','-nostdin','-hide_banner','-loglevel','error','-y','-f','concat','-safe','0','-i',d/'timeline.txt','-i',d/'sound.wav','-map','0:v:0','-map','1:a:0','-c:a','aac','-b:a','160k','-force_key_frames',keys,'-c:v','libx264','-threads',3,'-preset','medium','-crf',17.5,'-profile:v','high','-level:v','3.1','-pix_fmt','yuv420p','-maxrate','5100k','-bufsize','7500k','-g',24,'-keyint_min',8,'-tag:v','avc1','-color_trc','bt709','-colorspace','bt709','-color_primaries','bt709','-movflags','+faststart',site/'07.mp4')
 call('ffmpeg','-loglevel','error','-y','-ss',4.12,'-i',site/'07.mp4','-frames:v',1,'-q:v',2,site/'poster.jpg')
 shutil.copyfile('index.html',site/'index.html')
 Path('SHA256SUMS').write_text(''.join(f'{sha(site/k)}  {k}\n' for k in ['index.html','07.mp4','poster.jpg']))
def switch(i,at,w=640):
 from PIL import Image
 import numpy as np
 lo,hi=cfg['cuts'][i]
 group={0:'on',1:'reflection',2:'surface',4:'occlusion',8:'bounce',16:'weather',64:'signal',128:'ocean',256:'rain',2048:'history'}
 if 454<=at<=549:group.update({4096:"shafts",65536:"unshadowed"})
 metrics={}
 for flag,key in group.items():
  data=sp.check_output([str(d/'take'),*map(str,[cfg['cameras'][i],lo,hi,at,at,w,flag])],cwd=d/'7',**mesh)
  im=Image.frombytes('RGB',(w,w//2),data)
  p=Path('review')/f'{at:03d}-{key}.webp'
  im.save(p,lossless=True)
  pix=np.asarray(im,dtype='f')
  if not flag:base=pix
  delta=np.abs(base-pix)
  metrics[key]=dict(sha256=sha(p),mean=float(delta.mean()),fraction=float((delta.max(axis=2)>3).mean()))
 Path(f'review/{at:03d}-response.json').write_text(json.dumps(metrics,indent=2)+'\n')
if __name__=='__main__':
 op=sys.argv[1]
 if op=='cache':
  verify()
  print('input cache matches study')
  sys.exit(0)
 gate()
 if op=='assemble':assemble();sys.exit(0)
 if op not in ['pilot','shoot','controls']:raise ValueError('pilot | shoot [cut IDs] | controls | assemble | cache')
 build()
 if op=='pilot':
  for i,a,b in [(6,454,549),(5,332,365),(4,237,283)]:
   encode(i,a,b,768,'pilot'+str(i))
 elif op=='shoot':
  for i in list(map(int,sys.argv[2:])) or range(len(cfg['cuts'])):
   encode(i,*cfg['cuts'][i],cfg['width'],'shot'+str(i))
 elif op=='controls':
  for i,at in [(1,99),(6,516),(8,680)]:switch(i,at)

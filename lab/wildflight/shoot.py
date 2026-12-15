from pathlib import Path
import hashlib,sys,json,subprocess as sp,os,shutil,time
here=Path(__file__).resolve().parent
os.chdir(here)
root=here.parents[1]
lib=root/'lib/cinema'
D=Path(os.environ['D']).resolve()
sets=dict(alps=2,dunes=3,reef=4)
def run(*args,wd=here):
 sp.run(list(map(str,args)),cwd=wd,check=True)
def save(p,t):
 Path(p).write_text(json.dumps(t,indent=2,ensure_ascii=False)+'\n')
def sha(p):
 with open(p,'rb') as u:return hashlib.file_digest(u,'sha256').hexdigest()
def load(p):return json.loads(Path(p).read_text())
def prep():
 D.mkdir(parents=True,exist_ok=True)
 s=Path('../understory/light.h').read_text()
 (D/'diffuse.inc').write_text(s[s.index('float lum('):s.index('void expose(')])
 run(sys.executable,lib/'build.py')
def geo():
 for k,i in sets.items():
  w=D/str(i);w.mkdir(exist_ok=True);assert not (w/'mesh.bin').exists()
  run(D/'lens',i,wd=w)
  run('node',lib/'bake.mjs',wd=w)
  print('ready',k,flush=True)
def cfg():
 subjects={}
 for k,i in sets.items():
  n=int((D/str(i)/'subject.txt').read_text())
  subjects[k]=dict(flier=dict(mode='new',kind='hiker',faces=[0,n],size_m=[[.45,2.1],[.32,2.15],[.32,2.16]]))
  wh={2:(938,1172),3:(1096,1244),4:(866,1030)}[i]
  end=n+2*wh[0]*wh[1]
  subjects[k]['relief']=dict(mode='new',kind=k,faces=[n,end],size_m={2:[[13000,15200],[1800,4400],[13500,16100]],3:[[2050,2600],[25,115],[2470,2890]],4:[[3980,4700],[310,1200],[4070,4550]]}[i])
  if i==4:
   subjects[k]['groves']=dict(mode='new',kind='canopy',faces=[end,(D/'4/mesh.bin').stat().st_size//120],size_m=[[950,2100],[120,550],[1300,2600]])
 save('profile.json',dict(engine='cinema-08-09',media='stills',sets=sets,width=1600,strata=7,controlWidth=448,controlStrata=3,switches=dict(reflection=1,surface=2,occlusion=4,bounce=8),subjects=subjects))
def lock():
 files=sorted([p for p in here.iterdir() if p.suffix in ['.h','.py','.cpp'] or p.name in ['WORKSHEET.md','profile.json']])
 files+=[root/'lab/understory'/p for p in ('field.h','light.h')]
 files+=[root/'lib/v10'/f for f in ('lock.json','exposure.h','calibration.json')]
 save('lock.json',dict(engine='cinema-08-09',core=sha(lib/'core.json'),files={os.path.relpath(f):sha(f) for f in files}))
 run(sys.executable,root/'skills/cinematic/gate.py',here,'setup')
def test(w=696,s=1):
 for i in map(int,sys.argv[2:] or sets.values()):
  run(D/'lens',i,w,s,f'view{i}.ppm',0,0,wd=D/str(i))
  run('convert',D/str(i)/f'view{i}.ppm','-rotate','90',D/f'view{i}.jpg')

def capture():
 from PIL import Image
 import numpy as np
 run(sys.executable,root/'skills/cinematic/gate.py',here,'setup')
 run(sys.executable,root/'lib/v10rc/quality/form.py',here)
 out=Path('review')
 out.mkdir()
 cfg=load('profile.json')
 audit={k:sha(D/m) for k,m in [('lens','lens'),('tracer','tracer.h'),('letters','letters')]}
 audit['sets']={}
 metrics={}
 for k,i in sets.items():
  w=D/str(i)
  item=audit['sets'][k]={name:sha(w/name) for name in ['mesh.bin','volume.cfg','volume.bin']}
  data=metrics[k]=dict(frames={})
  for name,mask in {'on':0,'side':0,**cfg['switches'],'lamps':32,'air':16,'hero':0}.items():
   ppm=w/(name+'.ppm')
   master=name=='hero'
   print(k,name,flush=True)
   run(D/'lens',i,1600 if master else cfg['controlWidth'],7 if master else cfg['controlStrata'],ppm,mask,int(name=='side'),wd=w)
   item[name]=sha(ppm)
   p=out/(k+'-'+name+'.webp')
   pic=Image.open(ppm)
   pic.save(p,lossless=True,method=4)
   data['frames'][name]=sha(p)
   if master:
    pic.resize((390,195),Image.Resampling.LANCZOS).save(out/(k+'-phone.webp'),lossless=True)
   elif name=='on':ref=np.array(pic,dtype='f')
   elif name!='side':
    diff=abs(ref-np.array(pic,dtype='f'))
    data[name]=[float(diff.mean()),float((diff.max(2)>3).mean())]
    print('delta',data[name],flush=True)
    if not min(data[name])>0:raise ValueError(k+' no response '+name)
  save(out/'render.json',audit);save(out/'metrics.json',metrics)
 files=sorted(out.glob('*.webp'))
 Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+f.name+'\n' for f in files))
 files+=[Path('lock.json'),Path('SHA256SUMS'),out/'render.json',out/'metrics.json']
 save(out/'proof.json',{str(p):sha(p) for p in files})
 run(sys.executable,root/'lib/v10rc/studio.py','stills',here)
 run(sys.executable,root/'lib/v10rc/quality/capture.py',here,D)
if __name__=='__main__':
 {'prep':prep,'mesh':geo,'cfg':cfg,'lock':lock,'test':test,'capture':capture}[sys.argv[1]]()

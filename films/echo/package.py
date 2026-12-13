"""Stage and hash the mobile cut. A draft can preview available takes before QC."""
from build import root,out,build,sha
import json,sys,shutil,re,subprocess
from PIL import Image
def assemble(draft=False):
 build()
 story=json.loads((root/'timeline.json').read_text())
 photos=[x['id'] for x in story]+sorted(set(re.findall(r"'(E\d\d-\d+)'",(root/'player.js').read_text())))
 dst=out/'frames';dst.mkdir(exist_ok=True)
 accepted={}
 missing=[]
 for name in photos:
  n=int(name[1:3])
  camera=story[n-1]
  width=1000 if n in [3,7,10,12,19,20,21,22,23,25,26,27,28,29,33,38] or name=='E01-45' else 960
  if n in (30,31):width=896
  src=out.parent/f'echo-{width}'/(name+'.webp')
  if not src.exists():
   missing.append(name)
   if not draft:continue
   for i in [960,832]:
    src=out.parent/f'echo-{i}'/(name[:3]+'.webp')
    if src.exists():break
  im=Image.open(src)
  assert im.width==2*im.height
  report=json.loads(src.with_suffix('.json').read_text())
  assert report['id']==camera['id'] and camera['start']<=report['at']<camera['end'] and report['stats']['gl']==0
  im.thumbnail((880,440),Image.Resampling.LANCZOS)
  im.save(dst/(name+'.webp'),quality=89,method=5)
  accepted[name]=dict(frame=round(report['at']*24),eye=report['stats']['eye'],sha256=sha(dst/(name+'.webp')))
 if missing and not draft:raise RuntimeError('missing '+str(missing))
 shutil.copyfile(dst/'E03.webp',out/'cover.webp')
 print('frames',len(accepted),'remaining',missing,flush=True)
 if draft:return
 assert set(p.stem for p in dst.iterdir())==set(photos)
 paths=json.loads((root/'paths.json').read_text())
 last=0
 for i,c in enumerate(story):
  assert c['start']==last and c['end']>last and c['id']=='E%02d'%(i+1)
  assert c['scene'] in ['rail','works'] and c['beat']
  assert all(c['start']<=a<b<=c['end'] and len(line)<28 for a,b,line in c['lines'])
  q=paths[c['id']]
  assert q['frames']==(c['end']-last)*24 and q['axis']>.06 and q['grid']>.09 and q['center']>.26
  last=c['end']
 assert last==192 and story[0]['lines'][0][0]<3
 duration=float(subprocess.check_output(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',str(out/'sound.mp3')]))
 assert abs(duration-last)<.08
 rev=root/'review';rev.mkdir(exist_ok=True)
 for name in ['E03','E05','E07-96','E12','E14','E17','E19','E23','E30']:
  shutil.copyfile(dst/(name+'.webp'),rev/(name+'.webp'))
 spec=dict(baseline='2e58aad844f29e89c21f631944a8eb4c6a4c346c',fps=24,duration=last,frames=24*last,audio_container=duration,shots=len(story),captures=accepted,delivery={str(f.relative_to(out)):sha(f) for f in sorted(out.rglob('*')) if f.is_file()})
 (root/'edition.json').write_text(json.dumps(spec,indent=2)+'\n')
 print(len(spec['delivery']),'verified files')
if __name__=='__main__':assemble('--draft' in sys.argv)

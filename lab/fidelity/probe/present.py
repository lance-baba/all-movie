"""Export lossless RGB samples from the matched-size trials. No video in the site."""
from assess import *
web=d/'site'
report={'basis':sha(Path('../patina/review/diagnostics.json')),'sets':{}}
for name,i in json.load(open('profile.json'))['sets'].items():
 prior_dir=p/str(i);wd=d/'motion'/str(i)
 row=report['sets'][name]=json.load(open(d/(name+'.json')))
 row['views']={}
 def export(key,a):
  path=web/(name+'-'+key+'.webp')
  Image.fromarray(a.astype('uint8')).save(path,lossless=True,method=2)
  assert np.array_equal(np.asarray(Image.open(path)),a)
 for key in ('pooled','fine','quiet'):
  export(key,np.asarray(Image.open(wd/key/f'{120*i+30}.ppm')))
 for label,path in [('old',p/'site'/(name+'.mp4')),('quality',wd/'quality.mp4')]:
  assert sha(path)==row[label+'Clip']['hash']
  frames=decoded(path)
  for t in (8,30,52):
   master=(prior_dir/'hero.ppm') if t==30 else (wd/f'ref{t}.ppm')
   ref=np.array(Image.open(master).resize((1280,640),Image.Resampling.LANCZOS),dtype='f')
   frame=frames[t]
   export(label+str(t),frame)
   if label=='old':export('ref'+str(t),ref)
   view=row['views'].setdefault(str(t),{'reference':sha(master)})
   view[label]=compare(ref,frame)
  for t in (0,59):export(label+str(t),frames[t])
  assert abs(row[label+'Clip']['MAE']-row['views']['30'][label]['MAE'])<1e-5
 for key in ('old','quality'):
  row[key+'Average']=float(np.mean([x[key]['MAE'] for x in row['views'].values()]))
 print(name,row['oldAverage'],row['qualityAverage'],flush=True)
Path('review/motion.json').write_text(json.dumps(report,indent=2)+'\n')
evidence={}
for name,row in report['sets'].items():
 def pair(a,b,n):return f'{a:.{n}f} → {b:.{n}f}'
 evidence[name]={'error':pair(row['oldAverage'],row['qualityAverage'],2),
                 'residual':pair(row['oldClip']['residual']['mean'],row['qualityClip']['residual']['mean'],3)}
(web/'results.js').write_text('window.evidence='+json.dumps(evidence,ensure_ascii=False)+'\n')

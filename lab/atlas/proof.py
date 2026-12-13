"""Read the original PNGs and raw linear probes, never the compressed gallery images."""
from pathlib import Path
import hashlib,json
from PIL import Image
import numpy as np
from build import root,out,profile,build

def sha(data):return hashlib.sha256(data).hexdigest()
def require(ok,why):
 if not ok:raise ValueError(why)
def diff(a,b):return float(np.abs(a-b).mean())
def digest(p):return sha(p.read_bytes())
def card(frames,linear):
 # Upper reference and central receiver. The signal is taken before tone mapping.
 c={k:a[80:116,436:524] for k,a in frames.items()}
 u={k:a[220:260,440:520] for k,a in frames.items()}
 for x in [*c.values(),*u.values()]:
  require(((x>8)&(x<247)).all(2).mean()>=.45,'clipped ROI')
 def compare(s):
  a=s['on']-s['off'];b=s['dark']-s['darkOff']
  return [round(float(abs(x).mean()),6) for x in [a,b,a-b,s['on']-s['again'],s['off']-s['darkOff']]]
 control=compare(c);receiver=compare(u)
 require(max(control)<=.6,'control drift')
 require(diff(frames['on'],frames['again'])<=.5,'replay')
 require(receiver[4]<=.5 and receiver[3]<=.5,'baseline drift')
 a=u['on']-u['off'];b=u['dark']-u['darkOff']
 require(min(a.mean(),(a-b).mean())>=3 and b.mean()>=0,'receiver direction or magnitude')
 arrays=np.stack(list(linear.values()))
 require(arrays.shape==(5,3) and np.isfinite(arrays).all() and arrays.min()>=0,'linear range')
 require(max(linear['off'].max(),linear['darkOff'].max(),abs(linear['on']-linear['again']).max())<=.0001,'nonzero disabled or repeat')
 delta=linear['on']-linear['dark']
 require(delta.min()>=-.0001 and delta.max()>=.005,'linear response')
 return dict(control=control,receiver=receiver,probe_delta=delta.tolist())
def verify_one(scene):
 report=json.loads((out/(scene+'.json')).read_text())
 require(report['player']==sha(build(scene).encode()),'stale HTML')
 runs=report['runs'];folder=out/'proof';lst={}
 for k,r in runs.items():
  p=folder/f'{scene}-{k}.png'
  require(r['sha256']==digest(p) and r['stats']['gl']==0,'capture or GL error')
  with Image.open(p) as im:
   require(im.size==(960,480) and im.mode=='RGB' and im.format=='PNG','pixel format')
   lst[k]=np.asarray(im,dtype='float32')
  require(np.isfinite(r['mean']) and r['mean']>5 and r['clip']<.16,'blank or clipping')
 cards={};probes={}
 for k in ['on','off','again','dark','darkOff']:
  row=runs['card-'+k]
  require(row['time']==2.64 and row['opts']==dict(meter=True,dark=k in ['dark','darkOff']) and row['skip']==('gi' if k in ['off','darkOff'] else ''),'unmatched intervention')
  require(row['stats']['pos']==runs['card-on']['stats']['pos'],'moved probe')
  cards[k]=lst['card-'+k];probes[k]=np.array(row['stats']['probe'])
 chart=card(cards,probes)
 for k,why in [('dark','control drift'),('again','control drift')]:
  try:card({**cards,k:np.minimum(255,cards[k]+14)},probes)
  except ValueError as err:require(str(err)==why,'wrong rejection')
  else:raise ValueError('global wash accepted')
 repeat=diff(lst['repeat'],lst['main'])
 movement=diff(lst['main'],lst['next'])
 require(repeat<=.06 and movement>.03,'playback')
 switches={}
 for k in ('aging','props','gi','air','wet','bevel','contact','particles','dof','detail','shadows','grade','reflection','waterMotion','torch'):
  row=runs[k];ref=runs[row['view']]
  require(row['stats']['eye']==ref['stats']['eye'] and row['stats']['focus']==ref['stats']['focus'] and row['time']==ref['time']==2.64,'unmatched camera')
  require(not row['opts'] and row['skip']==k if k!='torch' or scene=='works' else row['skip']=='' and row['opts']=={'torch':True},'unmatched parameters')
  switches[k]=round(diff(lst[k],lst[row['view']]),6)
 return dict(chart=chart,repeat=repeat,movement=round(movement,5),switches=switches,negative_controls_rejected=2,parts=runs['main']['stats']['parts'])
def verify():
 reports={s:verify_one(s) for s in profile['rooms']}
 counts={k:[s for s in reports if reports[s]['switches'][k]>max(.0005,3*reports[s]['repeat'])] for k in reports['rail']['switches']}
 require(all(len(v)>=2 for v in counts.values()),'insufficient reuse '+str(counts))
 return dict(scenes=reports,coverage=counts)
if __name__=='__main__':
 import sys
 if sys.argv[1:]:
  for s in sys.argv[1:]:print(s,verify_one(s))
 else:
  r=verify();(out/'results.json').write_text(json.dumps(r,indent=2)+'\n');print(r)

"""Repeatability and stationary-camera effect controls on three dissimilar sets."""
from render import *
results=[]
review=Path('review');review.mkdir(exist_ok=True)
for i in [0,5,10,16,20,29]:
 a=shots[i]['start']+1.86
 def rgb(dt=0,fx=True):return np.frombuffer(frame(i,a+dt,fx),np.uint8).reshape(h,w,3)
 on,off,repeat,adjacent=rgb(),rgb(0,False),rgb(),rgb(1/24)
 assert np.array_equal(on,repeat)
 def diff(x):return round(float(np.abs(on.astype('f')-x).mean()),4)
 results.append(dict(id=i+1,time=a,off=diff(off),repeat=diff(repeat),nextFrame=diff(adjacent)))
 assert diff(off)>.05 and diff(adjacent)>.02
 Image.fromarray(np.hstack([off,on])).resize((960,240),Image.Resampling.LANCZOS).save(review/f'pair{i+1:02d}.webp',quality=85)
print(results)
sp=json.load(open('cues.json'))
assert all(b[0]-a[1]>.5 for a,b in zip(sp,sp[1:]))
assert sp[-1][1]<174
(review/'tests.json').write_text(json.dumps(results,indent=1))

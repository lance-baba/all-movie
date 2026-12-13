from shoot import *
from PIL import ImageSequence
if __name__=='__main__':
 with sync_playwright() as pw:
  b=launch(pw);frames=[]
  for id in profile['rooms']:
   p=load(b,id,432)
   for v,dt in [('main',1.04),('close',2.06)]:
    for i in range(10):
     frame,_=shot(p,t=dt+i/10,view=v)
     frames.append(frame)
    print(id,v,len(frames),flush=True)
   p.close()
  b.close()
  frames[0].save(out/'reel.webp',save_all=True,append_images=frames[1:],duration=100,loop=0,quality=86,method=3)
  with Image.open(out/'reel.webp') as reel:
   assert reel.n_frames==60
   for f in ImageSequence.Iterator(reel):
    f.load()
    assert f.size==(432,216) and f.info['duration']==100

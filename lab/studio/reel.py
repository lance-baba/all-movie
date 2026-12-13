from shoot import *
from PIL import ImageSequence
with sync_playwright() as pw:
 b=launch(pw)
 frames=[]
 for road in (False,True):
  page=load(b,road,480)
  for s,view,start,count in ([('garage','',2.04,10),('bridge','',3.7,10),('tunnel','',.85,10)] if road else [('depot','',.55,20),('pump','',.7,15),('pump','close',2.1,15)]):
   for i in range(count):
    im,stats=shot(page,s,start+i/10,view=view)
    frames.append(im)
   print(s,view,len(frames),flush=True)
  page.close()
 b.close()
 frames[0].save(out/'reel.webp',append_images=frames[1:],save_all=True,loop=0,duration=100,quality=86,method=3)
 with Image.open(out/'reel.webp') as res:
  assert res.n_frames==len(frames)
  for i,im in enumerate(ImageSequence.Iterator(res)):
   im.load()
   assert im.size==(480,240) and im.info['duration']==100

import numpy as np,os,subprocess as sp,wave
from pathlib import Path
src=Path(os.environ['D'])/'voice'
def read(n):
 with wave.open(str(src/(n+'.wav'))) as w:
  assert w.getframerate()==48000 and w.getnchannels()==2 and w.getsampwidth()==2
  return np.frombuffer(w.readframes(w.getnframes()),dtype='<i2').astype(float).reshape(-1,2).mean(axis=1)/32768
m,z=map(read,['em3','ez'])
def idx(t):return round(t*48000)
def gap(t):return np.zeros(idx(t))
def clip(a,l,r):
 x=a[idx(l):idx(r)].copy()
 x[:480]*=np.linspace(0,1,480)
 x[-480:]*=np.linspace(1,0,480)
 return x
lines=[
 (clip(m,.12,2.31),'Oh! Where’s the door?','哎，门在哪儿？',.17),
 (np.r_[clip(z,.23,.84),gap(.14),clip(z,1.49,2.48)],'Here, take my cart.','来，用我的车。',.22),
 (clip(m,2.80,4.13),'I’ll bring it right back!','我一会儿就还你！',.24),
 (clip(m,4.18,5.74),'Here’s your cart.','周叔，还你车。',.78),
 (np.r_[clip(z,3.58,4.96),gap(.16),clip(z,5.55,6.45)],'All these oranges? For me?','这么多橙子，都给我？',.20),
 (clip(m,6.30,8.06),'I couldn’t bring it back empty.','借了你的车，总不能空着还吧。',.15),
 (clip(m,8.13,9.92),'Just this little one today.','今天就这一个小件。',.81),
 (np.r_[clip(z,7.76,8.50),gap(.26),clip(z,9.50,10.54)],'Here, take my cart!','来，用我的车！',.32)]
def pcm(x):return np.round(x*32767).astype('<i2').tobytes()
def encode(x,n):
 sp.run(['ffmpeg','-y','-loglevel','error','-f','s16le','-ar','48000','-ac','1','-i','-','-map_metadata','-1','-c:a','libmp3lame','-b:a','128k',f'audio/{n}.mp3'],input=pcm(x),check=True)
def time(i):
 s,ms=divmod(round(i/48),1000)
 return f'00:00:{s:02d},{ms:03d}'
mix=np.empty(0)
caps=['','']
for i,(x,e,c,t) in enumerate(lines,1):
 x*=min(.875/abs(x).max(),.089/(x@x/len(x))**.5)
 encode(x,i)
 mix=np.r_[mix,gap(t)]
 for j,k in enumerate((e,c)):caps[j]+=f'{i}\n{time(len(mix))} --> {time(len(mix)+len(x))}\n{k}\n\n'
 mix=np.r_[mix,x]
mix=np.r_[mix,gap(2.1)]
for lang,s in zip(('en','zh-Hans'),caps):Path(f'subtitles/{lang}.srt').write_text(s.rstrip()+'\n')
with wave.open(str(src/'dialogue.wav'),'w') as w:
 w.setparams((1,2,48000,0,'NONE','not compressed'))
 w.writeframes(pcm(mix))
encode(mix,'dialogue')
print('seconds:',len(mix)/48000)

import numpy as np,os,subprocess as sp,wave
from pathlib import Path
src=Path(os.environ['D'])/'voice'
def read(n):
 with wave.open(str(src/(n+'.wav'))) as w:
  assert w.getframerate()==48000 and w.getnchannels()==2 and w.getsampwidth()==2
  return np.frombuffer(w.readframes(w.getnframes()),dtype='<i2').astype(float).reshape(-1,2).mean(axis=1)/32768
m,z,b,c=map(read,['miraEN','zhouEN','miraB','zhouB'])
prior=src;src=src.parent.parent/'two-oranges'/'voice'
old,first=map(read,['em3','ez'])
src=prior
def idx(t):return round(t*48000)
def gap(t):return np.zeros(idx(t))
def clip(a,l,r):
 x=a[idx(l):idx(r)].copy()
 x[:480]*=np.linspace(0,1,480)
 x[-480:]*=np.linspace(1,0,480)
 return x
def level(x):
 return x*min(.865/abs(x).max(),.085/(x@x/len(x))**.5)
def adjust(x,t,p):
 return level(np.frombuffer(sp.run(['ffmpeg','-hide_banner','-loglevel','error','-f','f32le','-ar','48000','-ac','1','-i','-','-af',f'rubberband=tempo={t}:pitch={p}:pitchq=quality:transients=smooth','-f','f32le','-'],input=x.astype('f4').tobytes(),stdout=sp.PIPE,check=True).stdout,dtype='<f4').astype(float))
upgrade=adjust(clip(c,5.614,6.155),.70,1.16)
free=adjust(clip(z,4.99,5.59),1.12,.89)
lines=[
 (clip(old,.12,2.31),'Oh! Where’s the door?',.12),
 (np.r_[clip(first,.23,.84),gap(.065),clip(first,1.49,2.48)],'Here, take my cart.',.085),
 (clip(b,3.03,5.09),'Oh, hey. There’s the floor.',.1),
 (clip(b,5.91,7.41),'I left you a tip.',.56),
 (None,'',.82),
 (clip(z,2.705,4.03),'All three?',.09),
 (clip(m,7.57,8.94),'You earned them.',.10),
 (clip(m,9.57,11.25),'Just this one today.',.61),
 (np.r_[free,upgrade],'Free upgrade.',.22),
 (np.r_[clip(m,11.99,12.83),gap(.18),clip(m,13.29,14.6)],'Nice try. I tip by the box.',.59)]
def pcm(x):return np.round(x*32767).astype('<i2').tobytes()
def encode(x,n):
 sp.run(['ffmpeg','-y','-loglevel','error','-f','s16le','-ar','48000','-ac','1','-i','-','-map_metadata','-1','-c:a','libmp3lame','-b:a','128k',f'audio/{n}.mp3'],input=pcm(x),check=True)
def time(i):
 s,ms=divmod(round(i/48),1000)
 return f'00:00:{s:02d},{ms:03d}'
mix=np.empty(0)
subs=''
j=0
for i,(x,e,t) in enumerate(lines,1):
 mix=np.r_[mix,gap(t)]
 if x is None:continue
 j+=1
 x=level(x)
 encode(x,i)
 subs+=f'{j}\n{time(len(mix))} --> {time(len(mix)+len(x))}\n{e}\n\n'
 mix=np.r_[mix,x]
mix=np.r_[mix,gap(.85)]
Path('subtitles/en.srt').write_text(subs.rstrip()+'\n')
with wave.open(str(src/'dialogue.wav'),'w') as w:
 w.setparams((1,2,48000,0,'NONE','not compressed'))
 w.writeframes(pcm(mix))
encode(mix,'dialogue')
print('seconds:',len(mix)/48000)

"""Offline ensemble sampler, modal zither and stereo stage. No external audio service."""
from pathlib import Path
from functools import lru_cache
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,fftconvolve,resample_poly
from fetch import digest,spec
import sys,warnings,json
cache=Path(sys.argv[1])
out=Path(sys.argv[2]);out.mkdir(exist_ok=True,parents=True)
sr=48000
rng=np.random.default_rng(40718)
T=np.arange(24*sr)/sr
parts={n:np.zeros((len(T),2)) for n in ['winds','plucked','bow','pulse','brass','skin','metal','effects']}
used=set();events=[]
notes={}
for k,m,path,sha,_ in spec['files']:
    if k=='harp':m-=12
    notes.setdefault(k,{}).setdefault(m,[]).append(sha)
def filt(x,f,b='lowpass',order=2):
    return sosfilt(butter(order,f,fs=sr,btype=b,output='sos'),x,axis=0)
def sm(t,a,b):
    q=np.clip((t-a)/(b-a),0,1)
    return q*q*(3-2*q)
def time(d):return np.arange(round(d*sr))/sr
def sin(x):return np.sin(x*2*np.pi)
def noise(t,lo,hi):
    x=filt(rng.normal(size=len(t)),[lo,hi],'bandpass')
    return x/np.std(x)
def put(group,at,x,g,pan,width=.74):
    i=round(at*sr);a=max(0,-i);b=min(len(x),len(T)-i)
    if b<=a:return
    x=x[a:b]
    if np.ndim(pan):pan=pan[a:b]
    if x.ndim==1:mid=x;side=0
    else:mid=(x[:,0]+x[:,1])*.5;side=(x[:,0]-x[:,1])*.5*width
    parts[group][i+a:i+b,0]+=(mid+side)*g*np.sqrt(1-pan)
    parts[group][i+a:i+b,1]+=(mid-side)*g*np.sqrt(1+pan)
@lru_cache(None)
def load(sha):
    f=cache/(sha+'.wav')
    if digest(f.read_bytes())!=sha:raise ValueError('Retry fetch: '+sha)
    with warnings.catch_warnings():
        warnings.simplefilter('ignore',wavfile.WavFileWarning)
        rate,x=wavfile.read(f)
    if x.ndim==1:x=np.column_stack((x,x))
    x=x.astype(np.float64);x/=abs(x).max()
    x=filt(resample_poly(x,sr,rate),31,'highpass')
    env=np.sqrt((x[:(len(x)//240)*240].reshape(-1,480)**2).mean(1))
    onset=max(0,(np.argmax(env>.069*env.max())-1)*240)
    return x[onset:].astype('f')
seats={
 'vn':('bow',-.52),'va':('bow',.11),'vc':('bow',.44),'cb':('bow',.24),'tre':('bow',-.24),
 'sp':('pulse',.37),'sv':('pulse',-.48),'harp':('plucked',-.44),
 'fl':('winds',-.13),'breath':('winds',.16),
 'hn':('brass',-.32),'hnp':('brass',-.22),'tb':('brass',.33),'tr':('brass',.22),'hst':('brass',-.23),
 'gu':('skin',-.53),'gu2':('skin',.5),'bd':('skin',-.08),'bang':('skin',.1),'tim':('skin',.29),'roll':('skin',.19),
 'cym':('metal',.4),'cr':('metal',-.36),'tree':('metal',-.52),'bell':('metal',.17),'gong':('metal',.18)}
rounds={}
def note(k,at,m,d,g,pan=None,*,swell=0,leg=False,detune=0,ratio=1.,orn=0,release=None,offset=0):
    group,p=seats[k]
    p=(p if pan is None else pan)+rng.uniform(-.035,.035)
    drum=group in ('skin','metal')
    short=k in ('sp','sv','hst','harp') or drum
    n=next(iter(notes[k])) if drum else min(notes[k],key=lambda v:abs(m-v))
    choices=notes[k][n];idx=rounds.get((k,n),0)
    sha=choices[idx%len(choices)];rounds[k,n]=idx+1
    used.add(sha)
    x=load(sha)
    if not drum:
        ratio=2**((m-n+detune+rng.uniform(-.031,.031)+(.056 if k=='harp' else 0))/12)
    pre=0 if drum or k=='harp' else .057 if k in ('sv','sp') else .032 if k=='hst' else .066 if not leg else .046
    at+=rng.uniform(-.007,.007) if short else rng.uniform(-.014,.014)
    rel=release if release is not None else (.105 if short else .136 if leg else .239)
    t=time(d+pre+rel)
    start=offset
    if leg and not short:start+=rng.uniform(.31,1.12)
    if orn: # flute grace note, scoop converges to the sustained pitch
        ratio=ratio*2**((orn*(1-sm(t,.017,.114))+.035*sin(t*5.8)*sm(t,.06,.55))/12)
        pos=np.cumsum(ratio)
    else:pos=t*sr*ratio
    pos+=sr*start
    # Interpolate after band-limiting takes that are read faster than recorded.
    if np.max(ratio)>1.2:x=filt(x,20200/np.max(ratio),order=5)
    pos=pos[pos<len(x)-2]
    t=t[:len(pos)]
    i=pos.astype(np.int32)
    y=x[i]+(pos-i)[:,None]*(x[i+1]-x[i])
    # Preserve transient and bow colour, varying the breath and bow between phrases.
    power=(y*y).mean(1)
    block=960
    level=np.sqrt(power[:len(y)//block*block].reshape(-1,block).mean(1))
    norm=(np.max(level)*.86 if short else np.quantile(level,.72))
    y=y/max(norm,.00001)
    env=sm(t,0,.001 if short else .075 if leg else .049)*sm(t,d+pre+rel,d+pre)
    if not short:env*=1+swell*(2*sm(t,0,d+pre)-1)
    if t[-1]<d+pre+rel-.01:env*=sm(t,t[-1],t[-1]-.045)
    put(group,at-pre,y*env[:,None],g*rng.uniform(.963,1.035),p)
    events.append([k,round(at,5),m,round(d,5),round(g,5),sha])
def zheng(at,m,g,pan=.3,bend=0,duration=2.45):
    # Dispersive string with bridge resonances and left hand pressing after attack.
    t=time(duration);f=440*2**((m-69)/12)
    phase=f*np.cumsum(2**((bend*sm(t,.105,.31)+.052*sin(5.67*t)*sm(t,.23,.56))/12))/sr
    pluck=rng.uniform(.118,.194)
    x=np.zeros_like(t)
    for h in range(1,min(30,int(15000/f))):
        freq=f*h
        a=np.sin(h*pluck*np.pi)*h**(-.99)*(.77+.43*np.exp(-((freq-1050)/438)**2))
        decay=np.exp(-t*(1.24+.0031*f+.35*h**1.33))
        wave=h*phase*np.sqrt(1+.000114*h*h)
        x+=a*(sin(wave)+.4*sin(wave*.9981))*decay
    x+=.102*noise(t,1750,7200)*np.exp(-t*153)
    x/=np.std(x[:5000])
    put('plucked',at,x*sm(t,0,.0017)*sm(t,duration,duration*.8),g,pan)
    events.append(['zheng',at,m,duration,g,None])
def room(x,send,span):
    # De-correlated tail and alternating, laterally asymmetric early reflections.
    wet=np.zeros_like(x)
    t=time(3.7)
    for i in (0,1):
        a=noise(t,114,11370)*np.exp(-t/(.255*span))+noise(t,75,3450)*np.exp(-t/(.423*span))*.76
        a*=sm(t,.029,.079);a/=np.linalg.norm(a)
        for d,v in [(.025,.27),(.037,.23),(.062,.18),(.097,.175),(.128,.123)]:
            a[int(sr*(d+rng.uniform(-.004,.004)))]+=v
        wet[:,i]=fftconvolve(x[:,i]*.63+x[:,1-i]*.37,a)[:len(x)]
    return x+wet*send
def render(*, stems=True):
    mix=np.zeros((len(T),2))
    for name,x in parts.items():
        level,hp,lp,send,span={
         'winds':(.83,190,13600,.48,1.29),'bow':(.87,40,12800,.39,1.28),
         'pulse':(1.07,65,11800,.27,.92),'plucked':(.97,108,13800,.39,1.18),
         'metal':(.91,99,15800,.33,1.27),'brass':(.76,54,10900,.46,1.21),
         'skin':(1.01,37,13500,.31,1.05),'effects':(1.,40,13300,.19,.97)}[name]
        x=room(filt(filt(x,hp,'highpass'),lp),send,span)*level
        if name=='brass':
            x-=filt(x,422)*(.29*sm(T,8.52,8.98)*sm(T,10.84,10.03))[:,None]
        if name=='skin':
            # Gentle rounding only on drum transients before the room sum.
            x=.59*np.tanh(x/.59)
        if name=='effects':fx=x
        else:mix+=x
        if stems:wavfile.write(out/(name+'.wav'),sr,x.astype('f'))
    end=(sm(T,0,.007)*sm(T,len(T)/sr,len(T)/sr-1.2))[:,None]
    for k,a in [('score',mix),('scene',mix+fx),('air',fx)]:
        a=a*end
        wavfile.write(out/(k+'-raw.wav'),sr,a.astype('f'))
    (out/'takes.json').write_text(json.dumps(events,indent=1))
    print('gestures',len(events),'takes',len(used))

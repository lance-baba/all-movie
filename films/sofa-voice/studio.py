"""Sound post for the 60 s cut. Stereo floats until the last encode."""
from pathlib import Path
import json,subprocess as sp,re,sys
from functools import lru_cache
from scipy.io import wavfile
from scipy import signal as sig,ndimage as ndi
import numpy as np

hd=Path('../sofa-hd')
r=48000
def samp(s):return round(s*r)
def t(s):return np.arange(samp(s))/r
def rms(y):return np.sqrt(np.mean(y*y)+1e-16)
def db(g):return 10**(g/20)
def band(y,a,b,n=2):
    return sig.sosfilt(sig.butter(n,[a,b],fs=r,output='sos',btype='bandpass'),y)
def ramp(y,a=.008,b=.025):
    y=y.copy()
    for z,k in ((y,a),(y[::-1],b)):
        n=min(len(z),samp(k))
        if n:z[:n]*=np.sin(np.linspace(0,np.pi/2,n))**2
    return y
def FF(*args,x=None):
    return sp.check_output(['ffmpeg','-v','error','-nostdin','-y',*map(str,args)],input=x)
def tempo(y,rate):
    if rate==1:return y
    return np.frombuffer(FF('-f','f32le','-ar',r,'-ac',1,'-i','-','-af',f'atempo={rate}','-f','f32le','-',x=y.astype('<f4').tobytes()),'<f').astype(float)
def place(dst,y,start,pan=0,level=None):
    if level is not None:y=y*(db(level)/rms(y))
    i=samp(start)
    assert i>=0 and i+len(y)<=len(dst), (start,len(y)/r)
    dst[i:i+len(y),:]+=y.reshape(-1,1)*np.sqrt([1-pan,1+pan])
def room(x,seed=77,level=.06,hall=False):
    """Low-passed, decorrelated reflection tails, delayed relative to direct sound."""
    rng=np.random.default_rng(seed)
    y=x.copy()
    for c in range(2):
        u=t(.52 if hall else .34)
        h=rng.normal(size=len(u))*np.exp(-u*(12 if hall else 18))
        h*=np.minimum(1,np.maximum(u-.022,0)*180)
        h*=.64/np.linalg.norm(h)
        for dt,amp in zip([.010,.016,.023,.031,.046,.058],[.68,-.38,.52,-.31,.18,.12]):
            h[samp(dt+rng.uniform(-.002,.002))]+=amp
        z=band(.76*x[:,c]+.24*x[:,1-c],145,5350)
        y[:,c]+=level*sig.oaconvolve(z,h)[:len(x)]
    return y
srt=(hd/'minute/zh.srt').read_text()
lines=[l.split('\t') for l in (hd/'minute/lines.tsv').read_text().splitlines()]
bounds=[(float(a.replace(',','.')),float(b.replace(',','.'))) for a,b in re.findall(r'00:00:(\d+,\d+) --> 00:00:(\d+,\d+)',srt)]
takes=json.loads(Path('takes.json').read_text())
assert len(bounds)==len(lines)==len(takes)==19
def edits(i):
    seed,rate,offset,gain,*changes=takes[i]
    f=Path(f'voices/{i:02d}_{seed}.wav')
    fs,x=wavfile.read(f)
    assert fs==24000 and x.ndim==1
    v=sig.resample_poly(x.astype(float)/32768,2,1)
    for a,b,add in changes:
        v=np.r_[ramp(v[:samp(a)],0,.003),np.zeros(samp(add)),ramp(v[samp(b):],.003,0)]
    v=tempo(np.r_[v[samp(.044):],np.zeros(samp(.062))],rate)
    v=ramp(v,.009,.026)
    return v,str(f),offset,gain
def cast():
    mix=np.zeros((60*r,2))
    report=[]
    for i,((start,finish),(ss,who,w)) in enumerate(zip(bounds,lines)):
        assert abs(float(ss)-start)<.001 and w in srt
        y,fn,of,gain=edits(i)
        phone=i in [13,15,16]
        y=band(y,98 if who!='小周' else 77,10550)
        if phone:
            y=band(y,300 if i==16 else 205,3900 if i==16 else 6100)
            y+=band(y,1150,2240)*.24
        # Tame short, sharp consonants before levelling syllables.
        ess=band(y,5550,10300)
        env=np.sqrt(np.maximum(0,ndi.uniform_filter1d(ess**2,samp(.014))))
        y-=ess*np.clip((env/(rms(y)+1e-7)-.31)*.49,0,.43)
        z=band(y,90,9900)+.44*band(y,1600,6100,1)
        env=np.maximum(0,ndi.uniform_filter1d(z*z,samp(.04)))**.5
        y*=np.clip((rms(z)/(env+.25*rms(z)))**.30,.61,1.27)
        zv=band(y,78,10600)+.48*band(y,2250,6800,1)
        env=ndi.uniform_filter1d(zv*zv,samp(.024))
        ref=np.sqrt(np.mean(env[env>np.max(env)*.007]))
        y=y*db(-20.6+gain)/ref
        y=.69*np.tanh(y/.69)
        if phone:y+=.042*band(y,620,3200)
        t0=start+of
        amp=np.sqrt(np.maximum(0,ndi.uniform_filter1d(y*y,720)))
        idx=np.where(amp>amp.max()*.021)[0]
        lo,hi=t0+idx[0]/r,t0+idx[-1]/r
        print(f'{i:02d} {w} {lo:5.2f}–{hi:5.2f} delta {lo-start:+.3f} {hi-finish:+.3f}')
        report.append(dict(index=i+1,role=who,line=w,take=fn,window=[start,finish],start=round(float(lo),3),end=round(float(hi),3),rate=takes[i][1]))
        place(mix,y,t0,pan={'小周':-.044,'邻居':.061,'妻子':.036}[who] if not phone else .003)
    Path('review/voice.json').write_text(json.dumps(report,ensure_ascii=False,indent=1)+'\n')
    s=samp(49.915)
    mix[:s]=room(mix[:s],level=.093)
    mix[s:]=room(mix[s:],seed=14,level=.162,hall=True)
    return mix
def write_audio(path,y,br=144):
    FF('-f','f32le','-ar',r,'-ac',2,'-i','-','-c:a','aac','-b:a',str(br)+'k',path,x=y.astype('<f4').tobytes())
if __name__=='__main__':
    write_audio(sys.argv[1],cast()*1.35,115)

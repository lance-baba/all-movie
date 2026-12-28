"""A voice and sound cue track for timing the Chinese script. Run in minute/."""
from pathlib import Path
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
import numpy as np, subprocess
r=48000
mix=np.zeros(60*r)
rng=np.random.default_rng(208)
def filt(x,lo,hi):
    return sosfilt(butter(2,[lo,hi],btype='band',fs=r,output='sos'),x)
def time(t):
    return np.arange(round(t*r))/r
def fade(x,att=.012,rel=.025):
    y=x.copy()
    na=min(round(att*r),len(y))
    nb=min(round(rel*r),len(y))
    y[:na]*=np.linspace(0,1,na)
    y[-nb:]*=np.linspace(1,0,nb)
    return y
def add(t,x,rms):
    x=x*rms/np.sqrt(np.mean(x*x)+1e-12)
    i=round(t*r)
    assert i>=0 and i+len(x)<=len(mix)
    mix[i:i+len(x)]+=x
def noise(t,d,lo,hi,g,att=.02,rel=.05):
    x=filt(rng.normal(size=round(r*d)),lo,hi)
    add(t,fade(x,att,rel),g)
def note(t,f,d,g,decay=5):
    a=time(d)
    x=np.sin(2*np.pi*f*a)+.14*np.sin(2*np.pi*f*2.005*a)+.04*np.sin(2*np.pi*f*3.61*a)
    add(t,fade(x*np.exp(-a*decay/d),.004,.016),g)
def knock(t,f=133,g=.022):
    a=time(.19)
    x=np.sin(2*np.pi*f*a)*np.exp(-32*a)
    add(t,fade(x,.002),g)
    noise(t,.067,260,1050,g*.7,.003,.053)
noise(0,60,85,730,.0018)
noise(.02,.33,400,3600,.015)
knock(2.79,160,.019)
knock(6.76,210,.017)
noise(8.1,.62,1200,6600,.01)
noise(8.94,.48,350,2550,.009)
# Extractor motor, then the short rush of water entering the head.
u=time(4.45)
w=(1-np.exp(-u/.085))*np.minimum(1,(u[-1]-u)/.43).clip(.05,1)**.56
p=2*np.pi*np.cumsum(w*(212+1.8*np.sin(u*13)))/r
motor=.4*np.sin(p)+.14*np.sin(3*p)+.08*np.sin(5*p)+filt(rng.normal(size=len(u)),170,2550)
add(9.77,fade(motor,.13,.45),.028)
for a,d in [(10.48,.72),(11.30,.88),(12.30,1.1)]:
    noise(a,d,330,2800,.029,.15,.13)
    for f in np.arange(a,a+d,.065):
        if rng.random()<.7:
            x=time(.052)
            add(f,fade(np.sin(2*np.pi*x*(rng.uniform(390,1150)+x*3100))*np.exp(-48*x),.003,.015),.018)
knock(14.09,264,.011)
noise(16.79,.48,110,580,.011)
note(19.48,988,.32,.015)
note(19.65,1319,.52,.011)
knock(20.37,93,.023)
# Passage of time and sofa fabric.
for t,f in [(20.73,440),(20.94,554.36),(21.18,659.26)]:
    note(t,f,.84,.008,4)
for t,d,g in [(21.99,.26,.012),(24.69,.74,.021),(27.38,.42,.01),(30.08,.42,.018),(33.3,.31,.009),(46.7,.37,.009),(49.67,.34,.017)]:
    noise(t,d,270,3300,g,.07,.09)
knock(30.39,98,.013)
note(36.69,800,.16,.009)
note(36.78,1080,.18,.007)
# Lift and cushion hitting the door frame.
noise(49.52,1.31,70,270,.009,.37,.57)
note(50.27,987.8,1.31,.019)
note(50.61,784,1.29,.014)
noise(50.86,1.46,100,1200,.014,.22,.28)
knock(52.23,106,.015)
noise(52.45,.79,190,1550,.021,.1,.2)
knock(53.18,94,.025)
noise(53.22,.42,190,1390,.019)
noise(56.06,.39,250,2000,.012)
knock(59.19,122,.015)
note(59.29,392,.46,.008)
note(59.40,523.25,.57,.008)
cues=[];srt=[];total=0;end=0
def ts(v):
    sec,ms=divmod(round(v*1000),1000)
    return f'00:00:{sec:02},{ms:03}'
for i,line in enumerate(Path('lines.tsv').read_text().splitlines()):
    start,role,words=line.split('\t')
    t=float(start)
    sr,v=wavfile.read(f'voice/{i:02}.wav')
    raw=v.astype(float)/32768.
    voice=resample_poly(raw,r,sr)
    phone=i in (13,15,16)
    voice=filt(voice,300 if phone else 88,3450 if phone else 7150)
    voice=np.tanh(.155*voice/(np.sqrt(np.mean(voice*voice))+1e-7))
    voice=fade(voice)
    add(t,voice,.089 if phone else .096)
    gap=t-end
    assert i==0 or gap>.17
    end=t+len(voice)/r
    total+=end-t
    print(f'{i:02} {t:5.2f}-{end:5.2f} {role} {words}')
    cues.append((t,end,role,words))
    srt.append(f'{i+1}\n{ts(t)} --> {ts(end)}\n{words}')
assert end<59.2
print('Spoken duration',round(total,2),'s. Last line ends',round(end,3))
Path('zh.srt').write_text('\n\n'.join(srt)+'\n')
mix=np.tanh(mix*1.45)
mix*=.8/max(abs(mix))
Path('voice').mkdir(exist_ok=True)
wavfile.write('voice/read.wav',r,(mix*32767).astype('<i2'))
subprocess.run(['ffmpeg','-loglevel','error','-y','-i','voice/read.wav','-c:a','libmp3lame','-b:a','128k','-metadata','title=只卖不租 · 60 秒对白试读','-metadata','artist=先别费劲','sofa-60.mp3'],check=True)

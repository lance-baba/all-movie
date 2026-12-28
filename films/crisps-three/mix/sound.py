"""Kitchen room tone, original pizzicato score and synchronous practical effects."""
from pathlib import Path
import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
b=Path(os.environ['B'])
rng=np.random.default_rng(2044)
sr=24000
def axis(d):
    return np.arange(int(d*sr))/sr
def tone(h,d,amp=1):
    t=axis(d)
    return amp*np.sin(t*2*np.pi*h)
def noise(d,l,h):
    t=axis(d)
    x=sosfilt(butter(2,[l,h],btype='bandpass',fs=sr,output='sos'),rng.standard_normal(len(t)))
    return x/np.std(x)
def envelope(t,r=.01,f=.06):
    return np.clip(np.minimum(t/r,(len(t)/sr-t)/f),0,1)
out=np.zeros((sr*180,2),np.float32)
def add(start,x,amt=1,pan=0):
    ix=round(sr*start);n=min(len(x),len(out)-ix)
    if n<=0:return
    out[ix:ix+n,0]+=x[:n]*amt*np.sqrt(1-pan)
    out[ix:ix+n,1]+=x[:n]*amt*np.sqrt(1+pan)
for t in range(0,180,6):
    for s in [-1,1]:
        add(t,noise(6.1,114,1480)*envelope(axis(6.1),.1,.1),.0013,.73*s)
    add(t,noise(6.1,80,133)*envelope(axis(6.1),.1,.1),.001)
def clink(a,p=-.15,h=740,gain=.105):
    t=axis(.45)
    y=envelope(t,.001)*sum(v*tone(h*q,.45)*np.exp(-t*d) for v,q,d in [(1,1,27),(.47,1.57,16),(.33,2.43,33),(.16,4.1,39)])
    add(a,y,gain,p)
    add(a+.004,noise(.16,240,3800)*np.exp(-axis(.16)*55),gain*.31,p)
def thud(a,x=0):
    clink(a,x,367,.061)
    add(a,noise(.27,80,185)*np.exp(-axis(.27)*31),.078,x)
    add(a+.018,noise(.35,570,1300)*np.exp(-axis(.35)*19),.013,x)
def steps(start,stop,pace,pan,volume):
    for i,a in enumerate(np.arange(start,stop,pace)):
        a+=rng.uniform(-.026,.024)
        on=(a-start)/(stop-start)
        z=pan*(1-2*on)
        t=axis(.21)
        foot=noise(.21,79,211)*envelope(t,.012,.084)*np.exp(-18*t)
        add(a,foot,volume*(1-.21*(i%2)),z)
        add(a+.055,noise(.13,410,1270)*np.exp(-28*axis(.13)),volume*.44,z)
        add(a+.097,noise(.23,800,4100)*np.sin(np.pi*axis(.23)/.23)**2,volume*.073,z)
def swish(a,d,gain,pan=0):
    t=axis(d)
    add(a,noise(d,310,2290)*np.sin(t*np.pi/d)**1.76,gain,pan)
import subprocess
crisp=np.frombuffer(subprocess.check_output('ffmpeg -v error -i mix/crisp.flac -f f32le -ar 24000 -ac 1 -'.split()),'<f4')
def crunch(a,gain=1):
    src,d=(.29,.86) if a>20 else ((3.14,.68) if a<15.5 else (6.14,.9))
    bite=crisp[round(src*sr):round((src+d)*sr)].copy()
    bite*=envelope(np.arange(len(bite))/sr,.047,.15)
    add(a-.105,np.tanh(bite*2.65),.39*gain,.1)
    # Chewing is kept off the first spoken syllable.
    tail=crisp[round(3.88*sr):round(4.77*sr)]
    add(a+.22,tail*envelope(np.arange(len(tail))/sr,.03,.19),.86*gain,.03)
def tv_music(a,d):
    for i,n in enumerate([52,57,61,64,59,62,55,52,54,59,62,59,55,51,55,61]):
        if i*.67>d:break
        t=axis(.69)
        v=tone(440*2**((n-69)/12),.69)*envelope(t,.17,.23)
        add(a+i*.67,v,.009,.64)
        add(a+i*.67+.073,v,.005,-.31)
    t=axis(d)
    add(a,noise(d,600,3700)*envelope(t,.2,.48),.0028,.55)
def motor(start,end,leak):
    d=end-start
    t=axis(d)
    clink(start,.09,1260,.091)
    f=133+2.8*np.sin(t*5.5)+1.3*np.sin(t*40)+6*np.sin(.7*t)
    if not leak:f-=49*np.clip((t/d-.52)*2.1,0,1)
    f*=np.clip(t/.18,.53,1)*np.clip((d-t)/.22,.45,1)
    a=2*np.pi*np.cumsum(f)/sr
    y=sum(k*np.sin(a*p) for k,p in [(1,1),(.5,2),(.28,3),(.38,4),(.29,7),(.13,9)])
    z=.3*noise(d,1100,1950)+.11*noise(d,2100,6800)
    add(start,(y+.47*z)*(1+.12*np.sin(t*91))*envelope(t,.15,.16),.043,-.07)
    if leak:
        hiss=noise(d,2600,8000)*envelope(t,.63,.16)
        add(start,hiss*(.009+.011*np.clip((t-d+4)/2,0,1)),1,.12)
        add(start,noise(d,1190,2800)*(.55+.41*np.cos(t*14.3))*envelope(t,.42,.16),.011,-.11)
    clink(end,.04,595,.075)
    if not leak:
        for delay,h in [(.061,989),(.202,1320)]:
            add(end+delay,tone(h,.19)*envelope(axis(.19),.006,.1),.082,.05)
def pluck(a,n,d,vol,pan):
    hz=440*2**((n-69)/12)
    t=axis(d)
    x=np.sin(2*np.pi*hz*t+.033*np.sin(31*t))
    x+=.43*np.sin(2.003*2*np.pi*hz*t)*np.exp(-4*t)
    x+=.24*np.sin(3.007*2*np.pi*hz*t)*np.exp(-8*t)
    x+=.12*np.sin(5.004*2*np.pi*hz*t)*np.exp(-18*t)
    add(a,x*envelope(t,.008,.11)*np.exp(-t*3.4/d),vol,pan)

# Three moments at the same tap. Leave the final water and crockery alone.
for a,p,h,g in [(3.46,.07,625,.069),(9.32,.08,834,.091),(9.44,.02,645,.071),
               (26.34,.08,483,.12),(26.445,.05,857,.049),(31.83,.09,486,.053),
               (34.27,-.12,925,.051),(80.9,-.34,383,.034),(83.26,-.28,597,.067),
               (99.21,-.25,892,.043),(101.61,-.1,816,.078),(107.58,-.07,533,.066),
               (123.04,.1,836,.057),(127.93,.03,956,.026),(131.28,-.1,516,.098),
               (139.73,.11,711,.065),(142.8,-.18,445,.044),
               (178.73,0,732,.076),(178.84,-.1,1290,.05),(179.51,.05,971,.086)]:
    clink(a,p,h,g)
for a in (3.45,26.36,97.63,101.65,107.55,131.26,141.94):
    thud(a,-.09)
tv_music(23.04,3.12)
crunch(25.54,1.10)
for a,d,g,p in [(17.14,.48,.009,-.11),(24.58,.7,.017,.2),(41.18,.53,.01,-.21),(44.34,.8,.016,-.01),
                (83.77,1,.01,-.29),(99.52,.73,.018,-.06),(105.7,1.1,.01,.03),
                (122.05,.68,.014,-.16),(127.26,.65,.029,.08),(128.9,.79,.011,0),(139.4,.8,.014,.13)]:
    swish(a,d,g,p)
for a,end,n,pan,g in [(44.52,47.44,6,.28,.046),(47.44,51.41,8,.4,.049),(92.51,95.04,5,-.25,.043)]:
    steps(a,end,(end-a)/n,pan,g)
for a,d,v in [(52.6,.52,.014),(53.36,.65,.024),(54.17,.53,.023),(54.62,.69,.012),
              (75.35,.79,.022),(76.19,1.27,.035),(77.89,.8,.031),(78.65,1.16,.025),
              (80.29,.94,.019),(81.89,.61,.018),(82.72,.68,.022),(83.62,.61,.017),(91.29,1.04,.032)]:
    swish(a,d,v,-.23)
    x=axis(d)
    add(a,noise(d,118,550)*(1+.27*np.sin(x*42))*envelope(x,.13,.16),v*.61,-.24)
for a in (54.67,82.38,91.51):
    add(a,noise(.36,71,171)*np.exp(-11*axis(.36)),.084,-.16)
for k,h in enumerate([343,740,1047,1518,3155]):
    t=axis(1.14)
    add(178.86,noise(1.14,h,h*1.8)*envelope(t,.21,.062)*(1+.15*np.sin(47*t)),.018/(1+.24*k),-.07+.15*(k%2))
for a in (179.08,179.23,179.34,179.66,179.75):
    t=axis(.091)
    add(a,noise(.091,980,2900)*np.exp(-51*t),.033,.16)
# The recorder plays different windows of one track. Repeating the *same*
# breath across the two chimes matters more than dialogue explaining it.
sn=np.frombuffer(subprocess.check_output('ffmpeg -v error -i mix/snore.flac -f f32le -ar 24000 -ac 1 -'.split()),'<f4')
def breath(when,src,d,vol):
    x=sn[round(src*sr):round((src+d)*sr)].copy()
    x/=max(abs(x))
    x*=envelope(np.arange(len(x))/sr,.057,.131)
    add(when,x,vol,.05)
studio=out
out=np.zeros((sr*17,2),np.float32)
for a,x,d,g in [(.06,.13,2.42,.315),(3.47,3.4,1.93,.093),(6.97,7.14,1.89,.297),
                 (10.24,10.17,1.9,.106),(12.53,0,2.49,.30)]:
    breath(a,x,d,g)
for a in (3.2,9.72,14.6):
    swish(a,.6,.012,.04)
motor(8.51,14.02,False)
crunch(14.99,1.04)
crunch(15.92,.97)
def phone(w):
    # Low cut and a little saturation for small phone speakers.
    x=sosfilt(butter(2,[179,4190],fs=sr,btype='bandpass',output='sos'),w)
    return np.tanh(x*3.3)*.44
recording=phone(out.mean(axis=1))
out=studio
for a,left,right,pan in [(55.98,0,14.74,.21),(147.47,11.35,15.73,.23),(165.19,15.73,16.76,.23)]:
    x=recording[round(sr*left):round(sr*right)].copy()
    x*=envelope(np.arange(len(x))/sr,.036,.056)
    add(a,x,1.09,pan)
    add(a+.053,x,.14,-pan)
    add(a,noise((len(x)+.1)/sr,710,4130),.0017,.12)
motor(109.69,121.96,True)
motor(132.64,138.15,False)

# The four unpaid days have a four-note question. Never play it across the
# experiment, either playback, the admission, or the very last answer.
for i,(a,unit,k,seq) in enumerate([
 (2.63,.24,0,[50,57,60,61]),(6.86,.23,0,[62,57,53,50]),
 (9.38,.37,-2,[52,55,59,64,62,59]),(12.49,.32,0,[50,57,60,61]),
 (17.26,.4,0,[62,-1,-1,69]),(20.92,.32,0,[57,55,52,48]),(28.45,.17,-2,[52,59,64]),
 (30.45,.35,0,[50,57,60,61]),(34.86,.27,0,[62,65,69]),(37.13,.28,0,[50,53,57,61]),
 (40.58,.2,5,[50,57,60,61]),(43.04,.24,0,[50,57,60,62,65,69]),
 (45.96,.24,0,[50,-1,57,62,60,57,60,63]),(48.67,.26,5,[45,52,55,59]),
 (51.38,.22,0,[69,65,62,57,53,50]),(58.14,.22,0,[50,45]),
 (73.31,.27,0,[62,58,55,52]),(77.0,.31,0,[52,57,58,61]),
 (80.17,.29,0,[52,57,58,61]),(83.81,.17,0,[50,57,60,62,65,69]),
 (87.61,.18,0,[50,-1,45]),(90.43,.34,0,[50,57,60,61]),
 (94.23,.35,0,[50,57,60,62]),(96.65,.31,0,[50,53,57,62,65,62]),
 (99.87,.27,0,[58,62,64,65]),(103.83,.24,0,[57,61,64,67]),
 (106.16,.37,0,[57,-1,64]),(124.36,.29,0,[52,55,58,61]),
 (128.27,.27,0,[50,57,62,65,67,69]),(139.48,.23,0,[50,57,60,62,65]),
 (142.12,.27,5,[45,52,55,57]),(156.25,.23,0,[50,57,60,62]),
 (160.19,.27,0,[62,66,69,74,73,74]),(174.88,.34,0,[50,57,60,61])]):
    for j,n in enumerate(seq):
        if n<0:continue
        pluck(a+unit*(j+.079*(j%2)),n+k,.55+unit,.027+(.011 if j==0 else 0),.34*np.cos(i*1.5))
        if j in [0,4,8]:pluck(a+unit*j,seq[0]+k-12,1.14,.04,-.28)
for n in (38,50,57,62,66):pluck(178.69,n,.93,.044,-.07)
for delay,strength in [(.022,.094),(.057,.069),(.119,.022)]:
    n=int(delay*sr);out[n:]+=out[:-n,::-1]*strength
out[-1440:]*=np.linspace(1,0,1440)[:,None]
assert abs(out).max()<.98
wavfile.write(b/'score.wav',sr,(out*32767).astype('int16'))

# Render the handset's display from the diegetic signal alone.
display=np.zeros(26*sr)
display[:len(recording)]=recording
r,bus=wavfile.read(b/'voices.wav')
assert r==16000
for i,pan in enumerate([-.126,.128]):
    dry=resample_poly(bus[:,i].astype(np.float32)/32768,3,2)
    if not i:
        # Turn a voiced interjection into a hush, without moving its caption.
        x=axis(.415)
        ix=round(68.68*sr)
        dry[ix:ix+len(x)]*=.12
        add(68.68,noise(.415,1890,6130)*envelope(x,.054,.111),.052,-.116)
        add(68.68,noise(.415,1180,2630)*envelope(x,.051,.133),.018,-.11)
    region=slice(round(165.9*sr),round(174.49*sr))
    clip=dry[region].copy()
    if not i:
        # Slightly sleepy, with the very highest frequencies rolled off.
        clip=sosfilt(butter(2,2640,fs=sr,output='sos'),clip)
    tape=phone(clip)*.87
    idx=round((15.73+165.9-165.19)*sr)
    display[idx:idx+len(tape)]+=tape
    dry[region]=0
    add(165.9,tape,.92,.21)
    add(165.964,tape,.097,-.29)
    add(0,dry,.81,pan)
    add(.022,dry,.063,-pan)
    add(.049,dry,.034,-pan)
    add(.077,dry,.018,pan)
# RMS bars every 10 ms; adjust contrast for a small screen.
bars=np.sqrt(np.mean(display.reshape(-1,240)**2,axis=1))
bars=np.minimum(1,np.power(bars/.178,.61))
Path('mix/wave.h').write_text('static constexpr float phoneRMS[]={\n'+
    '\n'.join(','.join(f'{v:.5f}f' for v in bars[i:i+12])+',' for i in range(0,len(bars),12))+'\n};\n')
out[-1152:]*=np.linspace(1,0,1152)[:,None]
print('peak',np.max(abs(out)),'rms',np.mean(out**2)**.5)
assert np.isfinite(out).all() and out.shape==(180*sr,2)
wavfile.write(b/'mix.wav',sr,(np.clip(out,-.89,.89)*32767).astype('int16'))

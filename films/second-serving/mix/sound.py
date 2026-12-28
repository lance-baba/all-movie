"""Kitchen room tone, original pizzicato score and synchronous practical effects."""
from pathlib import Path
import numpy as np,os
from scipy.io import wavfile
from scipy.signal import butter,sosfilt,resample_poly
b=Path(os.environ['B'])
rng=np.random.default_rng(2065)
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
out=np.zeros((sr*540,2),np.float32)
def add(start,x,amt=1,pan=0):
    ix=round(sr*start);n=min(len(x),len(out)-ix)
    if n<=0:return
    out[ix:ix+n,0]+=x[:n]*amt*np.sqrt(1-pan)
    out[ix:ix+n,1]+=x[:n]*amt*np.sqrt(1+pan)
for t in range(0,540,6):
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
for sec in (10.58,64.96,80.81,87.92,133.45,177.48,186.65,206.39,232.44,242.28,244.54,301.39,317.53,324.77,347.8,353.38,384.13,400.96,427.35,441.68):
    thud(sec,-.16 if sec<230 else .13)
for sec in (3.1,59.79,81.31,99,113.51,127.15,141.08,172.77,184.44,192.06,227.13,286.77,313.58,319.2,344.96,349.25,369.13,396.04,423.07):
    clink(sec,.09,877,.042)
for sec in (100.57,101.34,102.04,102.79,103.69):
    d=.29
    t=axis(d)
    add(sec-.18,noise(d,1050,3400)*envelope(t,.09,.17),.016,-.24)
    add(sec-.18,tone(421,d)*envelope(t,.12,.19),.016,-.24)
for sec in (124.11,312.12):
    clink(sec,-.17,1180,.094)
    t=axis(1.28)
    add(sec+.04,noise(1.28,2000,7600)*envelope(t,.045)*np.exp(-3.8*t),.088,-.1)
    add(sec+.045,noise(1.28,360,1400)*envelope(t,.02)*np.exp(-6*t),.057,-.16)
for offset,level in [(0,1),(.055,.86),(.116,.47),(.26,.68),(.383,.29),(.5,.26),(.69,.36),(.92,.14)]:
    t=axis(.124)
    add(154.36+offset,noise(.124,rng.uniform(530,2100),8300)*np.exp(-37*t),.095*level,.32)
    add(154.383+offset,noise(.124,290,780)*np.exp(-20*t),.059*level,.29)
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
    add(start,(y+.47*z)*(1+.12*np.sin(t*91))*envelope(t,.15,.16),.035,-.07)
    if leak:add(start,noise(d,2600,8000)*envelope(t,.5,.12),.011,.12)
    clink(end,.04,595,.075)
    if not leak:
        for delay,h in [(.061,989),(.202,1320)]:
            add(end+delay,tone(h,.19)*envelope(axis(.19),.006,.1),.047,.05)
motor(210.07,223.69,False)
motor(355.52,367.97,True)
motor(385.27,392.18,False)
for t in [13.2,34,60.2,74.8,105,135.9,150,158,187.2,198,229,260.8,277,290.7,326,358.3,373.5,380.7,417.6,432.9,465.5,478,490.6,501,519.35,533.7]:
    x=axis(.42)
    add(t,noise(.42,350,2300)*np.sin(np.pi*x/.42)**2,.0064,.19)
def pluck(a,n,d,vol,pan):
    hz=440*2**((n-69)/12)
    t=axis(d)
    x=np.sin(2*np.pi*hz*t+.033*np.sin(31*t))
    x+=.43*np.sin(2.003*2*np.pi*hz*t)*np.exp(-4*t)
    x+=.24*np.sin(3.007*2*np.pi*hz*t)*np.exp(-8*t)
    x+=.12*np.sin(5.004*2*np.pi*hz*t)*np.exp(-18*t)
    add(a,x*envelope(t,.008,.11)*np.exp(-t*3.4/d),vol,pan)
# Motif answers come only at scene and dialogue turns. Clear the effect windows.
cues=[
(0,.275,0,[50,53,57,60,64,-1,62,57,53]),(9.4,.28,0,[69,68,64,-1,50]),(20.64,.22,5,[57,60,64,66,69]),
(28.4,.31,-2,[50,57,60,59,57,-1,50,62]),(36.97,.19,0,[62,57,53,50]),(48,.3,3,[48,52,55,60]),
(67.7,.33,0,[45,52,56,60,62,-1,57]),(77.88,.21,2,[69,67,65,62]),(88.55,.32,0,[55,-1,62,65,64,62,58]),
(96.45,.3,0,[50,53,57,60,64]),(107.8,.19,-1,[65,62,60,57,55,53,50]),(130.4,.3,2,[50,57,60,65,69]),
(145.2,.37,5,[48,55,58,60,63,62,60]),(157.37,.27,0,[50,64,65,67,69,62]),(167.3,.31,0,[53,57,60,65,64,60]),
(180.9,.28,0,[62,64,67,69]),(192.2,.285,2,[48,55,60,64,67,71,72,-1,67,64]),(203.4,.38,-2,[62,65,67,72]),
(229.9,.265,0,[50,57,62,65,69,74]),(248.2,.42,-2,[60,64,67,69,68]),(257.3,.23,0,[67,64,60,57]),
(264,.31,3,[45,52,57,60,64]),(274.23,.225,0,[53,52,50]),(281.3,.3,3,[62,60,57,54,53,52]),
(291.7,.38,0,[50,57,60,64,63,60,57,53]),(303.2,.19,0,[72,68,64,60,57]),(317.7,.26,7,[45,52,57,60]),
(331.4,.315,2,[53,57,60,63,67]),(335.7,.171,0,[69,65,62,60,57]),(345.1,.29,0,[50,53,57,60,64,62,57]),
(371.24,.34,-2,[50,57,60,64,67]),(380.25,.3,0,[64,65,67]),(395.35,.32,2,[48,55,60,64,67,72]),(405.1,.32,0,[45,52,57,60]),
(413,.31,0,[50,53,57,62]),(420.77,.3,2,[50,53,57,62]),(425.3,.3,5,[50,53,57,62]),(430.3,.27,0,[74,69,65,62,57,53,50]),
(442,.245,3,[45,52,57,60,64,67,69]),(454.2,.22,0,[53,57,60,63,64,65]),(466.25,.38,-2,[50,57,60,65,64,60]),
(479.73,.37,-2,[69,65,61]),(485.38,.19,0,[64,60,57,53,50]),(492.7,.32,0,[45,52,57,60,63,62,60]),
(507.7,.36,0,[53,60,64,65,67,72]),(515.54,.28,3,[65,64,62,57]),(523.47,.26,2,[50,57,60,62,64,65,67]),
(532.23,.29,0,[50,53,57,60,64]),(539.13,.116,0,[57,60,64,69,74])]
for i,(a,g,k,seq) in enumerate(cues):
    for j,n in enumerate(seq):
        if n<0:continue
        pluck(a+g*(j+.12*(j%2)),n+k,.7+g,.029+(.013 if j==0 else 0),.44*np.cos(i*1.4))
        if j in [0,4,8]:pluck(a+g*j,seq[0]+k-12,1.4,.041,-.28)
for delay,strength in [(.022,.11),(.053,.074),(.137,.029)]:
    n=int(delay*sr);out[n:]+=out[:-n,::-1]*strength
out[-3600:]*=np.linspace(1,0,3600)[:,None]
wavfile.write(b/'score.wav',sr,(np.clip(out,-1,1)*32767).astype('int16'))
r,bus=wavfile.read(b/'voices.wav')
for i,pan in enumerate([-.135,.135]):
    dry=resample_poly(bus[:,i].astype(np.float32)/32768,3,2)
    add(0,dry,.805,pan)
    add(.025,dry,.06,-pan)
    add(.049,dry,.041,-pan)
    add(.08,dry,.021,pan)
print('peak',np.max(abs(out)),'rms',np.mean(out**2)**.5)
wavfile.write(b/'mix.wav',sr,(np.clip(out,-.98,.98)*32767).astype('int16'))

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
out=np.zeros((sr*300,2),np.float32)
def add(start,x,amt=1,pan=0):
    ix=round(sr*start);n=min(len(x),len(out)-ix)
    if n<=0:return
    out[ix:ix+n,0]+=x[:n]*amt*np.sqrt(1-pan)
    out[ix:ix+n,1]+=x[:n]*amt*np.sqrt(1+pan)
for t in range(0,300,6):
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
def crunch(a,gain=1):
    for offset,level in [(0,1),(.029,.52),(.091,.61),(.17,.44),(.32,.41),(.4,.18),(.58,.22)]:
        t=axis(.129)
        add(a+offset,noise(.129,rng.uniform(560,2100),8480)*np.exp(-38*t),.091*level*gain,.25)
        add(a+offset+.008,noise(.129,280,720)*np.exp(-23*t),.061*level*gain,.22)
def tv_music(a,d):
    for i,n in enumerate([52,57,61,64,59,62,55,52,54,59,62,59,55,51,55,61]):
        if i*.67>d:break
        t=axis(.69)
        v=tone(440*2**((n-69)/12),.69)*envelope(t,.17,.23)
        add(a+i*.67,v,.009,.64)
        add(a+i*.67+.073,v,.005,-.31)
    t=axis(d)
    add(a,noise(d,600,3700)*envelope(t,.2,.48),.0028,.55)
tv_music(.03,16.9)
tv_music(136,12.34)
tv_music(257.7,10.5)


crunch(2.94,1.13)

crunch(16.92,.66)
for a in [265.11,265.84,266.56,267.26,268,268.72]:crunch(a,.56)
crunch(274.54,.83)
crunch(276.687,1.34)
for a,p,h in [(15.33,.07,540),(16.95,.27,768),(36.19,-.17,750),(39,.18,990),(50,-.09,655),(59.91,.15,613),(71.1,-.38,740),(83.31,.19,501),(112,.18,622),(128.04,-.15,445),(142.65,.04,1000),(162.03,-.21,780),(164.6,-.19,941),(166.15,-.26,469),(193.71,-.05,660),(199.82,-.08,1160),(221.11,.05,697),(241.87,-.02,820),(258.3,.06,889),(262.4,.01,1102),(294.23,.23,696)]:
    clink(a,p,h,.061)
for a in [41.4,62.85,148.44,158.4,166.3,171.95,205.26,219.33,256.16]:thud(a)
# Footfalls are in the same order and cadence as the stance planner.
for a,z,n,side,gain in [(18.4,21.54,5,-.4,.033),(24.53,27.42,5,.4,.032),(28.34,31.9,5,-.25,.027),
 (65.3,68.54,6,.36,.032),(75.27,79.08,8,-.6,.041),(87.5,92.1,9,.41,.035),(93.24,97.59,8,.48,.041),
 (155.06,157.68,5,-.3,.043),(284.6,288.2,6,.43,.04),(285.23,288.87,6,.33,.026)]:
    steps(a+.09,z,(z-a)/n,side,gain)
for a,d,v in [(104.8,.56,.016),(105.55,.62,.026),(106.03,.37,.02),(106.59,.69,.016),(116.17,.7,.019),(117.02,1.35,.034),(118.73,.87,.024),(120.25,1.44,.027),(122.33,.87,.02),(124.02,.76,.012),(124.9,.75,.022),(126.39,.57,.017),(153.92,.88,.025)]:
    swish(a,d,v,-.37)
    x=axis(d)
    add(a,noise(d,118,550)*(1+.29*np.sin(x*42))*envelope(x,.13,.16),v*.48,-.32)
for a,g in [(34.5,.01),(54.8,.008),(68.23,.01),(101.2,.011),(146.9,.024),(154.02,.021),(193,.011),(200,.017),(241.08,.012),(264.42,.011),(284.4,.023),(291.8,.013)]:
    swish(a,.59,g,-.19)
for a in (106.03,124.27,148.34,154.02):
    add(a,noise(.36,71,170)*np.exp(-11*axis(.36)),.085,-.27)
for a,h in [(18.12,930),(18.27,1243),(283.62,930),(283.77,1243)]:
    add(a,tone(h,.42)*np.exp(-8*axis(.42))*envelope(axis(.42),.003),.067,.19)
for a,d in [(284.32,.17),(284.61,.17)]:
    x=axis(d)
    add(a,sum(tone(n,d) for n in (353,444,706,888))*envelope(x,.024,.088),.022,-.56)
for a in (257.94,261.33):
    t=axis(.72)
    add(a,noise(.72,2600,8800)*np.exp(-6*t)*envelope(t,.016),.061,-.12)
    clink(a,-.06,645,.085)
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
def alert(a,pan,v):
    for i,h in enumerate((925,1390)):
        x=axis(.38)
        add(a+i*.141,(tone(h,.38)+tone(2*h,.38)*.18)*np.exp(-9*x)*envelope(x,.008,.046),v,pan)
    for k in range(2):
        x=axis(.162)
        add(a+.16*k,(tone(118,.162)+.29*tone(236,.162)+.3*noise(.162,70,261))*envelope(x,.018,.087),v*.75,pan)
for a,pan,vol in [(27.84,.27,.044),(89.44,-.51,.031),(91.75,-.36,.035),(98.34,.27,.059),(110.11,.22,.04),(125.53,.26,.031),(286.01,.33,.036)]:
    alert(a,pan,vol)
# Act two ends when the pump drops in pitch.
motor(140.22,144.65,True)
motor(175.39,192.25,True)
motor(206.55,215.98,False)
def pluck(a,n,d,vol,pan):
    hz=440*2**((n-69)/12)
    t=axis(d)
    x=np.sin(2*np.pi*hz*t+.033*np.sin(31*t))
    x+=.43*np.sin(2.003*2*np.pi*hz*t)*np.exp(-4*t)
    x+=.24*np.sin(3.007*2*np.pi*hz*t)*np.exp(-8*t)
    x+=.12*np.sin(5.004*2*np.pi*hz*t)*np.exp(-18*t)
    add(a,x*envelope(t,.008,.11)*np.exp(-t*3.4/d),vol,pan)
# The three-note question returns with a changed answer at the basket.
cues=[
(4.08,.28,0,[50,53,57,-1,64]),(12.22,.31,-2,[60,57,53,50]),(17.31,.17,0,[50,53,57,62]),
(19.3,.26,5,[45,-1,52,55,59,-1,57]),(27.1,.23,0,[50,53,57,-1,65,64,62]),
(32.4,.4,0,[57,60,64,69,67,64]),(37.25,.36,-2,[65,64,60,57]),(43.59,.21,0,[62,57,53,50]),
(48.22,.33,3,[50,57,60,59,57]),(57.34,.16,0,[53,57,60,64,67]),(64.55,.27,0,[50,53,57,-1,64]),
(68.3,.27,5,[50,-1,57,60,64,62,57]),(73.11,.3,1,[50,53,57,61]),(77.68,.26,2,[48,52,55,60,62,64]),
(83.72,.26,0,[62,60,57,54,53]),(90.27,.38,2,[45,52,55,57]),(95.6,.29,0,[50,53,57,64]),
(103.27,.22,3,[50,53,57,62]),(108.4,.33,0,[57,59,60,63,64,69]),(115.17,.39,1,[50,53,57,62]),
(121.31,.29,-2,[57,60,64,-1,67,66]),(126.6,.33,5,[45,52,55,59,60,64]),(136.16,.27,0,[50,53,57,64]),
(145.45,.18,0,[65,62,57,53]),(151.7,.35,3,[57,60,62,65]),(157.5,.285,0,[48,55,60,62,64,67]),
(166.8,.31,0,[50,57,62,65,69,67,65,62]),(183.5,.28,3,[57,60,64,63,62]),
(193.97,.35,-2,[50,53,57,64]),(200.32,.2,5,[57,60,64,69]),(217.27,.29,2,[48,55,60,64,67,72]),
(222.78,.39,0,[50,53,57,-1,64]),(230.91,.24,0,[65,62,60,57]),(237.91,.33,0,[48,52,55,60,64]),
(244.15,.33,-2,[53,57,60,64]),(248.67,.23,0,[69,67,65]),(252.83,.23,0,[69,67,63]),
(257.24,.25,0,[50,53,57,64]),(261.4,.26,2,[50,53,57,64]),(270.48,.33,0,[57,60,64]),
(276.72,.36,0,[50,53,57]),(282.94,.17,-1,[69,67,64,60,57]),(286.56,.18,5,[50,53,57,64]),
(290.88,.15,0,[50,57,65])]
for i,(a,g,k,seq) in enumerate(cues):
    for j,n in enumerate(seq):
        if n<0:continue
        pluck(a+g*(j+.12*(j%2)),n+k,.7+g,.029+(.013 if j==0 else 0),.44*np.cos(i*1.4))
        if j in [0,4,8]:pluck(a+g*j,seq[0]+k-12,1.4,.041,-.28)
# A new short comic ballet in D minor. Heel lifts use a 1.15 second period.
for bar in range(7):
    base=291.56+1.15*bar
    bass=[50,50,55,53,45,45,50][bar]
    pat=[[69,74,77,76],[74,72,70,69],[67,70,74,72],[69,65,64,62],[64,67,70,69],[69,73,76,73],[74,69,77,74]][bar]
    for i,n in enumerate(pat):
        a=base+.2875*i
        vol=.074 if a<297.31 else .036
        if i%2==0:
            pluck(a,bass-12,.52,vol,-.19)
            pluck(a,bass,.34,vol*.6,-.19)
            thud(a+.036)
            swish(a+.028,.31,.009,.37)
        else:pluck(a,bass+7,.21,vol*.68,-.29)
        h=440*2**((n-69)/12)
        x=axis(.255)
        wave=sum(tone(k*h,.255)*c for k,c in [(1,1),(2,.15),(3,.31),(4,.045),(5,.1)])
        add(a,wave*envelope(x,.033,.063),vol*.72,.27)
        pluck(a,n,.35,vol*.53,.1)
for n in (50,57,62,65,74):pluck(299.61,n,.49,.055,.07)
for delay,strength in [(.022,.11),(.053,.074),(.137,.029)]:
    n=int(delay*sr);out[n:]+=out[:-n,::-1]*strength
out[-3600:]*=np.linspace(1,0,3600)[:,None]
wavfile.write(b/'score.wav',sr,(np.clip(out,-1,1)*32767).astype('int16'))
r,bus=wavfile.read(b/'voices.wav')
for i,pan in enumerate([-.126,.128]):
    dry=resample_poly(bus[:,i].astype(np.float32)/32768,3,2)
    for first,last in ([(5,16),(65,77),(88,99),(114,118),(296,300)] if i else [(18,24),(71,75),(79,83),(259,266)]):
        region=slice(first*sr,last*sr)
        dry[region]=sosfilt(butter(2,3680,fs=sr,output='sos'),dry[region])*.81
        add(first+.061,dry[region],.114,pan*3)
    if not i:
        region=slice(round(28.31*sr),round(33.45*sr))
        x=dry[region].copy()
        filtered=sosfilt(butter(2,[336,3390],fs=sr,btype="bandpass",output="sos"),x)
        dry[region]=np.tanh(filtered*2.4)*.54
        add(28.36,dry[region],.151,.27)
    add(0,dry,.81,pan)
    add(.022,dry,.063,-pan)
    add(.049,dry,.034,-pan)
    add(.077,dry,.018,pan)
out[-2600:]*=np.linspace(1,0,2600)[:,None]
print('peak',np.max(abs(out)),'rms',np.mean(out**2)**.5)
wavfile.write(b/'mix.wav',sr,(np.clip(out,-.89,.89)*32767).astype('int16'))

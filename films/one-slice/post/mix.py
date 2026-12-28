"""Original score, contact sounds and near/far placement. Offline 24 kHz synthesis."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from dialogue import b,lines,R,np,signal,wavfile
tau=2*np.pi
rng=np.random.default_rng(17)
N=180*R
speech,music,fx,room=[np.zeros((N,2)) for _ in range(4)]
def seconds(d): return np.arange(round(d*R))/R
def put(track,start,x,gain=1,pan=0):
    j=round(start*R)
    n=min(len(x),N-j)
    p=np.clip(pan,-.99,.99)*np.pi/4+np.pi/4
    track[j:j+n]+=x[:n,None]*gain*np.array([np.cos(p),np.sin(p)])/0.7071
def band(t,lo,hi):
    x=signal.sosfilt(signal.butter(2,[lo,hi],btype='bandpass',fs=R,output='sos'),rng.standard_normal(len(t)))
    return x/(np.std(x)+1e-7)
def env(t,attack=.01,tail=.023):
    return np.minimum(t/attack,1).clip(0,1)*np.minimum((t[-1]-t)/tail,1).clip(0,1)
# Very short early reflections from cabinets, below the action.
for i,start,end,who,text,v in lines:
    p=-.14 if who=='M' else .135
    put(speech,start,v,.96,p)
    for dt,m in [(.022,.069),(.038,.045),(.076,.028),(.103,.021)]:
        put(speech,start+dt,v,m,-p*2)
t=seconds(180)
for p in (-.63,.58):
    put(room,0,.006*band(t,62,193)+.0023*band(t,420,3150),.54,p)
put(room,0,np.sin(tau*t*97.6)+.4*np.sin(tau*t*196),.0035,0)
def touch(s,f=900,g=.08,p=0,kind='metal'):
    partials={'metal':[(1,.94,.054),(1.78,.51,.048),(3.69,.45,.032),(5.3,.36,.024)],
              'wood':[(1,1,.029),(2.42,.61,.03),(3.86,.36,.018),(4.92,.12,.013)],
              'plastic':[(1,1,.021),(1.42,.4,.03),(2.17,.68,.016),(4.38,.43,.008)]}[kind]
    t=seconds(.45)
    x=sum(np.sin(tau*(t*f*r+.05*np.exp(-t*130)))*a*np.exp(-t/d) for r,a,d in partials if r*f<10600)
    x+=.52*band(t,530,6200)*np.exp(-t/.008)
    put(fx,s,x*env(t,.00053),g,p)
def rub(s,d,g,p,lo=340,hi=2800,hz=17,texture=1):
    t=seconds(d)
    e=np.sin(np.pi*t/d)**.78
    x=(band(t,lo,hi)*.68+band(t,lo*.29,lo)*.46)
    # Small changes in contact pressure; deliberately non-periodic.
    rng_wave=np.interp(t,np.arange(0,d+.125,.125),rng.uniform(.36,1.18,len(np.arange(0,d+.125,.125))))
    flutter=rng_wave*(.89+.065*np.sin(tau*hz*t+.5*np.sin(t*23))+.045*np.cos(tau*3.23*hz*t))**texture
    put(fx,s,x*e*flutter,g*.57,p)
def glide(s,d,keys,g,p):
    t=seconds(d); f=np.interp(t/d,np.linspace(0,1,len(keys)),keys)
    phase=tau*np.cumsum(f)/R
    x=np.sin(phase)+.29*np.sin(phase*2)+.08*np.sin(phase*3.0)
    put(fx,s,x*env(t,.026,.039)*np.sin(np.pi*t/d)**.53,g,p)
def pluck(s,key,g=.036,d=.72,p=0,bell=False):
    t=seconds(d)
    f=440*2**((key-69)/12)
    ph=tau*f*t
    harm=[(1,1),(2.005,.22),(3.013,.11),(4.017,.078)] if not bell else [(1,1),(2.767,.33),(4.16,.095)]
    x=sum(np.sin(ph*a+.16*np.exp(-t*80))*v*np.exp(-t*(3.8+.83*a)/d) for a,v in harm)
    x+=.045*band(t,640,5100)*np.exp(-t*90)
    put(music,s,x*env(t,.004,.024),g,p)
def phrase(start,keys,step=.3,g=.035):
    for j,n in enumerate(keys):
        if n:
            pluck(start+j*step,n,g*(.74 if j%2 else 1.),.81 if n>53 else .95,.21 if j%3 else -.26)
# Fruit and crockery. Offset the wooden vibration from the sharper plate sound.
def plate(s,p,g=1):
    touch(s,213,.061*g,p,'wood')
    touch(s+.011,1350 if p<0 else 1546,.041*g,p)
for s,p in [(.27,-.26),(8.77,.34),(13.26,.32),(19.63,-.27),(28.71,-.28),(38.3,0),(45.74,-.29),(69.42,.31),(118.51,-.25),(175.02,.29)]:
    plate(s,p,.52);rub(s,.35,.038,p,220,2300)
for s,p in [(6.43,-.3),(10.94,.32),(17.42,.31),(24.1,-.27),(36.36,-.28),(42.79,0),(51.23,-.27),(100.24,.34),(171.67,.25)]:
    plate(s,p)
for s,d,p in [(1,.22,-.31),(14.3,.6,.05),(15.03,.25,0),(20.68,.51,-.1),(30.23,.39,-.23),(39.13,.31,0),(50.88,1.54,.46),(58.56,.41,-.31),(72.05,.4,.14),(120.1,.56,0),(152.24,1.1,.11),(170.4,.8,.25),(178.02,.68,-.04)]:
    rub(s,d,.048 if s==30.23 else .03,p,210,2700)
rub(52.34,1.78,.041,.29,110,680)
touch(54.04,130,.135,.05,'wood');touch(54.074,537,.084,.05);touch(54.146,1306,.054,-.08)
for s,d in [(61.22,.57),(62.23,.62)]:
    rub(s,d,.061,.04,100,840,12,3)
    glide(s+.072,d*.71,[378,491,440,267],.045,-.05)
touch(61.83,213,.051,0,'wood')
rub(65.33,.33,.048,0)
glide(65.51,.23,[570,282,128],.069,0)
touch(65.697,136,.09,0,'plastic');touch(65.72,834,.088,0)
for s in (74.94,124.24):
    rub(s-.27,.37,.064,-.03,970,5500,21,3)
    touch(s+.04,389,.079,0,'wood');touch(s+.06,946,.053,.04)
for s in (98.84,148.43):
    rub(s,.41,.046,.18,800,3900)
    glide(s+.09,.19,[160,309,332],.044,.12)
    touch(s+.23,913,.037,.04)
rub(101.38,1.02,.064,-.22,285,2221,23,3)
for j in range(17):
    touch(101.46+.05*j,900-4*j,.015,-.1-j*.012,'plastic')
touch(102.37,270,.086,-.22,'wood');touch(102.39,985,.067,-.21)
rub(106.12,.76,.036,.09)
touch(106.86,568,.092,.1);touch(106.907,1380,.091,.12)
# Invert the trapezoidal crank curve in timing.h to find a given tooth and turn.
def machine(segments,red):
    total=0
    for a,b1,r,n in segments:
        l=b1-a
        def at(k):
            v=(l-r)*(k-total)/n
            if v<r/2:return a+np.sqrt(max(0,2*r*v))
            if v>l-1.5*r:return b1-np.sqrt(max(0,2*r*(l-r-v)))
            return a+v+.5*r
        for k in np.arange(.095,18,.25):
            if not total<=k<total+n:continue
            s=at(k);d=at(min(total+n,k+.25))-s
            p=-.31+.011*k
            major=k%1<.2
            touch(s,503+rng.integers(50),.031 if major else .014,p,'plastic')
            if major:
                touch(s+.018,1200,.014,p)
                glide(s,.16,[259,235,284],.012,p)
            if 1.5<k<17.65:
                g=.027+.021*np.sin(np.pi*k/18)
                rub(s-.02,d+.065,g,.07,1070,6760,24,1.7)
                if red:rub(s,d+.05,g*.79,.14,540,2710,12,4)
                if k%2<.24:touch(s+.17,335,.018,.11,'wood')
        total+=n
    touch(b1-.015,295,.062,0,'wood');touch(b1+.02,1353,.045,0)
machine([(80.95,89.01,.46,10.7),(89.07,92.33,.36,2.8),(92.71,96.36,.44,4.5)],False)
machine([(129.22,133.66,.36,4.65),(134.11,146.22,.61,13.35)],True)
for s,d,g in [(154.12,.59,.029),(155.16,.79,.046),(158.36,.58,.016),(161.07,.47,.026),(166.1,.61,.015)]:
    rub(s,d,g*1.2,.08,1020,5040)
    glide(s,d,[177,278,359,427],g,.05)
for s in (155.96,161.51):
    glide(s,.59,[331,214,345,253,302,260,276],.033,0)
glide(169.48,.75,[305,257,155],.022,.21)
touch(178.64,237,.083,-.16,'wood')
# Pizzicato dialogue between a low and a high voice. Silence for the bargain,
# the click of the cutter and the first instant of the reveal.
def motif(s,root,beat=.302,answer=False,g=.035):
    notes=[0,19,24,26,0,27,0,19,0,12,0,0] if not answer else [12,0,27,26,0,24,19,0,17,0,15,0]
    phrase(s,[root+k if k or (not j and not answer) else 0 for j,k in enumerate(notes)],beat,g)
    for j,k in [(3,15),(7,10),(10,7)]:
        pluck(s+beat*(j+.04),root+k,g*.55,1.23,-.34)
for j,(s,n) in enumerate([(0,48),(4.1,48),(8.5,43),(13.1,45),(18.86,48),(23.11,43),(30.82,45),(34.78,45),(39.15,48),(44.3,43),(49.93,48),(55.71,48),(59.43,43),(63.53,45),(68.44,48),(72.18,48),(81.15,43),(85.23,43),(92.18,45),(96.84,48),(101.17,43),(108.23,45),(113.46,48),(118.54,48),(123.08,43),(129.36,48),(133.96,50),(138.39,52),(142.63,53),(148.13,55),(156.27,48),(160.24,48),(164.9,43),(169.66,45),(174.86,48)]):
    motif(s,n,.273 if 80<s<97 or 128<s<150 else .304,j%2,.028 if 80<s<97 or 128<s<150 else .034)
for s in (27.61,54.36,65.84,75.52,106.98,146.55,155.87,171.83):
    for j,n in enumerate([72,79,84]):pluck(s+j*.088,n,.024,.92,.14,True)
phrase(77.88,[53,0,51,0,48],.21)
phrase(178.46,[60,67,72,75],.16,.049)
for n in (48,55,63,72):pluck(179.18,n,.036,.78,.1)
# Early reflections and ducking follow dialogue automatically.
for dt,g in [(.023,.06),(.049,.042),(.073,.027)]:
    n=round(dt*R)
    room[n:]+=g*(music[:-n,::-1]+fx[:-n,::-1])
from scipy.ndimage import uniform_filter1d
duck=1-.46*np.minimum(1,uniform_filter1d(np.abs(speech.mean(axis=1)),5593)*13)
bed=music*duck[:,None]+fx*(.78+.22*duck[:,None])+room
import subprocess as sp
sp.run(["ffmpeg","-loglevel","error","-y","-f","f32le","-ar",str(R),"-ac","2","-i","-","-c:a","aac","-b:a","128k","post/bed.m4a"],input=bed.astype("<f4").tobytes(),check=True)
mix=speech+bed
mix*=env(seconds(180),.025,.22)[:,None]
print('stereo peak',np.max(np.abs(mix)),'rms',np.std(mix))
wavfile.write(b/'mix.wav',R,(np.clip(mix,-.996,.996)*32767).astype('int16'))

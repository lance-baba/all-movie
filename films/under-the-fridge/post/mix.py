"""Original score, contact sounds and near/far placement. Offline 24 kHz synthesis."""
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from dialogue import b,lines,rate as R,voice,np,signal,wavfile
tau=2*np.pi
rng=np.random.default_rng(17)
N=45*R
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
for i,start,end,_ in lines:
    v=voice(i)
    p=.19 if i in (3,5) else -.084
    g=.83 if i in (3,5) else .96
    if i==9:v=signal.sosfilt(signal.butter(1,4900,fs=R,output="sos"),v)
    if i in (3,5):v=signal.sosfilt(signal.butter(2,5900,fs=R,output='sos'),v)
    put(speech,start,v,g,p)
    for dt,m in [(.022,.069),(.038,.045),(.076,.028),(.103,.021)]:
        put(speech,start+dt,v,g*m,-p*2)
t=seconds(45)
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
def cat(s,d,p,g,f):
    t=seconds(d)
    hz=np.interp(t/d,[0,.17,.34,.47,.73,.91,1],[.75,1.,1.31,1.29,.98,.79,.7])*f
    phase=tau*np.cumsum(hz*(1+.018*np.sin(47*t)))/R
    x=sum(np.sin(phase*k)*a for k,a in enumerate([0,.47,.59,.88,.46,.29,.19,.099,.047]))+.06*band(t,980,4450)
    put(fx,s,x*np.sin(np.pi*t/d)**.75*env(t,.037,.064),g,p)
# Hex nut sliding and skipping. Each successive contact decays.
touch(.04,1203,.058,-.41);rub(.28,1.4,.017,-.16,530,4500)
touch(1.58,1360,.071,-.18);touch(1.652,893,.039,-.18)
rub(1.98,.63,.017,.32,440,3700)
touch(2.61,285,.074,.3,'wood');touch(2.68,1532,.107,.07)
rub(2.64,2.23,.044,.11,530,4120,24,2)
for j,s in enumerate((2.73,2.84,3.01,3.19,3.43,3.72,4.04,4.43,4.83)):
    touch(s,1280+85*(j%3),.083*.94**j,.12+.22*np.sin(j*.47))
    touch(s+.016,410,.047*.95**j,.2,'wood')
cat(3.76,.59,.43,.043,516)
rub(5.18,1.14,.023,.37);touch(5.88,147,.052,.44,'wood')
touch(8.68,358,.084,-.32,'wood')
rub(8.75,2.54,.039,-.23,316,2173,9,2)
touch(10.05,623,.042,-.22,'wood');touch(11.45,919,.067,.013)
rub(11.86,.96,.047,.07,412,2890,31)
touch(12.09,1258,.11,.046);touch(12.74,1570,.083,.08)
rub(12.86,.68,.034,-.16);rub(13.68,.54,.032,-.18)
touch(14.21,448,.06,-.18,'wood');rub(14.68,1.79,.039,-.21,378,2133)
touch(16.57,437,.065,-.36,'wood');touch(16.66,272,.064,-.31,'wood')
for j in [0,.086,.28]:touch(17.63+j,785+j*1300,.047,-.39,'plastic')
rub(17.7,.99,.021,-.28,200,2500)
touch(18.956,1060,.062,-.18,'plastic')
glide(19.052,.108,[1150,1150],.034,-.19)
glide(19.181,.134,[1705,1705],.031,-.19)
rub(19.73,2.91,.024,-.16,231,1200,18,1.6)
for j in range(5):touch(20.28+.089*j,610,.022,-.23,'plastic')
rub(23.02,1.35,.021,-.3,178,980)
rub(24.73,3.09,.023,-.24,260,1480,13,2)
glide(27.62,.57,[296,422,387],.017,-.19);touch(28.22,1264,.064,-.16,'plastic')
glide(28.9,.42,[423,329,277],.015,-.05)
touch(29.386,647,.191,.03,'plastic');touch(29.43,1576,.112,.02);touch(29.48,1878,.043,.01)
touch(30.09,1428,.042,.06)
# The ratcheting sound grows as the probe leaves the cavity.
rub(30.92,6.76,.029,-.2,183,1160,15,1.42)
for j in range(56):
    s=31.37+j*.092+.071*np.sin(j*.18)
    touch(s,378+64*np.sin(j*.45),(.0015+.004*np.sin(np.pi*j/56)**.5),-.27+.003*j,'plastic')
cat(33.37,.68,.42,.022,419)
rub(35.25,2.17,.021,.2,421,2100)
touch(38.28,794,.069,.047,'plastic');touch(38.47,1367,.096,.01)
touch(38.55,1154,.061,.03);rub(38.7,1.15,.035,-.23)
touch(39.67,438,.066,-.3,'wood')
rub(39.92,1.23,.022,.25,520,3530)
touch(40.8,1480,.085,.006);touch(41.18,224,.078,.33,'wood')
cat(41.29,.58,.44,.047,542)
touch(43.65,1673,.046,-.09)
cat(44.14,.61,.34,.037,458)
# Pizzicato ostinato, played in short phrases with breathing room at each punchline.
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
phrase(.21,[50,69,73,76,0,69,0,65],.252)
phrase(2.82,[76,73,69,65,62,57,50],.265)
phrase(5.28,[43,0,62,66,0,68,69,62],.35,.029)
phrase(8.47,[45,0,64,69,0,64,70,69,62,0,65,69],.29)
phrase(12.03,[70,0,72,0,73,0,65,0,58,0,49],.291)
phrase(15.54,[45,0,62,64,0,67,69,0,73,0],.283,.027)
phrase(19.64,[50,65,69,72,0,65,69,0,72,74],.32)
for i,n in enumerate([74,78,81,86]):pluck(22.51+.107*i,n,.024,.98,.15,True)
phrase(23.31,[43,0,59,62,0,69,66,0],.3,.025)
phrase(25.79,[45,0,64,69,73,0,76,0,79],.295,.033)
for j,n in enumerate([74,81,86]):pluck(29.56+j*.093,n,.036,.97,.13,True)
phrase(30.59,[50,57,62,0,65,69,0,65,70,0,69,0,64,0,62,61,0,62],.33,.037)
phrase(36.67,[43,0,62,66,0,69,74,0,62],.32,.03)
phrase(39.68,[45,64,69,73,0,76,0,73,0,79],.232,.034)
phrase(42.48,[50,0,65,69,0,76,0,74],.265,.033)
for n in (50,57,65,74):pluck(44.53,n,.027,.45,.04)
# Early reflections and ducking follow dialogue automatically.
for dt,g in [(.023,.06),(.049,.042),(.073,.027)]:
    n=round(dt*R)
    room[n:]+=g*(music[:-n,::-1]+fx[:-n,::-1])
from scipy.ndimage import uniform_filter1d
duck=1-.46*np.minimum(1,uniform_filter1d(np.abs(speech.mean(axis=1)),5593)*13)
mix=speech+music*duck[:,None]+fx*(.78+.22*duck[:,None])+room
mix*=env(seconds(45),.025,.22)[:,None]
print('stereo peak',np.max(np.abs(mix)),'rms',np.std(mix))
wavfile.write(b/'mix.wav',R,(np.clip(mix,-.996,.996)*32767).astype('int16'))

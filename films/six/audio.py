"""Station ambience from the original procedural score, retimed to the new cut."""
import os,json,sys
from pathlib import Path
import numpy as np
from scipy.io import wavfile
from scipy import signal
here=Path(__file__).resolve().parent
d=Path(sys.argv[1]).resolve()
os.environ['D']=str(d)
# Keep the station Foley generator. Separate the stems before its original mix.
src=(here.parents[1]/'lab/qingling/sound.py').read_text().split('mix=air+train*')[0]
src=src.replace('t-5.975','t-4.975').replace('9.035-t','7.035-t')
stems={}
exec(compile(src,'qingling/sound.py','exec'),stems)
rate=48000
t=np.arange(20*rate)/rate
mix=np.zeros((len(t),2))
def place(at,samples,gain):
    i=int(at*rate)
    mix[i:i+len(samples)]+=samples*gain
def env(times):return np.interp(t,*zip(*times))
def rise(t):return np.clip(t,0,1)**2*(3-2*np.clip(t,0,1))
def sub(x):return x[:18*rate,None]
place(0,stems['air'],sub(env([(0,.46),(8,.55),(13,.2),(13.6,.07),(17,.15),(18,0)])))
place(0,stems['chime'][16*rate:],.083)
place(5,stems['inside'][6*rate:8*rate],.41)
place(2,stems['train'][:12*rate],sub(env([(0,.008),(5,.02),(8,.13),(10,.065),(11,.17),(11.52,0)]))[:12*rate])
# Station call chime, distant low strings, a held breath, two footsteps behind us.
rng=np.random.default_rng(123)
def note(at,hz,dur,gain,pan,decay):
    z=np.arange(round(rate*dur))/rate
    amp=rise(z/.015)*rise((dur-z)/.46)*np.exp(-z*decay)
    tone=sum(np.sin(2*np.pi*(hz*f*z+.006*np.sin(7*z)))*g for f,g in [(1,1),(2.004,.22),(3.02,.068)])
    place(at,(amp*tone)[:,None]*np.sqrt([1-pan,1+pan]),gain)
for i,hz in enumerate([659.25,493.88]):note(2.13+.21*i,hz,1.05,.034,-.25,3.8)
for i,hz in enumerate([55,82.4,110.22,164.8,116.54,73.42,98]):
    z=np.sin(2*np.pi*(hz*t+.028*np.sin(t*(3+i))))
    mix+=z[:,None]*env([(0,0),(.62,.012),(4,.005),(8.4,.019),(9,.01),(12.7,.022),(13.24,0)])[:,None]*[.91,1.04]
for i,hz in enumerate([246.94,369.99,493.88,554.37,739.99]):
    note(17.48+i*.117,hz,2.4-.117*i,.033,.36-i*.16,1.58)
for at,pan in [(13.22,.64),(13.61,.34)]:
    z=np.arange(11000)/rate
    click=signal.sosfilt(signal.butter(2,[140,2200],fs=rate,btype='bandpass',output='sos'),rng.normal(size=len(z)))
    foot=(.11*np.sin(660*z)+.14*click)*np.exp(-32*z)*rise(z/.005)
    place(at,foot[:,None]*np.sqrt([1-pan,1+pan]),1)
for i,(at,stop,_,text) in enumerate(json.loads((d/'lines.json').read_text())):
    sr,x=wavfile.read(d/f'line{i}.wav')
    x=signal.resample_poly(x.astype(float)/32768,rate,sr)
    pa=i in [1,2]
    if pa:x=signal.sosfilt(signal.butter(3,[220,5500],fs=rate,output='sos',btype='bandpass'),x)
    x=np.tanh(x*.135/x.std())
    for ear in [0,1]:
        n=round(rate*(1.22 if pa else .61))
        ir=rng.normal(size=n)*np.exp(-np.arange(n)/n*7)
        ir[:int(rate*(.041 if pa else .013))]=0
        ir=ir/np.linalg.norm(ir)*(.19 if pa else .085)
        ir[0]=1
        if pa:ir[round(rate*.111)]=.08
        out=signal.fftconvolve(x,ir)
        j=int(rate*at)+(ear*9 if pa else (1-ear)*7 if i>=5 else 0)
        mix[j:j+len(out),ear]+=out*(.81 if pa else .96)*([.78,1][ear] if i>=5 else 1)
mix=np.tanh(mix*1.68)*rise((20-t[:,None])/.5)*rise(t[:,None]/.03)
wavfile.write(d/'mix.wav',rate,np.int16(31600*mix))

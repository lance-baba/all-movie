"""Thirty seconds of synthesized coastal sound. No recorded samples."""
from pathlib import Path
import os
import numpy as np
from scipy import signal
from scipy.io import wavfile
rate=48000
rng=np.random.default_rng(771209)
def clock(sec):return np.arange(round(rate*sec))/rate
def rise(x):
    x=np.clip(x,0,1)
    return x*x*(3-2*x)
def ramp(x,a,b):return rise((x-a)/(b-a))
def band(x,a,b):
    v=signal.sosfilt(signal.butter(3,[a,b],fs=rate,output='sos',btype='bandpass'),rng.standard_normal(len(x)))
    return v/(v.std()+1e-7)
def wave(a):return np.sin(2*np.pi*a)
def put(dest,at,s,pan):
    i=round(at*rate)
    n=min(len(dest)-i,len(s))
    if n<=0:return
    dest[i:i+n]+=s[:n,None]*np.sqrt([1-pan,1+pan])
def air_delay(src,duration,decay,pre):
    x=clock(duration)
    wet=src.copy()
    for k in [0,1]:
        ir=band(x,94,3760)*np.exp(-x*decay)*rise((x-pre)/.014)
        ir*=.34/np.linalg.norm(ir)
        wet[:,k]+=signal.oaconvolve(src[:,k],ir)[:len(src)]
    return wet
t=clock(30)
air=np.zeros((len(t),2)); pier=air.copy();lights=air.copy();far=air.copy()
rain=ramp(t,19.8,11.6)
near=ramp(t,12.87,13.65)*ramp(t,17.66,16.2)
for k in (0,1):
    sway=.74+.18*np.cos(1.92*t+.51*k)+.098*np.sin(3.76*t)+.12*np.sin(1.657*t)
    gust=.31+.65*rain+.12*np.cos(t*1.28+k)
    # Breakers arrive out of phase in the left and right channels.
    foam=(.71+.24*np.sin(2.358*t+.5*np.sin(1.13*t)-k*.38))*(1+.57*near)
    air[:,k]=gust*(.022*band(t,46,205)+.009*band(t,246,590))
    air[:,k]+=rain*sway*(.015*band(t,1630,7740)+.007*band(t,650,1920))
    air[:,k]+=foam*(.009*band(t,395,2920)+.019*band(t,87,328))
    air[:,k]+=.005*wave(t*431+3*np.sin(2.53*t)+.6*np.sin(6*t)+.048*k)*gust*sway**2
# Intermittent drops and spatters on metal in the foreground.
for at in np.sort(rng.uniform(0,19.79,1780)):
    if rng.random()>rain[int(at*rate)]:continue
    x=clock(.026)
    f=rng.uniform(1240,4770)
    tick=(wave(x*(f+87456*x))+.41*rng.normal(size=len(x)))*np.exp(-x*rng.uniform(177,644))
    put(pier,at,tick*rng.uniform(.006,.061)*rise(x/.00042),rng.uniform(-.92,.92))
# A low headland resonance with a delayed rolling report after each flash.
for at,power,pan in [(.43,.79,-.28),(5.08,1,.22),(13.15,.52,.32)]:
    x=clock(5.8)
    for delay in [0,.173,.397,.91]:
        roll=band(x,31,103)+.18*band(x,103,289)+.09*np.exp(-5*x)*band(x,456,2050)
        a=.116*power*np.exp(-2.1*delay)*rise(x/(.046+.17*delay))
        put(air,at+delay,a*roll*np.exp(-x*(.923+.72*np.cos(x*5.215)/(1+1.41*x))),pan)
for at,pan,level in [(3.14,-.41,.3),(6.03,-.18,.85),(6.18,-.22,.65),(6.82,.21,.46),(12.99,.26,.82),(13.25,-.25,.64),(13.374,-.46,.37),(13.93,-.5,.32)]:
    x=clock(.9)
    chink=sum(amp*wave(x*f)*np.exp(-x*dec) for amp,f,dec in [(.093,307,19),(.083,724,17),(.056,1101,12),(.037,1894,10),(.036,2879,13),(.024,4720,34)])
    put(pier,at,level*(chink+band(x,620,4234)*.108*np.exp(-x*93))*rise(x/.0006),pan)
# Near contactor, rising current and distant pitched reply. Same pulse times as weather.h.
def relay(at,duration,distant,level,pan):
    x=clock(duration+2.48)
    f=146.832 if not distant else 219.48
    env=rise(x/(.017 if not distant else .066))*np.exp(-np.maximum(0,x-duration+.082)*(8 if not distant else 3.55))
    phase=x*f+.064*np.sin(11*x)-.27*np.exp(-27*x)
    s=sum(g*wave(phase*k) for g,k in [(1,1),(.294,2),(.21,3.006),(.11,4.01),(.061,5)])
    target=far if distant else lights
    put(target,at,.071*s*env*level,pan)
    if not distant:
        knock=.15*band(x,183,1320)+.073*band(x,1520,5480)+.24*wave(137*x)
        for delay,gain in [(-.028,1),(.009,.53),(duration,.44)]:
            put(lights,at+delay,gain*knock*level*rise(x/.00087)*np.exp(-96*x),pan)
    else:
        put(far,at,.042*wave(.501*phase)*env*level,-.21)
for i in range(3):
    relay(.195+i*.776,.356,False,1.14,-.16)
    relay(10.125+i*.776,.356,True,1,.57)
    relay(23.49+i*.776,.356,True,.81,.17)
for event in [(3.767,1.637,False,.5,-.34),(9.09,.714,False,.65,-.55),(17.84,1.119,False,.41,-.51),(21.144,1.15,True,.49,.43),(27.64,1.67,False,.88,-.55),(27.64,1.67,True,.82,.61)]:
    relay(*event)
# Restrained undertone, then a moment of quiet before the final unison.
for at,seconds,base,amp in [(1.7,7.48,55,.031),(8.98,7,54.8,.014),(15.2,11.29,73.416,.033),(27.541,2.45,73.416,.042)]:
    x=clock(seconds)
    env=rise(x/min(2.3,.38*seconds))*rise((seconds-x)/1.26)
    put(far,at,amp*env*(wave(x*base)+.41*wave(x*(base*2+.65))+.32*wave(x*base*2.997)),0)
mix=air*(1-.43*ramp(t,26.06,26.71))[:,None]+air_delay(pier,.46,15,.016)+air_delay(lights,.89,7.1,.053)+air_delay(far,1.87,3.9,.086)
mix=signal.sosfilt(signal.butter(2,32,fs=rate,btype='highpass',output='sos'),mix,axis=0)
mix=.864*np.tanh(mix*2.12)*(rise(t/.016)*rise((30-t)/.276))[:,None]
assert mix.shape==(1440000,2) and np.isfinite(mix).all()
out=Path(os.environ['D'])/'sound.wav'
wavfile.write(out,rate,np.rint(mix*32767).astype('int16'))
print('seconds',len(t)/rate,'peak',np.max(np.abs(mix)))

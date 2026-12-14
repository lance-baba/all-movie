"""Three seconds of the original storm, with synthetic hydraulics and a steel stop."""
from pathlib import Path
import sys, subprocess as sp
import numpy as np
from scipy.io import wavfile
from scipy import signal

base=Path(__file__).resolve().parents[1]/'sound.m4a'
rate=48000
t=np.arange(3*rate)/rate
bed=sp.check_output(['ffmpeg','-v','error','-i',base,'-ss','16','-t','3',
                     '-ar',str(rate),'-ac','2','-f','f32le','-'])
mix=.83*np.frombuffer(bed,dtype='<f4').reshape(-1,2)
rng=np.random.default_rng(7037)
def hiss(lo,hi):
    band=signal.butter(3,[lo,hi],'bandpass',fs=rate,output='sos')
    x=signal.sosfilt(band,rng.normal(size=len(t)))
    return x/np.std(x)
def ramp(x):
    s=np.clip(x,0,1)
    return s*s*(3-2*s)
def send(x,pan):
    # Short early reflections under the deck, no wrap.
    for delay,k,p in ((0,1,pan),(.037,.24,-pan),(.094,.13,.4),(.152,.07,-.25)):
        n=round(delay*rate)
        mix[n:]+=x[:len(t)-n,None]*k*np.sqrt(np.array([1-p,1+p]))
load=ramp((t-.109)/.16)*ramp((2.344-t)/.21)
phase=np.cumsum(2*np.pi/rate*(127+32*load+2.5*np.sin(11*t)))
send((.021*np.sin(phase)+.011*np.sin(phase*2.009)+.007*np.sin(phase*5)
      +.007*hiss(660,1700)+.011*hiss(134,295))*load,-.26)
def steel(at,gain,pitch):
    x=np.maximum(0,t-at)
    body=sum(amp*np.sin(2*np.pi*hz*pitch*x)*np.exp(-d*x)
             for hz,d,amp in [(72,15,1),(144,13,.57),(291,20,.47),
                              (479,8,.32),(785,9,.22),(1137,12,.15),(2890,25,.16)])
    send(gain*ramp(x/.0011)*(body+.54*hiss(480,4900)*np.exp(-x*99)
                            +.55*hiss(70,340)*np.exp(-x*33)),-.32)
steel(.124,.048,1.26)
steel(2.321,.17,.93)
steel(2.404,.048,1.031)
steel(2.49,.025,3.1)
send(.011*hiss(1350,5150)*ramp((t-2.225)/.058)*np.exp(-np.maximum(t-2.33,0)*10),-.31)
mix*=(ramp(t/.036)*ramp((3-t)/.135))[:,None]
mix*=.83/np.max(np.abs(mix))
wavfile.write(sys.argv[1],rate,np.int16(np.rint(mix*32767)))

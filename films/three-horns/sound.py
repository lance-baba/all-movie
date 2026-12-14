"""All voices here are oscillators. 48 kHz stereo, no sound files as inputs."""
import numpy as np
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.io.wavfile import write
R=48000
def build(dest):
    rng=np.random.default_rng(1717)
    t=np.arange(int(15.5*R))/R
    x=np.zeros((t.size,2))
    def bed(lo,hi,n=t.size):
        z=sosfilt(butter(3,[lo,hi],fs=R,btype='band',output='sos'),rng.normal(size=n))
        return z/z.std()
    def step(start,d):return np.clip((t-start)/d,0,1)
    wet=1-step(2.28,.32)+step(4.7,.35)
    def place(at,wave,pan=0):
        k=round(R*at);w=wave[:len(x)-k]
        x[k:k+len(w)]+=w[:,None]*np.sqrt([1-pan,1+pan])
    for c in [0,1]:
        x[:,c]+=wet*(.009*bed(1900,14000)+.012*bed(340,3900)+.011*bed(76,300))*(.9+.1*np.sin(t*3+c))
        x[:,c]+=step(9.94,.15)*.019*bed(38,150)
        x[:,c]+=(1-wet)*.005*bed(900,5500)
    for at in rng.uniform(0,14.5,720):
        if 2.48<at<4.91:continue
        u=np.arange(1800)/R
        place(at,rng.uniform(.008,.054)*np.exp(-u*110)*(bed(1800,8500,len(u))*.6+np.sin(6.283*u*rng.uniform(510,2400))),rng.uniform(-.92,.92))
    for at,note in [(0,146.83),(.11,220),(2.4,293.66),(2.58,440),(3.32,554.36),(4.86,220),(7.91,164.81),(13,146.83),(13.12,293.66)]:
        u=np.arange(R*4)/R
        z=sum(np.sin(2*np.pi*note*i*u*(1+i*i*.00024))*np.exp(-i*u*1.23)/i**1.5 for i in range(1,6))
        place(at,z*(1-np.exp(-u*90))*.054,rng.uniform(-.4,.4))
    for at in [2.72,2.94,4.25]:
        u=np.arange(R//5)/R
        place(at,.017*np.sin(np.pi*u*5)**3*np.sin(6.283*(2460*u+190*np.sin(22*u)*u)),.51)
    # Two separate relay closures and releases.
    for at,gain in [(5.49,1),(5.93,.51),(6.58,1),(7.03,.51)]:
        u=np.arange(7200)/R
        knock=(.16*np.sin(1900*u)+.1*bed(380,6400,len(u)))*np.exp(-u*118)
        place(at,knock*gain,-.22);place(at+.039,knock*.47*gain,.09)
    # Leave an audible gap before the reply. Three brass blasts with long harbour tails.
    for at,duration in [(10.14,.46),(11.02,.46),(11.94,1.06)]:
        u=np.arange(int((duration+.26)*R))/R
        env=(1-np.exp(-u*26))*np.exp(-np.maximum(u-duration,0)*16)
        z=bed(200,3300,len(u))*.022
        for freq,gain in [(109.85,1),(164.69,.61),(222.1,.32)]:
            phase=6.2831853*freq*(u+.00022*np.sin(14*u)+.0011*np.exp(-31*u))
            z+=gain*sum(g*np.sin(h*phase) for h,g in enumerate([0,.85,.52,.29,.21,.09,.05]) if h)
        z*=env*.15
        place(at,z,-.06)
        for c in [0,1]:
            h=np.arange(int(R*1.85))/R
            ir=bed(95,3300,len(h))*np.exp(-h*3.7)
            echo=fftconvolve(z,ir);echo*=.043/max(abs(echo))
            place(at+.14+c*.042,echo,1 if c else -1)
    u=np.arange(R)/R
    place(12.32,.086*np.exp(-u*11)*(np.sin(628*u)+.4*bed(95,1750,len(u))))
    x*=((1-step(13.69,1.78))*step(0,.04))[:,None]
    x=np.tanh(x*1.52)
    write(dest,R,(x*(29000/abs(x).max())).astype(np.int16))
if __name__=='__main__':
    import sys
    build(sys.argv[1])

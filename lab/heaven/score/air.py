"""Independent diegetic bus, including an asymmetric fly-by and throat formants."""
from stage import *
def add_air():
    for j in [-1,1]:
        t=T
        ravine=np.exp(-((t-2.6-j*.86)/2.2)**2)+.69*np.exp(-((t-14.4+j*.5)/1.55)**2)
        rush=.31+.74*sm(t,14.6,17.4)*sm(t,22.6,19.2)
        x=noise(t,91,555)*rush*.006+ravine*(noise(t,255,2280)*.005+noise(t,2500,9400)*.002)
        put('effects',0,x,1,j*.95)
    for at,d,vol,p in [(1.48,.64,.009,1),(3.49,.78,.013,-1),(5.79,.93,.023,-1),(7.13,.64,.028,1),
                       (10.86,.98,.017,-1),(14.38,.93,.041,1),(16.81,1.17,.018,-1),(18.43,1.56,.009,1)]:
        t=time(2*d);u=(t-d)/d
        x=noise(t,76,490)+noise(t,870,3160)*.31
        put('effects',at-d,x*np.exp(-u*u*14),vol,np.tanh(4*u)*p*.95)
    for i in range(6):
        at=1.55+3.98*i
        for k in range(3):
            t=time(.47)
            put('effects',at+k*.29-.31,noise(t,340,2640)*np.exp(-130*(t-.21)**2),.005,(-1)**i*(k-1)*.8)
        t=time(.79);ph=np.cumsum(748+88*sin(t*.89)+i*17-230*t*t+13*sin(20*t))/sr
        put('effects',at-.32,(sin(ph)+.29*sin(2*ph))*sm(t,0,.18)*sm(t,.76,.22),.009,(-1)**i*.65)
    t=time(4.67)
    f=49+49*sm(t,.13,1.16)-57*sm(t,1.49,3.39)+2*sin(5.4*t)+1.8*sin(21*t)+noise(t,10,128)*3
    ph=np.cumsum(f)/sr
    raw=sum(sin(ph*k)*(.9/k**.7) for k in range(1,30))
    throat=filt(raw,[324,533],'bandpass')*1.1+filt(raw,[790,1320],'bandpass')*.46
    x=np.tanh(raw*.91+throat+noise(t,66,233)*.26+noise(t,515,1522)*.088)
    x*=sm(t,.1,1.33)**2*sm(t,4.39,1.68)**2*(1+.18*sin(t*14.7))
    # A narrower, rising cry clears the low horns and falls in pitch past the lens.
    cry=np.cumsum(230+221*sm(t,.48,1.39)-274*sm(t,1.49,2.4)+7.7*sin(8*t)+noise(t,11,200)*7.1)/sr
    rasp=(sin(cry)+.41*sin(2.02*cry)+noise(t,1100,3770)*.26)*(.63+.27*sin(17*t))*sm(t,.54,1.35)*sm(t,2.72,1.41)
    put('effects',7.76,filt(x,146,'highpass')*.84+rasp*.48,.083,-.93*np.tanh((t-1.48)*1.79))

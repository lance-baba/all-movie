"""Stereo music and effects. Action times follow the 12 fps production curves."""
from studio import *
rng=np.random.default_rng(44126)
bed=np.zeros((60*r,2))
def add(s,x,l,p=0):place(bed,x,s,p,l)
def hush(d,low,high):return band(rng.standard_normal(samp(d)),low,high)
def puff(s,d,a,b,l,p=0,attack=.026,tail=.085):
    add(s,ramp(hush(d,a,b),attack,tail),l,p)
@lru_cache(None)
def read(name):
    return np.frombuffer(FF('-i',f'foley/{name}.ogg','-ar',r,'-ac',1,'-f','f32le','-'),'<f').astype(float)
def prop(at,name,vol,p=0,speed=1,cut=7800):
    x=read(name)
    y=sig.resample_poly(x,100,round(100*speed))
    y=band(y,80,cut)
    a=np.argmax(np.abs(y))
    add(at-a/r,ramp(y,.004,.024),vol,p)
def thud(s,f,vol,p=0,decay=27):
    u=t(.26)
    z=(np.sin(2*np.pi*(f*u+1.6*(1-np.exp(-u*20))))+.28*np.sin(2*np.pi*2.62*f*u)) * np.exp(-u*decay)
    add(s,ramp(z,.003,.036),vol,p)
def bell(s,f,vol,d,p=0,kind='mallet'):
    u=t(d)
    partials={'mallet':[(1,1,4.8),(2,.26,9.4),(3.976,.19,18),(5.56,.17,63),(7.85,.09,39)],
              'lift':[(1,1,4.1),(1.004,.34,5.7),(2.71,.13,11),(4.98,.07,25)],
              'ping':[(1,1,4.0),(2,.14,7),(3.997,.055,13)]}[kind]
    z=sum(g*np.sin(2*np.pi*m*f*u)*np.exp(-k*u/d) for m,g,k in partials)
    add(s,ramp(z,.006,.04),vol,p)
def pluck(s,f,vol,d=.44,p=0):
    u=t(d)
    body=sum((.82**(j-1))*np.sin(2*np.pi*f*j*(1+j*j*.00009)*u + .16*j)*np.exp(-u*(3.6+.85*j**1.23)/d) for j in range(1,10))
    add(s,ramp(body,.002,.038),vol,p)
def extractor():
    prop(9.653,'metalClick',-44,.08,1.23,4300)
    puff(9.67,.315,1150,6800,-39,0,.045,.117)
    start=9.751
    u=t(4.586)
    def slide(a,b):
        x=np.clip((u+start-a)/(b-a),0,1);return x*x*(3-2*x)
    load=slide(10.06,10.59)-slide(11.52,11.98)+.63*(slide(12.50,12.86)-slide(13.47,13.97))
    hz=(1-.51*np.exp(-u/.083))*(1-.65*slide(13.91,14.365))*(193+8.6*load+1.31*np.sin(16*u))
    ph=np.cumsum(2*np.pi*hz/r)
    mot=np.sin(ph)*.23+np.sin(2*ph)*.15+np.sin(3*ph)*.11+np.sin(6*ph)*.055+np.sin(10*ph)*.04
    air=hush(len(u)/r,145,2680)
    upper=hush(len(u)/r,2080,6180)
    run=ramp((mot+air*1.16+upper*.29)*(1-.29*load),.257,.475)
    add(start,run,-30.85,-.026)
    for k in (-1,1):add(start,ramp(hush(len(u)/r,280,3000),.43,.39),-43,k*.65)
    y=hush(len(u)/r,235,1800)+.46*hush(len(u)/r,900,4220)
    mod=rng.uniform(.21,1.2,130)
    y*=np.interp(u,np.linspace(0,u[-1],len(mod)),mod)
    add(start,y*load,-32.8,.026)
    # Small trains of rising/falling cavity resonances ride the water, not a metronome.
    drops=np.zeros(len(u))
    for a,b,n in [(10.12,11.9,186),(12.54,13.89,103)]:
        for onset in rng.uniform(a,b,n):
            i=samp(onset-start)
            f=np.exp(rng.uniform(np.log(245),np.log(1730)))
            v=t(rng.uniform(.019,.069))
            sweep=f*(1+rng.uniform(.06,.63)*v/v[-1])
            drops[i:i+len(v)]+=rng.uniform(.1,1.)*ramp(np.sin(2*np.pi*sweep*v)*np.exp(-v*(25+.045*f)),.0018,.013)
    add(start,drops*load,-36,.03)
    prop(12.117,'cloth2',-37,.05,1,3150)
    prop(14.065,'handleSmallLeather2',-40,.08,1.14,3600)
def render():
    # Quiet domestic air continues across reaction shots.
    for p in [-.58,.58]:
        puff(0,49.92,90,970,-55,p,.18,.55)
        puff(49.74,10.26,60,710,-52,p,.45,.84)
    prop(.27,'bookFlip2',-44,.27,1.05)
    prop(2.417,'handleSmallLeather2',-40,-.1,.93)
    prop(2.791,'bookPlace2',-39,-.2,.87,3500)
    prop(4.695,'bookFlip3',-44,.29,.95)
    prop(5.81,'cloth2',-45,.18,.81)
    prop(6.774,'dropLeather',-40,-.12,.87,2100)
    prop(8.88,'cloth3',-38,-.24,.80,5550)
    prop(9.49,'cloth4',-40,.02,.88,4000)
    extractor()
    # Keep the look towards the vacuum dry. Tiny bass pizzicato when he is caught.
    prop(16.932,'cloth2',-45,-.19,.83,3200)
    pluck(17.30,146.83,-41,.39,-.13)
    prop(18.625,'handleSmallLeather2',-44,.16,1.15)
    bell(19.438,987.77,-36,.31,.12,'ping')
    bell(19.599,1318.51,-37,.457,.14,'ping')
    prop(19.556,'footstep01',-41,.14,.95)
    prop(20.082,'footstep06',-42,.28,.96)
    prop(20.464,'doorClose_4',-39,.41,1.06,1200)
    # Time passes; this phrase returns in reverse register with the elevator.
    for s,f,v,d,p in [(20.713,293.66,-36,.64,-.19),(20.933,440,-37,.55,.05),(21.132,587.33,-39,.76,.17)]:
        bell(s,f,v,d,p)
    prop(21.678,'cloth3',-35,-.03,.91,4900)
    prop(22.088,'cloth2',-38,-.015,.87,5450)
    prop(24.843,'cloth2',-42,.11,.89)
    prop(25.198,'dropLeather',-41,.14,.77,2600)
    prop(25.506,'cloth3',-38,.15,.66,3400)
    prop(26.014,'cloth4',-46,.2,.84,2500)
    bell(27.305,739.99,-41,.41,.14)
    prop(27.98,'cloth2',-39,.13,.86)
    prop(28.458,'dropLeather',-40,.15,.87,2100)
    prop(30.227,'cloth3',-41,-.13,.78,3300)
    thud(30.427,95,-40,-.045)
    prop(30.45,'dropLeather',-37,-.045,.71,2480)
    prop(30.96,'cloth2',-37,.1,.87)
    prop(31.354,'cloth3',-43,.2,.90)
    pluck(33.31,146.83,-43,.38,-.1)
    prop(35.121,'handleSmallLeather2',-45,.14,1.11)
    prop(36.376,'cloth2',-46,.05,.78)
    bell(36.673,783.99,-40,.17,0,'ping')
    bell(36.816,1046.5,-39,.19,0,'ping')
    prop(37.06,'cloth3',-47,0,.9)
    prop(40.36,'clothBelt2',-47,.22,1.06,3500)
    prop(42.052,'cloth2',-46,-.06,.89)
    prop(46.528,'cloth2',-45,.13,.95)
    prop(48.011,'cloth3',-40,.07,.85)
    prop(48.895,'cloth2',-43,.03,.85)
    prop(49.507,'cloth3',-39,-.07,.76,2600)
    # Low traction noise, two descending chimes, then a soft stop and steps.
    puff(49.82,1.16,70,240,-40,0,.38,.37)
    bell(50.265,987.77,-34.6,1.24,-.06,'lift')
    bell(50.613,783.99,-34.9,1.38,.056,'lift')
    prop(50.873,'metalClick',-44,.115,.68,2100)
    u=t(1.507)
    glide=np.sin(np.pi*u/u[-1])**.74
    for p in [-.41,.41]:
        z=hush(u[-1]+1/r,136,1020)+.16*hush(u[-1]+1/r,520,2250)
        z+=.049*np.sin(np.cumsum(2*np.pi*(93+94*glide+1.5*p)/r))
        add(50.804,z*glide,-40,p)
    thud(52.27,139,-42,.24)
    for v,s,p,g in [(1,52.242,-.15,-35),(3,52.704,.15,-37),(4,53.24,-.15,-39),(6,53.562,.16,-37)]:
        prop(s,f'footstep0{v}',g,p,.86,3500)
    prop(52.52,'cloth3',-38,.12,.67,4900)
    prop(53.04,'cloth2',-35,-.15,.79,4700)
    prop(53.184,'bookPlace2',-33,-.10,.72,2270)
    thud(53.171,91,-34,-.10,30)
    prop(53.374,'cloth3',-40,-.09,.89,3100)
    prop(56.317,'cloth3',-41,-.11,.72,4120)
    prop(58.165,'cloth2',-47,.02,.76,3760)
    pluck(59.14,146.83,-34,.6,-.10)
    pluck(59.294,293.66,-36,.47,.02)
    bell(59.432,440,-37,.545,.12)
    pluck(59.439,587.33,-37,.47,.15)
    j=samp(49.89)
    bed[:j]=room(bed[:j],seed=2,level=.16)
    bed[j:]=room(bed[j:],seed=19,level=.26,hall=True)
    return bed
if __name__=='__main__':
    write_audio('bed.m4a',render(),144)

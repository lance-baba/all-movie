"""长阶金阙 · 问天 30s arrangement, 48 kHz. Run with VSCO cache and output directory."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'score'))
import stage
import numpy as np
stage.T=np.arange(30*stage.sr)/stage.sr
for group in stage.parts:
    stage.parts[group]=np.zeros((len(stage.T),2))
from stage import *

def pad(t,d,voicing,g,s=.21):
    for i,(k,n) in enumerate(zip(['cb','vc','va','vn','vn'],voicing)):
        note(k,t+i*.008,n,d,g*[.88,.93,.79,.72,.57][i],[-.05,.40,.12,-.52,.46][i],swell=s,leg=i>1)
def line(k,notes,g,p=None):
    for j,(at,n,d,v,*grace) in enumerate(notes):
        note(k,at,n,d,g*v,p,leg=j>0 and d<1.36,orn=grace[0] if grace else 0,release=.091 if d<.31 else .153)
def rake(t,d,keys,g,direction=1):
    for i,n in enumerate(keys):
        v=i/(len(keys)-1)
        note('harp',t+d*v,n,1.49,g*(.85+.31*v),direction*(v-.5)*.97)
def hit(k,t,g,d=2,r=1,p=None):
    note(k,t,None,d,g,p,ratio=r)
def weight(t,g):
    hit('bang',t,.125*g,2.4,.91)
    hit('gu2',t+.019,.124*g,1.4,.81,-.23)
    hit('gu',t+.009,.084*g,.98,1.14,.47)
    # Floor resonance tuned to low D and its first octave.
    x=time(1.92)
    put('skin',t,(sin(36.71*x-1.27*np.exp(-41*x))+.52*sin(73.41*x))*sm(x,0,.013)*np.exp(-3.95*x),.059*g,0)
def bows(t,ch,g):
    # Interlock bass notes with offbeat upper answers. Alternate takes on repetitions.
    for i,n in enumerate(ch):
        at=t+i*.225
        if n is None:continue
        v=g*[1,.51,.65,.91,.55,.7,.89,.48][i]
        note('sp',at,n,.186,v)
        if i in (1,2,4,6,7):note('sv',at+.008,n+12,.162,v*.82)
        if i in (0,3,6):note('sv',at-.01,n+19,.155,v*.72)
def swell(t,d,g):
    hit('cr',t-d,g,d+1.74,1.16/d)
def brass(t,d,ch,g):
    for i,(k,n) in enumerate(zip(('tb','hn','hnp','tr'),ch)):
        note(k,t+.009*i,n,d,g*[.78,1,.72,.43][i],(.34,-.36,-.04,.21)[i],swell=.17)
def thunder(t,v):
    weight(t,v);hit('cym',t+.004,.048*v,3.46,.93)
# I · Wind in the pines. Foreground flute, sympathetic strings and an echo to the left.
weight(.038,.55)
hit('tree',.048,.013,2.15,1.23)
pad(.01,1.81,[38,50,57,64,69],.022,.32)
pad(1.79,1.73,[34,41,57,62,69],.026,.22)
zheng(.017,50,.084,-.21);zheng(.06,57,.065,-.31);zheng(.081,62,.061,-.14)
theme=[(.12,74,.54,1.,-2.9),(.68,81,.58,1.04,-.82),(1.29,79,.27,.86),
       (1.57,76,.224,.76),(1.83,74,.71,1.02,-1.24),(2.61,72,.19,.66),(2.82,69,.52,.77,-.39)]
line('fl',theme,.066,-.09)
# Response on the other side of the stage. Each treble stroke decays into the next.
for j,m in enumerate([81,81,81,81,79,79,79,76,74,74,74,74,74,74,74,74]):
    zheng(.713+j*.081+rng.uniform(-.007,.007),m,.013*(1 if j%2 else 1.27),.38,.08,.69)
for i,m in enumerate([74,76,79,81,86]):
    zheng(2.946+i*.079,m,.025-i*.002,-.42,.07,.94)
for t,n,v,bend in [(.91,57,.73,0),(1.36,64,.77,1.05),(1.82,65,1,0),(2.29,69,.71,0),(2.52,72,.66,0),(2.94,74,.81,1.98),(3.28,69,.62,0)]:
    zheng(t,n,.045*v,.45,bend)
line('vc',[(.08,50,1.23,.76), (1.36,53,.42,.64),(1.82,57,.69,.82),(2.49,55,.26,.75),(2.77,53,.78,.79)],.028)
rake(3.22,.38,[50,57,62,67,69,74,76,79,81],.042)
# II · Overtake. The 3+3+2 grouping accelerates into one stopped breath.
pad(3.6,1.72,[31,43,58,65,69],.029,.14)
pad(5.4,1.11,[33,45,57,64,67],.032,.62)
bows(3.6,[43,50,55,46,50,55,43,50],.057)
bows(5.4,[45,52,57,45,52,57,None,None],.072)
line('vn',[(3.62,74,.61,1),(4.26,77,.43,.83),(4.72,79,.59,.86),(5.41,81,.61,1),(6.04,85,.39,.95)],.043)
note('tre',5.43,76,1.09,.021,.38,swell=.81)
for t,g in [(3.6,.73),(4.28,.46),(4.94,.61),(5.40,.94),(6.08,.64),(6.41,.52),(6.53,.76)]:
    hit('bd',t,.102*g,.83)
    hit('gu',t+.014,.086*g,.49,1.22)
for t,n in [(3.6,50),(4.275,53),(4.95,55),(5.40,57),(6.08,61)]:
    note('hst',t,n,.206,.037)
# III · The bronze gate. Large intervals, bass pedal. Leave space for the call.
hit('gong',7.18,.039,5.2,.85)
hit('bell',7.21,.062,4.62,.565)
thunder(7.205,.97)
pad(7.2,1.82,[34,46,53,62,69],.043,.15)
brass(7.21,1.53,[46,53,57],.043)
line('hn',[(7.21,62,.68,1),(7.91,65,.38,.87),(8.33,64,.28,.86),(8.6,62,.34,.77)],.044)
note('tre',7.33,81,1.48,.013,.43,swell=.53)
# The first two intervals return inverted in low brass.
pad(9,1.67,[27,46,55,62,65],.029,.41)
pad(10.8,1.72,[26,38,57,65,72],.037,.26)
pad(12.6,.86,[34,46,53,62,69],.043)
pad(13.5,.56,[33,45,52,61,67],.035,-.12)
for t,n,d,v in [(8.99,51,.71,.88),(9.7,46,.32,1),(10.12,50,.31,1),(10.54,45,.19,.8),(10.81,38,.94,1),(12.13,45,.27,.71),(12.61,46,.67,1),(13.49,45,.41,.98)]:
    note('tb',t,n,d,.037*v);note('hn',t+.012,n+12,d,.044*v)
    if t>=10.81:note('sv',t,n+24,.202,.031*v)
bows(9,[39,46,51,39,46,51,39,46],.05)
bows(10.8,[38,45,50,53,57,50,45,50],.06)
bows(12.6,[46,53,58,53,45,52,57,None],.062)
for t,g in [(9,.84),(9.69,.57),(10.19,.72),(10.78,1.08),(11.46,.75),(12.15,.69),(12.6,.85),(13.51,.77)]:
    weight(t,g)
for i,t in enumerate([9.42,9.84,10.35,11.04,11.23,11.89,12.33,12.8,13.04,13.24,13.74,13.86]):
    hit('gu',t,.071 if i%3==0 else .053,.77,1.22 if i%2 else 1.47,.54*(-1)**i)
# Three brief zither flourishes break through the drum pattern.
for base,m in [(9.66,70),(10.12,67),(11.93,69)]:
    for j,jump in enumerate([0,5,12]):
        zheng(base+.039*j,m+jump,.027,.35,0,.69)
line('vn',[(10.89,69,.55,.8),(11.46,74,.52,.91),(12.,76,.25,.85),(12.33,77,.23,.97),
           (12.62,81,.57,.84),(13.23,79,.23,.77),(13.51,76,.43,.82)],.035)
swell(10.78,1.05,.025)
# IV · Free fall. An exposed flute rises against the descending harp.
rake(14.14,.39,[88,86,81,79,76,74,69,64,57],.034,-1)
line('breath',[(14.46,74,.37,.86,-1.31),(14.88,76,.18,.74),(15.08,79,.25,.82),
               (15.37,81,.46,.95,-1.3),(15.86,86,.63,.9,-.4)],.068,.07)
note('vc',14.54,50,1.51,.024,.38,swell=.89,leg=True)
note('tre',14.8,69,1.31,.026,-.37,swell=.98)
note('tre',15.09,76,.97,.022,.35,swell=.96)
rake(15.48,.69,[45,50,57,62,64,67,69,74,76,79,81,86],.041)
swell(16.2,1.02,.037)

# Five and a half seconds of ascent. Delay the major third until the cranes arrive.
pad(16.2,1.78,[35,47,57,62,69],.028,.39)
pad(18,1.76,[31,43,55,62,71],.031,.45)
pad(19.8,1.47,[33,45,52,62,69],.032,.42)
line('hn',[(16.21,59,.78,.79),(17.1,62,.77,.88),(18,67,1.29,.95),(19.8,64,1.24,.81)],.037)
line('vc',[(16.2,47,.59,.8),(16.87,54,.41,.68),(17.34,57,.58,.89),(18,55,.91,1),(19,59,.7,.88),(19.8,57,1.36,.95)],.032)
for j,ch in enumerate([[47,54,57,62,66,69],[43,50,55,59,62,67],[45,52,57,62,64,69]]):
    for i,n in enumerate(ch):
        zheng(16.20+1.8*j+i*.225,n,.037 if i%3==0 else .025,.41-.135*i)
    weight(16.2+j*1.8,.56-j*.11)
line('breath',[(18.04,79,.5,.75,-1),(18.69,81,.59,.87),(19.38,83,.33,.79),(19.8,81,.7,.76)],.043,.29)
hit('bell',17.90,.03,2.8,1.13)
note('tre',19.75,76,1.52,.021,-.36,swell=.77)
# Offset the reprise as a single cue, preserving ornaments and orchestral releases.
def shift(fn):
    def shifted(*args,**kw):
        i=1 if fn in (stage.note,stage.put) else 0
        v=list(args);v[i]+=5.4
        return fn(*v,**kw)
    return shifted
note,put,zheng=map(shift,(stage.note,stage.put,stage.zheng))
# V · Sky court. In the reprise the third turns major. Winds release before the strings.
for t,d,ch,br,v in [
 (16.2,1.76,[26,45,54,62,69],[38,54,57,62],1.),
 (18,1.76,[31,43,59,62,69],[43,55,59,62],.94),
 (19.8,.87,[35,47,54,62,69],[47,54,59,62],1.),
 (20.7,.87,[33,45,52,61,69],[45,52,57,61],1.03),
 (21.6,1.67,[26,38,54,62,69],[38,57,62,66],1.05)]:
    pad(t,d,ch,.041*v,-.31 if t>21 else .12)
    brass(t,d,br,.043*v)
    note('vc',t+.022,br[0]+12,d,.026,.62,swell=.21)
    if t!=21.6:rake(t,.66,[ch[1],ch[2],ch[3],ch[4],ch[3]+12],.031)
reprise=[(16.20,74,.62,1.),(16.875,81,.63,1.),(17.55,79,.23,.89),(17.78,78,.216,.88),
         (18,76,.66,1),(18.675,74,.41,.91),(19.13,71,.23,.79),(19.37,74,.38,.87),
         (19.8,78,.65,.93),(20.475,81,.22,.87),(20.70,83,.40,1),(21.15,81,.41,1),(21.60,86,1.57,1.01)]
line('vn',reprise,.061,-.46)
line('hn',[(t+.018,n-12,d,g) for t,n,d,g in reprise],.035,-.16)
line('fl',[(t+.022,n,d,g) for t,n,d,g in reprise[4:]],.023,.28)
line('va',[(16.21,62,.81,.77),(17.1,66,.67,.87),(17.78,69,.53,.81),(18.34,67,.63,.92),
           (19,66,.29,.78),(19.35,64,.4,.69),(19.81,62,.78,.71),(20.7,64,.82,.86),(21.59,66,1.58,.91)],.037,.23)
for t,ch in [(16.2,[38,45,50,54,57,50,45,54]),(18,[43,50,55,59,55,50,43,50]),(19.8,[47,54,59,54,45,52,57,61])]:
    bows(t,ch,.062)
for t in (16.20,21.60):thunder(t,.92)
for t in (16.87,17.55,18,18.68,19.35,19.80,20.7,21.14):
    hit('bd',t,.087,1.2,.88)
    hit('gu2',t+.009,.086,.91,.91)
    hit('tim',t,.089,.63,.92)
for i in range(9):
    hit('gu',20.67+i*.098,.024+i*.006,.39,1.19+(i%2)*.21,.47*(-1)**i)
swell(21.6,1.33,.031)
rake(21.25,.41,[50,57,62,66,69,74,78,81,86,90],.051)
hit('bell',21.62,.054,2.36,1.131)
hit('tree',21.61,.016,1.9,.81)
zheng(22.385,81,.046,.26);zheng(22.57,86,.055,.21)
for i,at in enumerate([17.91,18.62,19.56,20.56]):
    for j,m in enumerate([[69,74,79,83],[74,79,81],[69,74,78,81],[76,81,85]][i]):
        zheng(at+.053*j,m,.028,.49,.0,1.17)
from air import add_air
add_air()
# Distant flocks over the upper terraces, and a close pair at the opening in the cloud.
for at,side,amp in [(17.72,-1,.015),(21.66,1,.026),(21.94,1,.018),(24.24,-1,.008),(26.94,1,.005)]:
    t=time(.96)
    for j in range(2):
        u=t-.29-.36*j
        stage.put('effects',at-.29,noise(t,170,1900)*np.exp(-112*u*u),amp*(1-j*.41),side*np.tanh((t-.36)*4)*.88)
for side in (-1,1):
    x=noise(T,85,645)*.0033+noise(T,650,4800)*.0012
    stage.put('effects',0,x*sm(T,17,21)*sm(T,29,25),1,.93*side)
stage.note('bell',27.06,None,2.92,.024,ratio=.566)
stage.zheng(28.64,74,.029,-.27,duration=1.35)
render(stems=False)

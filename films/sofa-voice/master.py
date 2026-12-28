"""Fix peaks before encoding. Final loudness is measured on the decoded AAC."""
from studio import *
import effects
def measure(x):
    q=sp.run(['ffmpeg','-nostats','-hide_banner','-f','f32le','-ar',str(r),'-ac','2','-i','-','-af','ebur128=peak=true','-f','null','-'],input=x.astype('<f4').tobytes(),capture_output=True,check=True).stderr.decode().split('Integrated loudness:')[-1]
    return float(re.search(r'I:\s*(-?[\d.]+)',q)[1]),float(re.search(r'Peak:\s*(-?[\d.]+)',q)[1])
def lips():
    # Body track contains no trial audio. It preserves the approved blocking.
    shape=np.zeros((720,3))
    for i,(_s,who,_) in enumerate(lines):
        v,_,of,_=edits(i)
        j={'小周':0,'妻子':1,'邻居':2}[who]
        b=bounds[i][0]+of
        v=band(v,100,3600)
        e=np.sqrt(np.maximum(0,ndi.uniform_filter1d(v*v,samp(.053))))
        ref=np.quantile(e,.93)
        for f in range(720):
            a=samp(f/12+.038-b)
            if not 0<=a<len(e):continue
            shape[f,j]=np.clip((e[a]/ref-.035)*.97,0,1)**.74
    # 12 frames per second, soften closures over one frame only.
    shape=.74*shape+.26*ndi.gaussian_filter1d(shape,.83,axis=0)
    body=np.fromfile('body.f32','<f').reshape(720,3)
    assert np.all(np.count_nonzero(shape>.05,axis=1)<=1)
    np.column_stack([shape,body]).astype('<f4').tofile('mouth.f32')
def master(dest):
    voice=cast()
    bed=effects.render()
    env=ndi.maximum_filter1d(np.max(abs(voice),axis=1),size=samp(.111))
    duck=ndi.uniform_filter1d(np.minimum(1,env/.17),samp(.148))
    bed*=1-.22*duck.reshape(-1,1)
    mix=voice+bed
    write_audio('bed.m4a',bed,144)
    target=-16.0
    before,peak=measure(mix)
    mix*=db(target-before)
    # Gentle soft knee plus linked look-ahead to allow AAC headroom.
    for i in range(2):
        env=ndi.maximum_filter1d(np.max(abs(mix),axis=1),samp(.018))
        gain=ndi.uniform_filter1d(np.minimum(1,.726/np.maximum(env,.001)),samp(.014))
        mix*=gain[:,None]
        after,pk=measure(mix)
        print('mix',after,'LUFS',pk,'dBTP',round(float(gain.min()),3),flush=True)
        mix*=db(target-after)
    write_audio(dest,mix,192)
    final=np.frombuffer(FF('-i',dest,'-f','f32le','-'),'<f4').reshape(-1,2)
    print('AAC',measure(final),len(final), flush=True)
    print('stereo/mono',np.corrcoef(final.T)[0,1],flush=True)
if __name__=='__main__':
    lips()
    master(sys.argv[1])

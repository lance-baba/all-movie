"""Read the actual close-up centre before grading. No chart geometry is present.
This diagnostic renders indirect irradiance only, not the final surface colour."""
import json
import numpy as np
from shoot import sync_playwright,load,launch,shot,profile,out
def measure(browser,scene):
    page=load(browser,scene,480)
    frames={}
    for key,dark,off in [('on',False,False),('off',False,True),('dark',True,False),('darkOff',True,True),('again',False,False)]:
        im,stats=shot(page,2.64,'gi' if off else '','close',dark=dark,probe=True)
        frames[key]=stats
    page.close()
    assert all(f['eye']==frames['on']['eye'] and f['focus']==frames['on']['focus'] for f in frames.values())
    s={k:np.array(v['probe']) for k,v in frames.items()}
    delta=(s['on']-s['off'])-(s['dark']-s['darkOff'])
    repeat=float(np.abs(s['on']-s['again']).max())
    assert np.isfinite(list(s.values())).all() and repeat<=.0001
    active=bool(delta.max()>.0001 and delta.min()>=-.0001 and max(s['off'].max(),s['darkOff'].max())<=.0001)
    print(scene,delta,repeat,active,flush=True)
    return dict(stats=frames,delta=delta.tolist(),repeat=repeat,responds=active)
if __name__=='__main__':
    with sync_playwright() as pw:
        b=launch(pw)
        rows={s:measure(b,s) for s in profile['rooms']}
        (out/'receivers.json').write_text(json.dumps(dict(browser=b.version,time=2.64,width=480,view='close',rooms=rows),indent=2)+'\n')
        b.close()

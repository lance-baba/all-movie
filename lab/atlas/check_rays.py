"""Counterfactual light bakes. Match ray origins and random seeds between runs."""
import json
from pathlib import Path
import numpy as np
from bake import root,cfg,trace
from build import out
def test(id):
 baseline=trace(id,save=False)
 dark=trace(id,save=False,floor_factor=.08)
 clear=trace(id,save=False,occlude=False)
 # The two coefficients used by the player must reproduce the independent rebake.
 def energy(a):
  return a[...,:3]+a[...,3:6]
 cached=np.fromfile(root/'cache'/f'{id}.bin','u1').reshape(2,30,6,9,18,3).transpose(0,1,3,4,2,5)
 expected=baseline[...,:3]+.08*baseline[...,3:6]
 abs_error=abs(energy(dark)-expected)
 transfer=(cached.astype(float)/255)**2
 quant=abs(transfer[0]+.08*transfer[1]-expected)
 regenerated=np.rint(255*np.clip(np.sqrt(baseline[...,:6]),0,1)).astype('u1')
 mismatch=np.abs(np.concatenate(list(cached),-1).astype('i2')-regenerated)
 q=dict(equal_cache=bool(mismatch.max()==0),max_bin_difference=int(mismatch.max()),
        baseline=float(energy(baseline).mean()),dark_rebake=float(energy(dark).mean()),
        direct_occlusion_removed=float(energy(clear).mean()),mean_second=float(baseline[...,6:].mean()),
        float_error=float(abs_error.mean()),texture_error=float(quant.mean()),p99_texture_error=float(np.percentile(quant,99)))
 assert q['dark_rebake']<q['baseline']<q['direct_occlusion_removed']
 assert q['mean_second']>0 and q['float_error']<1e-5 and q['texture_error']<.002 and q['max_bin_difference']<=1,q
 print(id,q,flush=True)
 return q
if __name__=='__main__':
 results={s:test(s) for s in cfg['rooms']}
 (out/'ray-check.json').write_text(json.dumps(results,indent=2)+'\n')

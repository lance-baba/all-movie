"""Stage checked assets locally without modifying any remote."""
import json,zipfile,shutil
from PIL import Image
from build import out,root,profile
from proof import digest,verify,require
from film import lock,sha,validate,sample_times
def stage():
 plan=json.loads((root/'example.json').read_text())
 timeline=validate(plan)
 key=sha(json.dumps(plan,ensure_ascii=False,sort_keys=True).encode())[:12]
 masters={}
 for scene,index in [('rail',0),('fuel',121),('works',266)]:
  master=out/'masters'/f'{key}-1920-2'/f'{index:06}.png'
  cut,k=timeline[index]
  meta=json.loads(master.with_suffix('.json').read_text())
  require(cut['scene']==scene and meta['shot']==cut['id'] and meta['times']==sample_times(cut,k,2),'wrong frame')
  require(meta['look']==lock() and digest(master)==meta['sha256'],'wrong master')
  with Image.open(master) as im:require(im.size==(1920,960),'master size')
  masters[scene]=master
 results=verify()
 rays=json.loads((out/'ray-check.json').read_text())
 require(set(rays)==set(profile['rooms']),'missing ray report')
 for v in rays.values():
  require(v['dark_rebake']<v['baseline']<v['direct_occlusion_removed'] and v['texture_error']<.002,'counterfactuals')
 with Image.open(out/'reel.webp') as reel:
  require(reel.n_frames==60 and reel.size==(432,216),'bad reel')
  for i in range(reel.n_frames):
   reel.seek(i);reel.load();require(reel.info['duration']==100,'timing')
 site=out/'site';site.mkdir(exist_ok=True)
 review=out/'review';review.mkdir(exist_ok=True)
 (review/'results.json').write_text(json.dumps(results,indent=2)+'\n')
 required=['ray-check','paths','vehicle','sampler','receivers']
 evidence={k:json.loads((out/(k+'.json')).read_text()) for k in required}
 for s in profile['rooms']:
  require(evidence['sampler'][s]<.003,'probe lookup differs from CPU')
  require(set(evidence['paths'][s])=={'main','close','reverse'},'missing path')
  for path in evidence['paths'][s].values():
   require(path['poses']==145 and path['nearest_axis_m']>.05 and path['nearest_grid_m']>.09 and path['center_m']>.3,'clearance')
  require(rays[s]['max_bin_difference']<=1 and rays[s]['mean_second']>0 and rays[s]['float_error']<1e-5,'ray check')
  require(digest(root/'cache'/(s+'.bin'))==json.loads((root/'cache'/(s+'.json')).read_text())['cache_sha256'],'wrong bake')
 car=evidence['vehicle']
 require(len(car['tire_gaps_mm'])==4 and max(abs(x) for x in car['tire_gaps_mm'])<3 and car['base_gap_m']>.5 and min(car['nearest_hit_m'])>.2,'car placement')
 receivers=evidence['receivers']['rooms']
 require(set(receivers)==set(profile['rooms']) and sum(v['responds'] for v in receivers.values())>=2,'insufficient close-up response')
 if (out/'crossrun.json').exists():
  prior=json.loads((out/'crossrun.json').read_text())
  runs=json.loads((out/(prior['scene']+'.json')).read_text())['runs']
  require(set(runs)==set(prior['images']) and all(x['current']==runs[k]['sha256'] and x['mae']<=.06 for k,x in prior['images'].items()),'cross-run report')
  required.append('crossrun')
 for item in required:
  filename=item+'.json'
  shutil.copyfile(out/filename,review/filename)
 shutil.copyfile(root/'gallery.html',site/'index.html')
 shutil.copyfile(root/'compare.html',site/'compare.html')
 shutil.copyfile(out/'reel.webp',site/'reel.webp')
 for scene,master in masters.items():
  shutil.copyfile(master,site/f'{scene}-1920.png')
  shutil.copyfile(master.with_suffix('.json'),review/f'{scene}-1920.json')
 for id in profile['rooms']:
  shutil.copyfile(out/f'{id}.json',review/f'{id}.json')
  shutil.copyfile(out/f'{id}.html',site/f'{id}.html')
  for tag in ['main','close','reverse','aging','air','gi','wet']:
   pic=f'{id}-{tag}.webp'
   shutil.copyfile(out/pic,site/pic)
   if tag in ['main','close']:shutil.copyfile(out/pic,review/pic)
  with zipfile.ZipFile(site/f'{id}-proof.zip','w',compression=zipfile.ZIP_DEFLATED) as z:
   for k in json.loads((review/f'{id}.json').read_text())['runs']:
    f=out/'proof'/f'{id}-{k}.png'
    z.write(f,'proof/'+f.name)
   for f in ['lock.json','profile.json','cache/'+id+'.json']:z.write(root/f,f)
   for f in [id+'.json','results.json',*[k+'.json' for k in required]]:z.write(review/f,f)
 print('Verified',list(results['scenes']))
if __name__=='__main__':stage()

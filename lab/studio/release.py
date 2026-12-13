"""Recheck raw shot pairs before staging the independent Pages directory."""
import json,shutil,zipfile
from collections import defaultdict
from PIL import Image
from audit import sha,mae,np,out,root
from film import lock
from build import build
def verify():
    lock()
    scores={}
    coverage=defaultdict(list)
    for group in ['rooms','roads']:
        report=json.loads((out/(group+'.json')).read_text())
        assert report['profile']==sha((root/'profile.json').read_bytes())
        assert report['player']==sha(build(group=='roads').encode())
        for scene,row in report['scenes'].items():
            frames=row['frames']
            def read(tag):
                item=frames[tag]
                with Image.open(out/'proof'/f'{scene}-{tag}.png') as im:
                    assert im.format=='PNG' and im.size==(960,480) and im.mode=='RGB'
                    assert item['sha256_rgb']==sha(im.tobytes()) and item['gl']==0
                    assert item['t']==2.64 and not item['view']
                    assert item['skip']==('' if tag in ('main','repeat') or (scene=='depot' and tag=='torch') else tag)
                    assert bool(item['params'].get('torch'))==(scene=='depot' and tag=='torch')
                    return np.array(im)
            base=read('main')
            noise=mae(base,read('repeat'))
            assert noise==row['repeat'] and noise<.06 and row['movement']>.035
            for k,v in row['switches'].items():
                m=mae(base,read(k))
                assert m==v and m>max(noise*3,.0005)
                coverage[k].append(scene)
            scores[scene]=dict(change=row['switches'],repeat=noise,movement=row['movement'])
    assert set(scores)=={'depot','pump','garage','tunnel','bridge'}
    assert set(coverage)==set('detail weathering air contact gi wet shadows grade torch paint glass environment shadow legacy'.split())
    assert all(len(set(items))>=2 for items in coverage.values())
    return dict(lock=lock(),coverage=coverage,scores=scores)
if __name__=='__main__':
    results=verify()
    site=out/'site';site.mkdir(exist_ok=True)
    review=out/'review';review.mkdir(exist_ok=True)
    (review/'summary.json').write_text(json.dumps(results,indent=2)+'\n')
    for name in ['rooms','roads']:
        shutil.copyfile(out/(name+'.json'),review/(name+'.json'))
        shutil.copyfile(out/(name+'.html'),site/(name+'.html'))
    shutil.copyfile(root/'gallery.html',site/'index.html')
    for scene in results['scores']:
        for tag in (['main','close','reverse','air','detail'] if scene in ['pump','depot'] else ['main','close','rear','legacy']):
            name=f'{scene}-{tag}.webp'
            shutil.copyfile(out/name,site/name)
        shutil.copyfile(out/f'{scene}-main.webp',review/f'{scene}-main.webp')
    with Image.open(out/'reel.webp') as reel:
        assert reel.n_frames==80 and reel.size==(480,240)
        for i in range(80):
            reel.seek(i);reel.load()
            assert reel.info['duration']==100
    shutil.copyfile(out/'reel.webp',site/'reel.webp')
    plan=json.loads((root/'example.json').read_text())
    key=sha(json.dumps(plan,ensure_ascii=False,sort_keys=True).encode())[:12]
    master=out/'masters'/f'{key}-1920-2'/'000000.png'
    meta=json.loads(master.with_suffix('.json').read_text())
    assert meta['look']==results['lock'] and meta['sha256']==sha(master.read_bytes())
    shutil.copyfile(master,site/'depot-1920.png')
    shutil.copyfile(master.with_suffix('.json'),review/'depot-1920.json')
    with zipfile.ZipFile(site/'evidence.zip','w',compression=zipfile.ZIP_DEFLATED) as z:
        for f in sorted((out/'proof').glob('*.png')):z.write(f,'proof/'+f.name)
        for f in sorted(review.glob('*.json')):z.write(f,f.name)
        for f in ['lock.json','profile.json']:z.write(root/f,f)
    print(json.dumps(results['scores'],indent=2))

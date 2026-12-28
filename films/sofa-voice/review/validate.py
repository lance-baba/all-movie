"""Verify and bind actual playback & delivery data, without implying a screening by a third party."""
import hashlib,json,subprocess as sp,sys
from pathlib import Path
def sha(f):return hashlib.sha256(Path(f).read_bytes()).hexdigest()
def get(n):return json.loads(Path('review',n+'.json').read_text())
def gate(q):sp.run(['python','-B','../../skills/cinematic/gate.py','.',q],check=True)
gate('plan')
web=get('playback')
assert web['playback'][:5]==[60,720,1280,1,True] and web['archive']['file_count']==6 and web['decoded_audio']>0
assert len(web['jumps'])==4 and not web['errors'] and web['direct_seek']>56.8 and len(web['ranges'])==6
assets={'':'watch/index.html','download.mp4':'film.mp4','film.mp4':'film.mp4','cover.jpg':'watch/cover.jpg','credits.txt':'CREDITS.md','post.txt':'watch/post.txt','script.txt':'PUBLISH.md','zh.srt':'zh.srt'}
assert {p:sha(f) for p,f in assets.items()}==web['hashes']
assert web['archive']['sha256']==hashlib.sha256(sp.check_output(['/usr/bin/python3','-IS','watch/bundle.py'])).hexdigest()
assert get('audio')['true_peak']<0 and get('frames')['frame_count']==720 and get('frames')['original_inserts']==217
assert get('decode')['size']==Path('film.mp4').stat().st_size and get('render')['master']==sha('film.mp4')
assert len(get('voice'))==19
paths=set(assets.values())|{'SCRIPT.md','CREDITS.md','REVIEW.md','bed.m4a','lock.json','watch/design.py','watch/bundle.py'}
paths.update(str(p) for p in Path('review').glob('*') if p.is_file() and p.name!='results.json')
Path('SHA256SUMS').write_text(''.join(sha(p)+'  '+p+'\n' for p in sorted(paths)))
technical={k:'review/'+k+'.json' for k in ('decode','frames','playback','audio')}
technical.update(cuts='review/frames.jpg',dialogue='review/dialogue.jpg',phone='review/phone.jpg')
record=dict(technical=technical,technical_pass=True,digest=sha('SHA256SUMS'),lock=sha('lock.json'),normal_speed_review=dict(passed=False),art_direction=dict(passed=False))
def save():Path('review/results.json').write_text(json.dumps(record,indent=2)+'\n')
save()
gate('preview')
if len(sys.argv)==2 and sys.argv[1]=='--reviewed':
    for key,name in [('normal_speed_review','review/screening.md'),('art_direction','review/direction.md')]:
        assert sha('film.mp4') in Path(name).read_text()
        record[key]=dict(passed=True,record=name)
    save()
    gate('release')

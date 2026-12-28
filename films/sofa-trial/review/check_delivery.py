"""Bind an already verified preview to the local downloads and the playback audit."""
import hashlib,json,zipfile,subprocess as sp
from pathlib import Path
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def read(p):return json.loads(Path(p).read_text())
sp.run(['python','-B','../../skills/cinematic/gate.py','.','plan'],check=True)
movie='sofa-60.mp4'
items={'':'watch/index.html','sofa-60.mp4':movie,'download.mp4':movie,'sofa-60.zip':'watch/sofa-60.zip','cover.jpg':'watch/cover.jpg','credits.txt':'CREDITS.md'}
web=read('review/playback.json')
assert web['hashes']=={k:sha(p) for k,p in items.items()}
assert not web['errors'] and web['playback'][:5]==[60,270,480,1,True]
assert len(web['ranges'])==6 and len(web['jumps'])==4 and web['direct_seek']>56
assert read('review/frames.json')['frame_count']==720 and read('review/audio.json')['true_peak']<0
assert read('review/decode.json')['size']==Path(movie).stat().st_size
with zipfile.ZipFile(items['sofa-60.zip']) as z:
    for n in [movie,'CREDITS.md','minute/zh.srt']:assert z.read(Path(n).name)==Path(n).read_bytes()
files=set(items.values())|{'minute/zh.srt','SCRIPT.md','board.tsv','assets.tsv','REVIEW.md','lock.json'}
files.update(str(f) for f in Path('review').glob('*') if f.name!='results.json' and f.is_file())
Path('SHA256SUMS').write_text(''.join(sha(f)+'  '+f+'\n' for f in sorted(files)))
t={k:'review/'+k+'.json' for k in ['decode','frames','audio','playback']}
t.update(cuts='review/frames.jpg',dialogue='review/dialogue.jpg',phone='review/phone.jpg')
result=dict(technical=t,digest=sha('SHA256SUMS'),lock=sha('lock.json'),technical_pass=True,normal_speed_review=dict(passed=False),art_direction=dict(passed=False))
Path('review/results.json').write_text(json.dumps(result,indent=2)+'\n')

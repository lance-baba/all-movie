import json,hashlib,os,subprocess as sp
from pathlib import Path
sha=lambda name:hashlib.sha256(Path(name).read_bytes()).hexdigest()
def read(name): return json.loads(Path('review/'+name+'.json').read_text())
assert read('repeat')['identical']
assert len(read('dialogue')['lines'])==62
assert read('playback')['end']['time']==180
assert read('motion')['frames_checked_vs_render']==4320 and read('motion')['static_segment_crossings']==0
assert read('frames')['take']==[[0,4319]] and read('decode')['film.mp4'][0]['nb_frames']=='4320'
assert 'stereo' in read('audio') and 'mono' in read('audio')
files=['index.html','film.mp4','cover.jpg','zh.srt','post/mix.py','post/finish.py','review/route.csv','post/bed.m4a','script.tsv','props.tsv','review/motion.json','review/repeat.json','review/dialogue.json']
Path('SHA256SUMS').write_text(''.join(f'{sha(f)}  {f}\n' for f in files))
report={'technical':{k:'review/'+k+('.jpg' if k=='cuts' else '.json') for k in ('cuts','audio','frames','decode','playback')},
 'digest':sha('SHA256SUMS'),'lock':sha('lock.json'),'technical_pass':True,'normal_speed_review':{'passed':False},'art_direction':{'passed':False}}
Path('review/results.json').write_text(json.dumps(report,indent=2)+'\n')
sp.run(['python','../../skills/cinematic/gate.py','.','preview'],check=True)

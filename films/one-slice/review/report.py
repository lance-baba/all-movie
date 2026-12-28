import json,hashlib,os,subprocess as sp
from pathlib import Path
sha=lambda name:hashlib.sha256(Path(name).read_bytes()).hexdigest()
def read(name): return json.loads(Path('review/'+name+'.json').read_text())
assert read('hands')['frames']==4320 and read('hands')['arms']==4
assert read('repeat')['identical'] and len(read('repeat')['order'])==28
assert len(read('dialogue')['lines'])==62
play=read('playback')
assert play['end']['time']==180 and play['end']['error'] is None
assert len([k for k in play if k.startswith('cue ')])==14
assert play['source']!='mobile.mp4' or play['synchronized_compare']['time']==8
assert read('motion')['frames_checked_vs_render']==4320 and read('motion')['static_segment_crossings']==0
assert read('frames')['take']==[[0,4319]] and read('decode')['film.mp4'][0]['nb_frames']=='4320'
assert 'stereo' in read('audio') and 'mono' in read('audio')
files=['review/MOCAP.md','review/splice_check.py','review/splice.json','post/pinch.py','review/hands.py','review/hands.json','post/retake.py','hands.h','review/compare.jpg','review/actions.jpg','review/playback.json','index.html','film.mp4','cover.jpg','zh.srt','post/mix.py','post/finish.py','review/route.csv','post/bed.m4a','script.tsv','props.tsv','review/motion.json','review/repeat.json','review/dialogue.json']
Path('SHA256SUMS').write_text(''.join(f'{sha(f)}  {f}\n' for f in files))
report={'technical':{k:'review/'+k+('.jpg' if k=='cuts' else '.json') for k in ('cuts','audio','frames','decode','playback','hands')},
 'digest':sha('SHA256SUMS'),'lock':sha('lock.json'),'technical_pass':True,'normal_speed_review':{'passed':False},'art_direction':{'passed':False}}
Path('review/results.json').write_text(json.dumps(report,indent=2)+'\n')
sp.run(['python','../../skills/cinematic/gate.py','.','preview'],check=True)

from pathlib import Path
import json, hashlib
def sha(f):
    return hashlib.sha256(f.read_bytes()).hexdigest()
def save(f,data):
    Path(f).write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')
from shoot import board,b
cuts=[[a,e-1] for (a,_,_),e in zip(board,[p[0] for p in board[1:]]+[4500])]
other=Path('../../lab/sunroom-detail')
(b/'board.h').write_text('Shot shots[]={'+','.join('{%d,%d,%d,"%s"}'%(a,e,ord(k),s) for (a,k,s),(_,e) in zip(board,cuts))+'};')
study=Path('../../lab/kitchen')
save('profile.json',dict(engine='cinema-08-09',study=str(study),sets={'kitchen':3},media='motion',fps=15,width=1280,height=720,frames=4500,cuts=cuts,second_set="sunroom-detail",features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ['.py','.h','.cpp','.sh','.js','.css','.html'] or f.name in ['profile.json','WORKSHEET.md','script.tsv','zh.srt','board.tsv']]
files += [Path(f) for f in json.loads((study/'lock.json').read_text())['files'] if f.startswith('../../lib/')]
files += [f for f in Path('../../lib/hand_motion').rglob('*') if f.suffix in ['.py','.npz','.json']]
files += [f for f in Path('../../lib/hand_contact').rglob('*') if f.suffix in ['.py','.h']]
files += [f for f in Path('../../lib/hand_pair').rglob('*') if f.suffix in ['.py','.json','.npz','.h']]
files += list(Path('mix').glob('*.py'))+list(Path('audio').glob('*.wav'))
files += [other/'review/proof.json',other/'lock.json']
save('lock.json',dict(secondProof=sha(other/'review/proof.json'),engine='cinema-08-09',core=sha(Path('../../lib/cinema/core.json')),proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(set(files))}))

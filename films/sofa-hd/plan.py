"""Lock the two checked sets, all animated tracks and the exact source of the original line reads."""
import hashlib,json,os
from pathlib import Path
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def put(k,v):Path(k).write_text(json.dumps(v,ensure_ascii=False,indent=2)+'\n')
study=Path('../../lab/sofa60')
src=json.loads((study/'lock.json').read_text())
b=Path(os.environ['B'])
board=[x.split('\t',2) for x in Path('board.tsv').read_text().splitlines()]
cuts=[(int(a[0]),int(e[0])-1) for a,e in zip(board,board[1:]+[[720]])]
(b/'board.h').write_text('Shot shots[]={'+','.join('{%d,%d,"%s"}'%(a,e,row[1]) for (a,e),row in zip(cuts,board))+'};\n')
put('profile.json',dict(engine=src['engine'],study=str(study),sets={'sunroom':3,'lift':5},media='motion',fps=12,width=720,height=1280,frames=720,cuts=cuts,features={}))
files=[f for f in Path('.').iterdir() if f.suffix in ('.py','.cpp','.h','.sh','.tsv','.html') or f.name in ('profile.json','WORKSHEET.md','SCRIPT.md','CREDITS.md')]
files += [Path(p) for p in src['files'] if p.startswith('../../lib/')]
files += [f for f in Path('minute').rglob('*') if f.suffix in ('.py','.srt','.tsv','.wav','.mp3')]
files += [f for s in ['hand_motion','hand_pair','hand_contact'] for f in Path('../../lib',s).rglob('*') if f.suffix in ['.json','.npz','.py','.h']]
put('lock.json',dict(engine=src['engine'],core=src['core'],proof=sha(study/'review/proof.json'),files={str(f):sha(f) for f in sorted(set(files))}))

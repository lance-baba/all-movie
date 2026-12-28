"""Conform selected full-shot pickups; validate every source packet on output."""
from pathlib import Path
import os,hashlib,subprocess as sp,json,sys
b=Path(os.environ['B'])
picks=[('full',0,660),('stride',660,710),('full',710,838),('firstSound',838,876),('full',876,980),('secondSound',980,1019),('full',1019,1825),('peel',1825,1932),('full',1932,2700)]
cuts=json.loads(Path('profile.json').read_text())['cuts']
bound={a for a,_ in cuts}|{2700}
assert all(a in bound and e in bound for n,a,e in picks)
assert all(left[2]==right[1] for left,right in zip(picks,picks[1:]))
playlist=['ffconcat version 1.0']
for i,(n,a,e) in enumerate(picks):
    playlist.append('file '+n+'.mp4')
    if n=='full':
        if a:playlist.append(f'inpoint {a/15:.6f}')
        if e<2700:playlist.append(f'outpoint {e/15-.001:.6f}')
    playlist.append(f'duration {(e-a)/15:.6f}')
(b/'edit.ffconcat').write_text('\n'.join(playlist)+'\n')
if len(sys.argv)>1 and sys.argv[1]=='list':
    exit(0)
def log(file):
    return (b/(file+'.log')).read_text().splitlines()
for n,a,e in picks:
    if n=='full':continue
    lines=log(n)
    assert [int(r.split()[1]) for r in lines if r.startswith('LENS ')]==list(range(a,e))
    assert all(r.split()[-1]=='0' for r in lines if r.startswith('ROUTE '))
# Retain a diagnostic track for the conform and leave the base take untouched.
keyed={}
for n,a,e in picks:
    for line in log(n):
        if line.startswith(('LENS ','ROUTE ','IK ')):
            key=int(line.split()[1])
            if a<=key<e:keyed.setdefault(key,[]).append(line)
assert sorted(keyed)==list(range(2700))
(b/'conform.log').write_text(''.join(x+'\n' for i in range(2700) for x in keyed[i]))
if not Path('film.mp4').exists():exit(0)
def hashes(name):
    data=sp.check_output(['ffmpeg','-v','error','-i',str(name),'-map','0:v:0','-c','copy','-bsf:v','h264_mp4toannexb','-f','framehash','-hash','sha256','-'])
    return [r.split(',')[-1].strip() for r in data.decode().splitlines() if not r.startswith('#')]
src={n:hashes(b/(n+'.mp4')) for n in set(n for n,_,_ in picks)}
expected=[]
for n,a,e in picks:expected.extend(src[n][a:e] if n=='full' else src[n])
dst=hashes('film.mp4')
assert len(dst)==len(expected)==2700,(len(dst),len(expected))
assert expected==dst,[i for i,(x,y) in enumerate(zip(expected,dst)) if x!=y][:10]
Path('review/conform.json').write_text(json.dumps({'video_packets_verified':len(dst),'sources_end_exclusive':picks,'packet_manifest':hashlib.sha256(''.join(dst).encode()).hexdigest()},indent=2)+'\n')
print('PASS frame order',len(dst))

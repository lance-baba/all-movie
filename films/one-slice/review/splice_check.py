"""Verify the old and new episodes at the two edit boundaries and across the whole take."""
import hashlib,sys,subprocess as sp,json
from pathlib import Path

def samples(file,stream='v'):
    data=sp.check_output(['ffprobe','-v','error','-select_streams',stream+':0','-show_packets',
        '-show_data_hash','sha256','-show_entries','packet=pts_time,dts_time,duration_time,data_hash',
        '-of','json',file],text=True)
    return json.loads(data)['packets']
def frames(file):
    lines=sp.check_output(['ffmpeg','-nostdin','-v','error','-threads','2','-i',file,
        '-map','0:v:0','-fps_mode','passthrough','-f','framehash','-'],text=True)
    return [l for l in lines.splitlines() if not l.startswith('#')]
old=sys.argv[1]
new='film.mp4'
a,b=samples(old),samples(new)
assert len(a)==len(b)==4320
assert a[:864]==b[:864] and a[1056:]==b[1056:]
assert sorted(float(p['pts_time']) for p in a)==sorted(float(p['pts_time']) for p in b)
assert samples(old,'a')==samples(new,'a')
x,y=frames(old),frames(new)
assert len(x)==len(y)==4320 and x[:864]==y[:864] and x[1056:]==y[1056:]
changed=[i for i in range(len(x)) if x[i]!=y[i]]
assert len(changed)>0
record=dict(compare_to=hashlib.sha256(Path(old).read_bytes()).hexdigest(),current=hashlib.sha256(Path(new).read_bytes()).hexdigest(),
            total=4320,replaced=[864,1055],outside_identical=4128,changed_frames=len(changed),
            first_change=changed[0],last_change=changed[-1],audio_packets_and_timestamps_identical=True)
print(record)
Path('review/splice.json').write_text(json.dumps(record,indent=2)+'\n')

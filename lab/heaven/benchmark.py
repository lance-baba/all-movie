"""Compare two full, independently compiled passes on the same inputs."""
from contextlib import redirect_stdout
from pathlib import Path
import json,math,sys
from review import check,FRAMES
from check_research import verify_source
from screen import audit
from continuity import lock,summary

def timing(folder,reference):
    rows=(folder/'track.csv').read_text().splitlines()
    check([int(x.split()[1]) for x in rows if x.startswith('done ')]==list(FRAMES),'frame sequence')
    cost=[x.split(',') for x in rows if x.startswith('cost,')]
    check(len(cost)==1 and cost[0][1]==str(int(reference)),'wrong mode')
    start,hero,alltime=map(float,cost[0][2:])
    check(0<start and 0<hero and math.isfinite(alltime) and alltime>start+hero,'invalid time')
    return dict(setup=start,main_views=hero,all_views_after_setup=alltime-start,whole_run=alltime)

def solved(folder):
    lines=(folder/'track.csv').read_text().splitlines()
    counts=[int(row.split(',')[1]) for row in lines if row.startswith('rock,')]
    check(len(counts)==1 and counts[0]>0,'missing rock lighting count')
    return counts[0]

def compare(a,b):
    check(a.resolve()!=b.resolve(),'separate captures required')
    lock()
    check(summary(a)==summary(b),'camera')
    with redirect_stdout(sys.stderr):
        data=audit(a)
        check(data==audit(b),'images or sources changed')
    verify_source(data[0])
    old,new=timing(a,True),timing(b,False)
    before,after=solved(a),solved(b)
    check(after<before,'no static lighting reuse')
    print(json.dumps(dict(rock_solves=dict(reference=before,optimized=after),source=data[0]['source'],identical_rgb=len(data[0]['rgb']),
       reference_seconds=old,optimized_seconds=new,
       seconds_saved_percent={k:round(100*(1-new[k]/old[k]),2) for k in old}),indent=2))

if __name__=='__main__':
    compare(*map(Path,sys.argv[1:]))

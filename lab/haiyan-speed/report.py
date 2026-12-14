"""Record real wall times. Checks happen before numbers are released."""
from bake import P, sha, read, check, json, sys, scene
from statistics import median
import subprocess as sp

def stream_digest(path):
    return sp.check_output(['ffmpeg','-v','error','-xerror','-i',path,'-map','0:v:0','-an',
        '-pix_fmt','rgb24','-f','hash','-hash','sha256','-'],text=True).strip()

def report(original,layers,standard,changed,control):
    expected=read(scene/'review/audit.json')['rawFrameHashes']
    base=original/'trials/0'
    files=[base/f'{i}.ppm' for i in range(72)]
    check([sha(p) for p in files]==expected,'reference drift')
    times=[(base/'control128.ppm').stat().st_mtime]+[p.stat().st_mtime for p in files]
    periods=[b-a for a,b in zip(times,times[1:])]
    check(min(periods)>0,'not the original file timestamps')
    originalMovie=scene/'action-takes/haiyan-ramp-v1/preview.mp4'
    before=stream_digest(originalMovie)
    originalSeconds=sum(periods)
    raw=read(layers/'layers.json')
    first=raw['frames']
    cold=sum(f['seconds'] for f in first)
    check([f['rgb'] for f in first]==expected,'full bake mismatch')
    def bench(dst,identical):
        r=read(dst/'measurements.json')
        movie=dst/'haiyan.mp4'
        check(sha(movie)==r['output'] and sha(dst/'pilot.mp4')==r['pilot'],'changed movie')
        matches=sum(a==b['rgb'] for a,b in zip(expected,r['frames']))
        check(matches==(72 if identical else 0),'unexpected matches')
        decoded=stream_digest(movie)
        check((decoded==before)==identical,'decoded pixels')
        row={k:v for k,v in r.items() if k!='frames'}
        row.update(rawMatches=matches,decodedRGB=decoded,
                   medianFrame=median(f['seconds'] for f in r['frames']),
                   versusOriginalEstimate=originalSeconds/r['throughMux'],
                   versusNewIntegration=cold/r['throughMux'])
        return row
    standardRun=bench(standard,True)
    rainRun=bench(changed,False)
    probes=read(control/'independent.json')
    check([x['frame'] for x in probes]==[0,35,55,71],'missing probes')
    for row in probes:
        check(row['full']==row['deferred']==read(changed/'measurements.json')['frames'][row['frame']]['rgb'],
              'different direct edit')
    return dict(reference=dict(decodedRGB=before,originalMP4=sha(originalMovie),timeEstimate=originalSeconds,
                         method='control128.ppm mtime to 71.ppm mtime; includes CPU contention',
                         medianInterval=median(periods),intervals=periods),
                integrated=dict(seconds=cold,medianFrame=median(f['seconds'] for f in first),
                                layerBytes=sum(f['bytes'] for f in first),
                                ratioOfMedians=median(periods)/median(f['seconds'] for f in first)),
                standard=standardRun,doubleRain=rainRun,independentChecks=probes)
if __name__=='__main__':
    result=report(*(P(p).resolve() for p in sys.argv[1:]))
    print(json.dumps(result,indent=2))

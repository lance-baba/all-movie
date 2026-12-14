"""Render authentic 3D rain over previously integrated linear light, then encode."""
from bake import P, sp, os, sys, sha, json, clock, check, read, scene, binding
import argparse, tempfile

def validated_manifest(cache,bin,root):
    run=read(root/'layers.json')
    check(run['binding']==binding(cache,bin),'scene or executable changed, rebuild')
    gold=read(scene/'review/audit.json')['rawFrameHashes']
    rows=run['frames']
    check(len(rows)==72 and [r['rgb'] for r in rows]==gold,'wrong full-render sequence')
    for i,r in enumerate(rows):
        check(r['frame']==i and (root/f'{i}.raw').stat().st_size==r['bytes'],'layer length')
    return rows

def finish(bin,root,row,dest,amount,brightness,drops):
    raw=root/f"{row['frame']}.raw"
    check(sha(raw)==row['layer'],'stale layer '+str(raw))
    before=clock()
    sp.run([bin/'finish','1600','7',dest,str(amount),str(brightness),str(drops)],
           env=dict(os.environ,LAYER=str(raw)),check=True,stderr=sp.DEVNULL)
    sec=clock()-before
    digest=sha(dest)
    if (amount,brightness,drops)==(1,1,135000):
        check(digest==row['rgb'],'output mismatch at '+str(row['frame']))
    return dict(frame=row['frame'],seconds=round(sec,6),rgb=digest)

def execute(cache,bin,root,dst,amount,brightness,drops,sound):
    check(0<=amount<=4 and .1<=brightness<=4 and 0<=drops<=540000,'parameters out of range')
    check(os.getenv('OMP_NUM_THREADS')=='4','use four threads')
    start=clock()
    rows=validated_manifest(cache,bin,root)
    dst.mkdir(exist_ok=False)
    video=dst/'pilot.mp4'
    report=[]
    with tempfile.TemporaryDirectory(dir=dst) as tmp:
        ppm=P(tmp)/'image.ppm'
        cmd=['ffmpeg','-v','error','-n','-f','image2pipe','-framerate','24',
             '-vcodec','ppm','-i','-','-c:v','libx264','-crf','15','-pix_fmt','yuv420p',
             '-movflags','+faststart',video]
        with sp.Popen(cmd,stdin=sp.PIPE) as proc:
            try:
                for row in rows:
                    result=finish(bin,root,row,ppm,amount,brightness,drops)
                    proc.stdin.write(ppm.read_bytes())
                    report.append(result)
            finally:
                proc.stdin.close()
            check(proc.wait()==0,'encoder')
    encoded=clock()-start
    source=scene/'action-takes/haiyan-ramp-v1/preview.mp4'
    out=dst/'haiyan.mp4'
    if sound:
        sp.run(['ffmpeg','-v','error','-n','-i',video,'-i',sound,'-map','0:v','-map','1:a',
                '-c:v','copy','-c:a','aac','-b:a','160k','-movflags','+faststart',out],check=True)
    else:
        sp.run(['ffmpeg','-v','error','-n','-i',video,'-i',source,'-map','0:v','-map','1:a',
                '-c','copy','-movflags','+faststart',out],check=True)
    total=clock()-start
    check(len(report)==72 and len({r['rgb'] for r in report})==72,'missing motion')
    data={'amount':amount,'brightness':brightness,'drops':drops,'renderSum':sum(r['seconds'] for r in report),
          'throughEncode':encoded,'throughMux':total,'pilot':sha(video),'output':sha(out),
          'matchesOriginalMP4':sha(source)==sha(out),'frames':report}
    (dst/'measurements.json').write_text(json.dumps(data,indent=2)+'\n')
    print({k:v for k,v in data.items() if k!='frames'})
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    for key in ('cache','bin','root','dst'):ap.add_argument(key,type=lambda x:P(x).resolve())
    ap.add_argument('--amount',type=float,default=1)
    ap.add_argument('--brightness',type=float,default=1)
    ap.add_argument('--drops',type=int,default=135000)
    ap.add_argument('--sound',type=P)
    execute(**vars(ap.parse_args()))

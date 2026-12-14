"""Optional lossless pilot cache for new 49-sample batches. Original studio gates stay in force."""
import argparse,hashlib,json,sys,subprocess as sp,tempfile
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'v10rc'))
import studio as st

def cached(folder,record,f):
    name=f'{f}.ppm'
    digest=record.get('retained',{}).get(name)
    evidence=record['files'].get(name)
    if evidence and digest:st.need(digest==evidence,'conflicting evidence')
    digest=evidence or digest
    if not digest:return None
    p=folder/name
    st.need(not p.is_symlink(),'symlink frame')
    if not p.exists() and not evidence:return None
    data=p.read_bytes()
    st.need(hashlib.sha256(data).hexdigest()==digest,'changed retained frame '+name)
    return data

def film(cache,cfg,row,a,b,frames,path,folder,record,retain=False):
    reused=[]
    with tempfile.TemporaryDirectory() as temp:
        with sp.Popen(['ffmpeg','-v','error','-n','-f','image2pipe','-framerate','24',
                       '-vcodec','ppm','-i','-','-c:v','libx264','-crf','15','-pix_fmt','yuv420p',
                       '-movflags','+faststart',path],stdin=sp.PIPE) as proc:
            try:
                for f in frames:
                    data=cached(folder,record,f)
                    if data is not None:reused.append(f)
                    else:
                        dest=folder/f'{f}.ppm' if retain else Path(temp)/'frame.ppm'
                        st.render(cache,cfg,row,a,b,f,dest)
                        data=dest.read_bytes()
                        if retain:record['retained'][dest.name]=hashlib.sha256(data).hexdigest()
                    proc.stdin.write(data)
            finally:
                proc.stdin.close()
            st.need(proc.wait()==0,'encoding failed')
    return reused

def pilot(cache,cfg,row,a,b,folder,key):
    folder.mkdir(parents=True,exist_ok=False)
    peak=row['peak']
    names,masks=st.evidence(row,a,b)
    record=dict(key=key,shot=row['id'],files={},retained={},cacheProgram=st.sha(Path(__file__)))
    def take(f,name,mask):
        st.render(cache,cfg,row,a,b,f,folder/name,mask)
        record['files'][name]=st.sha(folder/name)
    for f in st.samples(a,b,peak):take(f,f'{f}.ppm',0)
    for mask in masks:take(peak,f'control{mask}.ppm',mask)
    movie=folder/'pilot.mp4'
    film(cache,cfg,row,a,b,st.window(a,b,peak),movie,folder,record,True)
    record['files'][movie.name]=st.sha(movie)
    st.need(set(record['files'])==set(names),'missing proof')
    (folder/'record.json').write_text(json.dumps(record,indent=2)+'\n')

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('command',choices=['pilot','batch'])
    ap.add_argument('study',type=Path)
    for name in ('plan','cache','trials','output'):
        ap.add_argument('--'+name,type=Path,required=name!='output')
    ap.add_argument('--shot',type=int)
    args=ap.parse_args()
    cache=args.cache.resolve()
    data,rows,key,cfg=st.plan(args.study,args.plan,cache)
    if args.command=='pilot':
        i=args.shot
        st.need(i is not None and 0<=i<len(rows),'choose a shot')
        return pilot(cache,cfg,rows[i],*data['cuts'][i],args.trials/str(i),key)
    st.clearance(args.trials,rows,data,key,cfg)
    out=args.output
    st.need(out,'missing output')
    out.mkdir(parents=True,exist_ok=False)
    receipt=dict(key=key,plan=st.sha(args.plan),shots={},reused={})
    for i,(a,b) in enumerate(data['cuts']):
        folder=args.trials/str(i)
        record=st.read(folder/'record.json')
        if 'retained' in record:
            st.need(record.get('cacheProgram')==st.sha(Path(__file__)),'cache code drift')
            allow={f'{f}.ppm' for f in st.window(a,b,rows[i]['peak'])}
            st.need(set(record['retained'])<=allow,'unknown frame')
        dest=out/f'{i}.mp4'
        receipt['reused'][i]=film(cache,cfg,rows[i],a,b,range(a,b+1),dest,folder,record)
        st.video(dest,b-a+1,cfg['width'])
        receipt['shots'][i]=st.sha(dest)
    (out/'batch.json').write_text(json.dumps(receipt,indent=2)+'\n')
if __name__=='__main__':main()

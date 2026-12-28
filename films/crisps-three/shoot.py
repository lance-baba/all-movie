"""One timing sheet for offline, audition, pickups and hand diagnostics."""
from pathlib import Path
import os,itertools,subprocess as sp,sys,json
b=Path(os.environ['B'])
fps=15
board=[(round(float(x)*fps),loc,shot,float(q),float(r),desc) for x,loc,shot,q,r,desc in
       (row.split(maxsplit=5) for row in Path('board.tsv').read_text().splitlines())]
stops=[p[0] for p in board[1:]]+[2700]
frames=[(i,k,s) for (a,k,s,*_),e in zip(board,stops) for i in range(a,e)]
assert len(frames)==2700 and all(f==i for i,(f,*_) in enumerate(frames))
def frames_for(mode):
    if mode=='stills':return [(a+e-1)//2 for (a,*_),e in zip(board,stops)]
    return list(range(2700))
if __name__=='__main__':
    sp.run(['python','-B','../../skills/cinematic/gate.py','.','plan'],check=True)
    mode=sys.argv[1] if len(sys.argv)>=2 else 'full'
    still=mode=='stills'
    dest=b/(mode+'.log')
    chosen=frames_for(mode) if len(sys.argv)<3 else list(map(int,sys.argv[2:]))
    w=int(os.environ.get('DIM','544' if still else '1280'))
    assert still or w==1280
    env=dict(os.environ,WIDTH=str(w),SPP='1',PUPIL='1',MOVIE_PIPE='1',CONTACT='1')
    enc=['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s',f'{w}x{w*9//16}','-framerate','15','-i','pipe:0']
    sub="subtitles=zh.srt:force_style='Fontname=Noto Sans CJK SC,Fontsize=17.4,Outline=1.28,Shadow=0.48,MarginV=14'"
    if still:
        enc+=['-q:v','2','-start_number','0',b/'frames/%03d.jpg']
    else:
        assert chosen==list(range(chosen[0],chosen[-1]+1))
        enc+=['-vf',f"hqdn3d=1.85:1.45:2.2:1.8,setpts=PTS+{chosen[0]},{sub},setpts=PTS-STARTPTS",
              '-threads','2','-c:v','libx264','-preset','veryfast','-crf','18','-pix_fmt','yuv420p',
              '-g','30','-keyint_min','4','-sc_threshold','0','-force_key_frames',','.join(f'{(a-chosen[0])/fps:.6f}' for a,*_ in board if chosen[0]<=a<=chosen[-1]),
              '-maxrate','3150k','-bufsize','4700k','-movflags','+frag_keyframe+empty_moov+default_base_moof',
              '-video_track_timescale','15000','-bf','0',b/(mode+'.mp4')]
    with open(dest,'w') as logs,sp.Popen(enc,stdin=sp.PIPE) as vid:
        for _,group in itertools.groupby(chosen,key=lambda i:frames[i][1]=='K'):
            seq=list(group)
            sp.run(['./film',*map(str,seq)],cwd=b,env=env,stdout=vid.stdin,stderr=logs,check=True)
        vid.stdin.close()
        assert vid.wait()==0

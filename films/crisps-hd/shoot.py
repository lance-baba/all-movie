"""One project timeline. The live scene and film export use the same frames."""
from pathlib import Path
import os,itertools,subprocess as sp,sys
b=Path(os.environ['B'])
board=[(round(float(x)*15),loc,shot) for x,loc,shot,_ in (r.split(maxsplit=3) for r in Path('board.tsv').read_text().splitlines())]
frames=[(i,k,s) for (i,k,s),e in zip(board,[p[0] for p in board[1:]]+[4500]) for i in range(i,e)]
assert len(frames)==4500 and [a for a,_,_ in frames]==list(range(4500))
if __name__=='__main__':
    sp.run(['python','-B','../../skills/cinematic/gate.py','.','plan'],check=True)
    still='stills' in sys.argv
    dest=b/('key.log' if still else 'full.log')
    chosen=[(a+e)//2 for (a,_,_),e in zip(board,[p[0] for p in board[1:]]+[4500])] if still else list(range(4500))
    if len(sys.argv)>2:chosen=list(map(int,sys.argv[2:]))
    env=dict(os.environ,WIDTH='1280',SPP='1',PUPIL='1',MOVIE_PIPE='1',CONTACT='1')
    enc=['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1280x720','-framerate','15','-i','pipe:0']
    enc+=(['-q:v','2','-start_number','0',b/'frames/%03d.jpg'] if still else ['-vf',"hqdn3d=1.9:1.55:2.35:1.9,subtitles=zh.srt:force_style='Fontname=Noto Sans CJK SC,Fontsize=17.2,Outline=1.25,Shadow=0.55,MarginV=15'",'-threads','2','-c:v','libx264','-preset','veryfast','-crf','19','-pix_fmt','yuv420p','-g','30','-keyint_min','8','-maxrate','3200k','-bufsize','4800k','-movflags','+frag_keyframe+empty_moov+default_base_moof','-video_track_timescale','15000','-bf','0',b/'picture.mp4'])
    with open(dest,'w') as logs,sp.Popen(enc,stdin=sp.PIPE) as vid:
        for _,group in itertools.groupby(chosen,key=lambda i:frames[i][1]=='K'):
            seq=list(group)
            sp.run(['./film',*map(str,seq)],cwd=b,env=env,stdout=vid.stdin,stderr=logs,check=True)
        vid.stdin.close()
        assert vid.wait()==0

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
    env=dict(os.environ,WIDTH='576',SPP='1',PUPIL='1',MOVIE_PIPE='1')
    enc=['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','576x324','-framerate','15','-i','pipe:0']
    enc+=(['-q:v','2','-start_number','0',b/'frames/%03d.jpg'] if still else ['-vf',"hqdn3d=1.6:1.3:2:1.7,scale=768:432:flags=lanczos,subtitles=zh.srt:force_style='Fontname=Noto Sans CJK SC,Fontsize=18,Outline=1.2,Shadow=0.5,MarginV=14'",'-threads','2','-c:v','libx264','-preset','veryfast','-crf','19','-pix_fmt','yuv420p','-g','30',b/'picture.mp4'])
    with open(dest,'w') as logs,sp.Popen(enc,stdin=sp.PIPE) as vid:
        for _,group in itertools.groupby(chosen,key=lambda i:frames[i][1]=='K'):
            seq=list(group)
            sp.run(['./film',*map(str,seq)],cwd=b,env=env,stdout=vid.stdin,stderr=logs,check=True)
        vid.stdin.close()
        assert vid.wait()==0

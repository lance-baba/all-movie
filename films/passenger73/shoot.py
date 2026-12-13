from pathlib import Path
import subprocess as sp,os,sys,json
d=Path(os.environ['D']).resolve()
sp.run(['python','../../skills/cinematic/gate.py','.','plan'],check=True)
cuts=json.loads(Path('profile.json').read_text())['cuts']
for i,(a,b) in enumerate([(1,7),(8,13),(14,20),(21,27),(28,34),(35,41)]):
 if i+1<int(sys.argv[1] if len(sys.argv)>1 else 1):continue
 tmp=f'master{i}.mp4'
 with sp.Popen(['./film',str(a),str(b),'1280','1','0'],cwd=d,stdout=sp.PIPE) as p:
  sp.run(['ffmpeg','-loglevel','error','-y','-f','rawvideo','-pix_fmt','rgb24','-s','1280x640','-r','24','-i','-','-vf','scale=out_color_matrix=bt709,format=yuv420p','-c:v','libx264','-preset','veryfast','-threads','2','-crf','14','-g','48','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709',tmp],cwd=d,stdin=p.stdout,check=True)
  assert p.wait()==0
 assert int(sp.check_output(['ffprobe','-v','error','-show_entries','stream=nb_frames','-of','csv=p=0',d/tmp]))==720
 print(f'PASS chapter {i+1}',flush=True)

import subprocess as sp,os,time,sys
from pathlib import Path
d=Path(os.environ['D'])
def enc(i):
 print('ENCODE',i,flush=True)
 vf=f"setpts=PTS+{i*30}/TB,hqdn3d=1.68:1.36:2.2:1.9,"
 if i==5:vf+='fade=t=out:st=177.4:d=2.6,'
 vf+='ass=subtitles.ass,setpts=PTS-STARTPTS,split[main][second];[second]scale=896:448:flags=lanczos[small]'
 cmd=['ffmpeg','-y','-threads','2','-loglevel','error','-i',d/f'master{i}.mp4','-filter_complex_threads','1','-filter_complex',vf]
 for stream,rate,crf in [('main',2900,20),('small',995,23)]:
  cmd+=['-map',f'[{stream}]','-c:v','libx264','-threads','2','-crf',str(crf),'-preset','fast','-g','48','-pix_fmt','yuv420p','-maxrate',f'{rate}k','-bufsize',f'{rate*2}k','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-movflags','+faststart',d/f'{stream}{i}.mp4']
 sp.run(cmd,check=True)
for i in range(int(sys.argv[1]),int(sys.argv[2])):
 while f'PASS chapter {i+1}' not in (d/'renderlog').read_text():time.sleep(3)
 enc(i)

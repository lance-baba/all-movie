from build import *
os.environ["SECOND"]="1"
compile_cpp('probe/stabilize.cpp','smooth')
for name,i in {'orbit':4,'street':2,'pump':3}.items():
 wd=d/'motion'/str(i)
 (wd/'quiet').mkdir(exist_ok=True)
 sp.run([d/'smooth',str(i)],cwd=wd,check=True)
 base=['ffmpeg','-v','error','-y','-framerate','24','-start_number',str(i*120),'-i','quiet/%03d.ppm','-frames:v','60',
   '-vf','scale=out_color_matrix=bt709,format=yuv420p','-c:v','libx264','-threads','4','-profile:v','high','-level:v','3.1',
   '-preset','fast','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709']
 sp.run(base+['-crf','16','-movflags','+faststart','quiet.mp4'],cwd=wd,check=True)
 size=(p/'site'/(name+'.mp4')).stat().st_size
 rate=int((size-1600)*8/2.5)
 for repeat in range(3):
  sp.run(base+['-b:v',str(rate),'-pass','1','-f','null','-'],cwd=wd,check=True)
  sp.run(base+['-b:v',str(rate),'-pass','2','-movflags','+faststart','equal.mp4'],cwd=wd,check=True)
  ratio=size/(wd/'equal.mp4').stat().st_size
  if .985<ratio<1.015:break
  rate=int(rate*ratio)
 print(name,ratio,flush=True)

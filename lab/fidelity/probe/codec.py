from assess import *
for name,i in [('orbit',4),('street',2),('pump',3)]:
 wd=d/'motion'/str(i)
 size=(p/'site'/(name+'.mp4')).stat().st_size
 rate=int((size-1600)*8/2.5)
 base=['ffmpeg','-v','error','-y','-framerate','24','-start_number',str(120*i),'-i','quiet/%03d.ppm','-frames:v','60',
       '-vf','scale=out_color_matrix=bt709:flags=lanczos+accurate_rnd,format=yuv420p','-c:v','libx264','-threads','4',
       '-profile:v','high','-level:v','3.1','-preset','medium','-x264-params','psy-rd=0.45,0:aq-mode=3:aq-strength=0.7:deblock=1,1',
       '-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-passlogfile','quality']
 for k in range(3):
  sp.run(base+['-b:v',str(rate),'-pass','1','-f','null','-'],cwd=wd,check=True)
  sp.run(base+['-b:v',str(rate),'-pass','2','-movflags','+faststart','quality.mp4'],cwd=wd,check=True)
  ratio=size/(wd/'quality.mp4').stat().st_size
  if .985<ratio<1.015:break
  rate=int(rate*ratio)
 f=decoded(wd/'quality.mp4')
 pairs=np.fromfile(p/str(i)/'matches.bin',np.float32).reshape(-1,7)
 ref=np.array(Image.open(p/str(i)/'hero.ppm').resize((1280,640),Image.Resampling.LANCZOS),dtype='f')
 err=compare(ref,f[30]);err['over80']=int((abs(ref-f[30]).max(axis=2)>80).sum())
 err['residual']=temporal(pairs,{t+k:luma(f[t+k].astype('f')) for t in (8,19,30,41,52) for k in [-1,0,1]})
 err['bytes']=(wd/'quality.mp4').stat().st_size
 err['hash']=sha(wd/'quality.mp4')
 print(name,ratio,err,flush=True)
 path=d/(name+'.json')
 row=json.load(open(path))
 row['qualityClip']=err
 path.write_text(json.dumps(row,indent=2)+'\n')

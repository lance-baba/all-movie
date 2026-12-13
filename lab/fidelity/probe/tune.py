from assess import *
compile_cpp('probe/stabilize.cpp','smooth')
for i in sys.argv[1:]:
 wd=d/'motion'/i
 for name in ['stable','strong','soft']:(wd/name).mkdir(exist_ok=True)
 sp.run([d/'smooth',i,'test'],cwd=wd,check=True)
 pairs=np.fromfile(p/i/'matches.bin',np.float32).reshape(-1,7)
 ref=np.array(Image.open(p/i/'hero.ppm').resize((1280,640),Image.Resampling.LANCZOS),dtype='f')
 for name in ['fine','stable','soft','strong']:
  def rgb(t):return np.array(Image.open(wd/name/f'{120*int(i)+t}.ppm'),dtype='f')
  print(i,name,compare(ref,rgb(30)),temporal(pairs,{t+k:luma(rgb(t+k)) for t in (8,19,30,41,52) for k in [-1,0,1]}),flush=True)

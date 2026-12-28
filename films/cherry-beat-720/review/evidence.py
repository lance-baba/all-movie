import numpy as np, os, json, csv, pathlib, subprocess as sp
from PIL import Image
base=pathlib.Path('review')
b=pathlib.Path(os.environ['B'])
cur=np.asarray([[float(x) for x in s.split()[1:]] for s in (b/'lenses.log').read_text().splitlines()])
assert cur.shape==(480,10) and np.array_equal(cur[:,0],np.arange(480))
cuts=json.load(open('profile.json'))['cuts']
def metrics(x):
 p=x[:,1:4]; d=x[:,4:7]-p
 yaw=np.degrees(np.unwrap(np.arctan2(d[:,0],-d[:,2])))
 pitch=np.degrees(np.arctan2(d[:,1],np.hypot(d[:,2],d[:,0])))
 return [np.ptp(yaw),np.ptp(pitch),np.max(np.abs(np.diff(yaw))),np.sum(np.linalg.norm(np.diff(p,axis=0),axis=1))]
y=np.array([metrics(cur[a:b+1]) for a,b in cuts])
with open(base/'motion.csv','w') as f:
 w=csv.writer(f)
 w.writerow(['in','out','yaw_span_deg','pitch_span_deg','max_yaw_step_deg','path_m'])
 for (a,c),v in zip(cuts,y):w.writerow([a,c]+[round(float(i),4)for i in v])
print('extremes',y.max(axis=0))
print('fixed views',sum(y[:,3]==0))
assert sum(y[:,3]==0)==8 and y[:,2].max()<1
prev=pathlib.Path('../cherry-beat/review/lens.csv')
if prev.is_file():
 old=np.loadtxt(prev,delimiter=',',skiprows=1)
 diff=np.abs(cur[::2,1:]-old[:,1:])
 assert diff.shape==(240,9) and np.max(diff)<.00002
 (base/'alignment.json').write_text(json.dumps(dict(reference=str(prev),matched_samples=len(old),absolute_max=float(np.max(diff)),reference_fps=12,master_fps=24),indent=2)+'\n')
 print('compared cameras',len(old),'max difference',np.max(diff))
ix=[12,16,19,84,125,154,164,169,170,174,178,182,215,280,340,418]
select='+'.join('eq(n\\,%s)'%k for k in ix)
im=np.frombuffer(sp.check_output(['ffmpeg','-v','error','-i','film.mp4','-vf','select='+select,'-vsync','0','-pix_fmt','rgb24','-f','rawvideo','-']),np.uint8).reshape(len(ix),1280,720,3)
out=Image.new('RGB',(4*270,480*8))
for j,k in enumerate(ix):
 for i,pic in enumerate([Image.open(b/f'3/frames/{k:03d}.ppm'),Image.fromarray(im[j])]):
  out.paste(pic.resize((270,480),Image.Resampling.LANCZOS),((j%2)*540+i*270,480*(j//2)))
out.save(base/'contacts.jpg',quality=94)
sp.run(['ffmpeg','-v','error','-y','-i','film.mp4','-vf',"select='between(n,160,183)',scale=180:320,tile=6x4",'-frames:v','1','-q:v','2',str(base/'demo.jpg')],check=True)

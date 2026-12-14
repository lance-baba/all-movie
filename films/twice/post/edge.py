"""Track the left enamel edge in decoded HD frames, separately from the drive signal."""
import numpy as np,subprocess as sp,os,json
from pathlib import Path
D=Path(os.environ['D'])
records=[]
for f in (6,27,51,891,936):
 data=sp.check_output(['ffmpeg','-v','error','-ss',str((f-2)/24),'-i',D/'site/twice.mp4','-frames:v','7','-vf','crop=320:96:304:300,format=gray','-f','rawvideo','-'])
 stripe=np.frombuffer(data,dtype='uint8').reshape(-1,96,320).astype('float32')
 threshold=(stripe[:,:,:28].mean()+stripe[:,:,-28:].mean())*.5
 edge=np.median(np.argmax(stripe>threshold,axis=2),axis=1)+304
 records.append(dict(frame=f,first_frame=f-2,edge_x_px=edge.tolist(),delta_on_hit=float(edge[2]-edge[1])))
print(records)
Path('review/edge.json').write_text(json.dumps(records,indent=2)+'\n')

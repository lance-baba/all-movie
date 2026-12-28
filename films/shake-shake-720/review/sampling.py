from PIL import Image
import numpy as np,os,json
from pathlib import Path
base=Path(os.environ['B']);info=[]
for n,crop in [(134,(135,510,510,760)),(237,(78,425,621,868)),(306,(235,481,515,776)),(438,(149,304,689,810))]:
 name='3/frames/%03d.ppm'%n
 def roi(src):return np.asarray(Image.open(src/name).crop(crop),dtype=np.float32)
 d=roi(base)-roi(base/'reference')
 info.append(dict(frame=n,box=crop,rmse=float(np.sqrt((d**2).mean())),absolute_p99=float(np.percentile(abs(d),99))))
Path('review/samples.json').write_text(json.dumps(dict(setting=12,reference=64,rgb8=info),indent=2)+'\n')
print(info)

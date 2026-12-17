"""Descriptive temporal checks. Includes camera motion, not a quality gate."""
import subprocess,sys,numpy as np
def decode(path):
    data=subprocess.check_output(['ffmpeg','-v','error','-i',path,'-f','rawvideo','-pix_fmt','gray','-'])
    return np.frombuffer(data,np.uint8).reshape(-1,360,640).astype(np.float32)
x=decode(sys.argv[1])
assert len(x)==36
print('source_frame,mean_luma,mean_absolute_change,side_change')
sides=np.r_[0:183,457:640]
for i,f in enumerate(x):
    change=abs(f-x[max(0,i-1)])
    if i and not change.any(): raise ValueError('duplicate')
    print(f'{182+i*2},{f.mean():.2f},{change.mean():.2f},{change[80:270,sides].mean():.2f}')

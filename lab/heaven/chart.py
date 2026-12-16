"""Generate an annotated route diagram from the 24 Hz camera telemetry, without any rendered frames."""
import json,sys,math
from pathlib import Path

def telemetry(log):
    data={}
    for row in log.splitlines():
        k,*v=row.split(',')
        if k in ('range','path','pov'):
            data.setdefault(k,[]).append([float(x) for x in v])
    track=[]
    for i in range(577):
        a,b,c=[data[k][i] for k in ('path','range','pov')]
        if a[0]!=i or b[0]!=i or c[0]!=i or a[7:]!=[0.,0.]:
            raise ValueError('incomplete path')
        pitch=math.degrees(math.asin(a[5]))
        yaw=math.degrees(math.atan2(a[4],-a[6]))
        track.append([round(v,2) for v in [a[1],-a[3],a[2]-data['path'][0][2],yaw,pitch,b[3],-b[5]]])
    return track
if __name__=='__main__':
    values=telemetry(Path(sys.argv[1]).read_text())
    print(Path(__file__).with_name('chart.html').read_text().replace('CAMERA_POSITIONS',json.dumps(values,separators=(',',':'))))

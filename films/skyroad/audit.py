"""Decode both tracks and verify the four sections cover every video frame."""
from pathlib import Path
from subprocess import check_output,run
from hashlib import sha256
import json,os
root=Path(os.environ["D"])/"site"
log={}
def decode(name,secs):
    path=root/(name+".mp4")
    v,a=json.loads(check_output(["ffprobe","-v","error","-show_streams","-of","json",path]))["streams"]
    assert (v["width"],v["height"],v["avg_frame_rate"],v["codec_name"],v["pix_fmt"])==(1280,640,"24/1","h264","yuv420p")
    assert a["codec_name"]=="aac" and a["channels"]==2
    assert all(abs(float(s["duration"])-secs)<.024 for s in (v,a))
    cmd=["ffmpeg","-v","error","-xerror","-i",path]
    run(cmd+["-vn","-f","null","-"],check=True)
    md5s=check_output(cmd+["-an","-f","framemd5","-"])
    frames=[l.split(b",")[-1].strip() for l in md5s.splitlines() if not l.startswith(b"#")]
    assert len(frames)==24*secs and len(set(frames))==len(frames)
    data=path.read_bytes()
    assert 0<data.index(b"moov")<data.index(b"mdat")
    log[name]=dict(duration=secs,frames=len(frames),bytes=len(data),sha256=sha256(data).hexdigest())
    return frames
assert decode("skyroad",102)==decode("p0",30)+decode("p1",30)+decode("p2",30)+decode("p3",12)
log['match']=True
print(json.dumps(log,indent=2))

"""Verify video identity across the 8 chapter boundaries and decode both tracks."""
import hashlib, json, subprocess, sys
from pathlib import Path

site = Path(sys.argv[1])/'site'

def check(name, seconds):
    path = str(site/name)
    streams = json.loads(subprocess.check_output([
        'ffprobe','-v','error','-show_streams','-of','json',path]))['streams']
    video, audio = streams
    assert (video['codec_name'], video['pix_fmt'], video['width'], video['height'],
            video['avg_frame_rate']) == ('h264','yuv420p',432,768,'24/1'), name
    assert audio['codec_name'] == 'aac' and audio['channels'] == 2, name
    assert all(abs(float(t['duration'])-seconds)<.025 for t in streams), name
    decode = ['ffmpeg','-v','error','-xerror','-i',path]
    subprocess.run(decode+['-vn','-f','null','-'],check=True)
    raw = subprocess.check_output(decode+['-an','-f','framemd5','-'])
    frames = [line.split(b',')[-1].strip() for line in raw.splitlines() if not line.startswith(b'#')]
    assert len(frames)==seconds*24, name
    return frames

whole = check('film.mp4',192)
parts = [check(f'part{i}.mp4',24) for i in range(8)]
assert whole == sum(parts, [])
print(json.dumps(dict(frames=len(whole), chapters=list(map(len,parts)),
                      identical_video=True, audio_decoded=True,
                      frame_md5_list_sha256=hashlib.sha256(b''.join(whole)).hexdigest()),indent=2))

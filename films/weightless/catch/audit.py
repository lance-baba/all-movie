"""Check the encoded stream and contact markers from this specific cut."""
import hashlib
import json
from pathlib import Path
import subprocess as sp
import sys

import numpy as np

work = Path(sys.argv[1])
movie = work / 'site/flight.mp4'
streams = json.loads(sp.check_output([
    'ffprobe', '-v', 'error', '-show_streams', '-of', 'json', movie
]))['streams']
v, a = streams
assert (v['codec_name'], v['width'], v['height'], v['pix_fmt'], v['avg_frame_rate']) == (
    'h264', 540, 960, 'yuv420p', '24/1')
assert (a['codec_name'], a['channels']) == ('aac', 2)
assert all(abs(float(s['duration']) - 27) < 1/24 for s in streams)
raw = sp.check_output([
    'ffmpeg', '-v', 'error', '-xerror', '-i', movie, '-vf', 'scale=108:192',
    '-pix_fmt', 'gray', '-fps_mode', 'passthrough', '-f', 'rawvideo', '-'])
frames = np.frombuffer(raw, dtype=np.uint8).reshape(648, 108*192)
change = np.abs(np.diff(frames.astype(np.int16), axis=0)).mean(axis=1)
assert change.min() > 0

contact, sea = [], []
for line in (work / 'roll.log').read_text().splitlines():
    fields = line.split()
    if 'contact' in fields:
        contact.append((float(fields[0]), float(fields[3])))
    if fields[0] == 'surface':
        sea.append((float(fields[1]), float(fields[2])))
assert len(contact) == 534 and len(sea) == 108
miss = min((d, t) for t, d in contact if 12.5 <= t < 14.25)
hold = [abs(d - .048) for t, d in contact if t >= 17.35]
low = min((d, t) for t, d in sea)
assert miss[0] > .10 and len(hold) == 232 and max(hold) < .001 and low[0] > 0

def digest(path):
    with path.open('rb') as fp:
        return hashlib.file_digest(fp, 'sha256').hexdigest()

print(json.dumps(dict(
    frames=len(frames), fps=24, duration_s=float(v['duration']),
    min_adjacent_mean_luma_change_108x192=round(float(change.min()), 5),
    miss_centers_m_and_s=miss, hold_frames=len(hold),
    max_hold_center_error_m=round(max(hold), 5),
    sampled_clearance_m_and_s=low,
    sha256={f.name: digest(f) for f in sorted(movie.parent.iterdir())}
), indent=2))

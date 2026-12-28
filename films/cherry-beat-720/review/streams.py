from pathlib import Path
import json,hashlib,subprocess as sp
def run(*a):
 return sp.check_output(a,stderr=sp.STDOUT)
aa=json.loads(Path('review/audio.json').read_text())['aac_sha256']
cases={}
for name,width in [('film.mp4',720),('phone.mp4',360)]:
 meta=json.loads(run('ffprobe','-v','error','-show_entries','stream=codec_name,nb_frames,duration,width,height,avg_frame_rate,pix_fmt,sample_rate,channels','-of','json',name))['streams']
 v,a=meta
 assert v['codec_name']=='h264' and v['avg_frame_rate']=='24/1' and v['nb_frames']=='480'
 assert (v['width'],v['height'])==(width,width*16//9) and v['pix_fmt']=='yuv420p'
 assert a['codec_name']=='aac' and int(a['sample_rate'])==48000 and a['channels']==2
 assert all(abs(float(s['duration'])-20)<.01 for s in meta)
 raw=Path(name).read_bytes()
 assert 0<raw.find(b'moov')<raw.find(b'mdat')
 track=hashlib.sha256(run('ffmpeg','-v','error','-i',name,'-vn','-c:a','copy','-f','adts','-')).hexdigest()
 assert track==aa
 data=run('ffmpeg','-hide_banner','-nostats','-xerror','-i',name,'-vf','blackdetect=d=0.05:pix_th=0.1,freezedetect=n=-52dB:d=0.25','-f','null','-').decode()
 notes=[s for s in data.splitlines() if 'black_start' in s or 'freeze_' in s]
 assert 'black_start' not in data
 cases[name]=dict(streams=meta,bytes=len(raw),aac_sha256=track,detector_notes=notes)
 print(name,len(raw),notes[:5])
Path('review/streams.json').write_text(json.dumps(cases,indent=2)+'\n')

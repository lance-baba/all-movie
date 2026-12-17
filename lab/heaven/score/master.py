"""Render the listening versions and measure the decoded files."""
import json,re,sys,subprocess
from pathlib import Path
import numpy as np
from scipy.io import wavfile
def run(*args,pcm=None):
    return subprocess.run(['ffmpeg','-nostdin','-hide_banner',*args],input=pcm,capture_output=True,check=True)
def measure(path):
    log=run('-i',str(path),'-af','ebur128=peak=true','-f','null','-').stderr.decode().split('Summary:')[-1]
    return {label:float(re.search(r'\b'+key+r':\s+([-+.\d]+)',log)[1])
            for label,key in [('LUFS','I'),('LRA','LRA'),('dBTP','Peak')]}
def check(path):
    info=measure(path)
    data=np.frombuffer(run('-i',str(path),'-f','f32le','-').stdout,'<f4').reshape(-1,2)
    info['frames']=len(data)
    info['mono_delta_dB']=round(float(10*np.log10(np.mean(data.mean(1)**2)/np.mean(data**2))),2)
    if not (len(data)==24*48000 and info['dBTP']<=-1 and info['mono_delta_dB']>-3.5):
        raise ValueError((path,info))
    return info

if __name__=='__main__':
    folder=Path(sys.argv[1])
    output=Path(sys.argv[2]);output.mkdir(parents=True,exist_ok=True)
    results={}
    for src,dest in [('scene','sky'),('score','music'),('air','foley')]:
        path=folder/(src+'-raw.wav')
        sr,x=wavfile.read(path)
        if sr!=48000 or x.shape!=(24*sr,2):raise ValueError('wrong sample rate or length')
        before=measure(path)
        # Constant gain only. Leave air solo softer. No automatic gain changes between cues.
        gain=min((-20 if src=='air' else -15.5)-before['LUFS'],-1.8-before['dBTP'])
        pcm=(x*10**(gain/20)).astype('<f4').tobytes()
        for suffix in (['mp3','flac'] if dest=='music' else ['mp3']):
            out=output/('ask-'+dest+'.'+suffix)
            codec=['libmp3lame','-b:a','256k'] if suffix=='mp3' else ['flac','-sample_fmt','s32','-bits_per_raw_sample','24']
            run('-v','error','-y','-f','f32le','-ar','48000','-ac','2','-i','pipe:0','-c:a',*codec,str(out),pcm=pcm)
            results[out.name]=check(out)
    report=json.dumps(results,indent=2)
    print(report)
    (folder/'measured.json').write_text(report+'\n')

"""Generate one utterance at a time with Kokoro 1.1-zh via sherpa-onnx."""
from pathlib import Path
import numpy as np,sys,json
from scipy.io import wavfile
import sherpa_onnx as so
p=Path(sys.argv[1]).resolve()
out=Path(sys.argv[2]);out.mkdir(exist_ok=True)
lex=out/"pronunciation.txt"
lex.write_text("营地 应 2 ㄉ ㄧ 4\n野人沟 ㄝ 3 ㄖ ㄣ 2 ㄍ ㄡ 1\n"+(p/"lexicon-zh.txt").read_text())
model=so.OfflineTtsKokoroModelConfig(model=str(p/'model.onnx'),voices=str(p/'voices.bin'),tokens=str(p/'tokens.txt'),data_dir=str(p/'espeak-ng-data'),lexicon=str(lex),lang="zh")
s=so.OfflineTts(so.OfflineTtsConfig(model=so.OfflineTtsModelConfig(kokoro=model,num_threads=3)))
def synth(text,sid,speed,name):
 r=s.generate(text,sid=sid,speed=speed)
 x=np.array(r.samples)
 a=np.where(abs(x)>max(.002,abs(x).max()*.017))[0]
 x=x[max(0,a[0]-1600):a[-1]+2750]
 print(name,sid,len(x)/24000,text,flush=True)
 wavfile.write(out/f'{name}.wav',24000,np.int16(np.clip(x,-1,1)*32000))
if sys.argv[-1]=='sample':
 for sid in [58,60,63,70,76,81,90,99,28]:
  synth('背包找到了。可松客，究竟去了哪儿？',sid,.95,'test%d'%sid)
else:
 for i,(start,txt,speed) in enumerate(json.load(open('script.json'))):
  synth(txt,int(sys.argv[3]),speed,i)

import sherpa_onnx as s,glob,sys
from scipy.io.wavfile import write
import numpy as np
d='/tmp/vits-zh-hf-fanchen-C'
v=s.OfflineTtsVitsModelConfig(model=glob.glob(d+'/*.onnx')[0],tokens=d+'/tokens.txt',lexicon=d+'/lexicon.txt',dict_dir=d+'/dict')
tts=s.OfflineTts(s.OfflineTtsConfig(model=s.OfflineTtsModelConfig(vits=v,num_threads=3)))
print(tts.num_speakers,tts.sample_rate)
def speak(name,t,i):
 a=tts.generate(t,sid=i,speed=1.08)
 x=np.array(a.samples);print(name,len(x)/a.sample_rate)
 write(name+'.wav',a.sample_rate,(x/(abs(x).max()+.0001)*28000).astype('int16'))
if __name__=='__main__':
 import json
 for i,(_,__,sid,line) in enumerate(json.load(open('story.json'))['lines']):
  speak('v%d'%i,line,sid)

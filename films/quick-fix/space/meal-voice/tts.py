import sherpa_onnx as s,glob,sys
from scipy.io.wavfile import write
import numpy as np
d=glob.glob('/tmp/vits*')[0]
v=s.OfflineTtsVitsModelConfig(model=glob.glob(d+'/*.onnx')[0],tokens=d+'/tokens.txt',lexicon=d+'/lexicon.txt',dict_dir=d+'/dict')
tts=s.OfflineTts(s.OfflineTtsConfig(model=s.OfflineTtsModelConfig(vits=v,num_threads=3)))
print(tts.num_speakers,tts.sample_rate)
def speak(name,t,i):
 a=tts.generate(t,sid=i,speed=1.08)
 x=np.array(a.samples);print(name,len(x)/a.sample_rate)
 write(name+'.wav',a.sample_rate,(x/(abs(x).max()+.0001)*28000).astype('int16'))
if __name__=='__main__':
 for i in range(min(4,tts.num_speakers)):speak('sample'+str(i),'手机又没电了？',i)

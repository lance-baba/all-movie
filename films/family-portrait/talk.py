import sys
sys.path.insert(0,'../hug-motion')
from tts import speak
for i,(line,sid) in enumerate([('爸，笑一个。',95),('笑了。',100),('您自己看。',95),('再来一张。',100)]):speak(f'v{i}',line,sid)
import subprocess as sp
for i in [1,3]:
 sp.run(['ffmpeg','-y','-v','error','-i',f'v{i}.wav','-af','asetrate=14400,aresample=16000',f'low{i}.wav'],check=True)
 import os
 os.replace(f'low{i}.wav',f'v{i}.wav')
speak('v4','哈哈哈。',100)

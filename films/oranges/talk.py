import sys,json
sys.path.insert(0,'../hug-motion')
from tts import speak
for i,(_,__,sid,line) in enumerate(json.load(open("lines.json"))):
    speak(f'v{i}',line,sid)

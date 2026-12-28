from tts import speak
import json
for i,(a,b,s,t) in enumerate(json.load(open('lines.json'))):
 speak('line%02d'%i,t,s)

"""Optional offline casting sessions. Render the film from the retained WAVs by default.
QWEN_DIR points to Qwen/Qwen3-TTS-12Hz-1.7B-CustomVoice.
Batch grouping and seeds are kept to preserve the sampling context.
"""
import torch,sys,time,soundfile as sf,os
from pathlib import Path
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(4)
model=Qwen3TTSModel.from_pretrained(os.environ.get('QWEN_DIR','qwen'),device_map="cpu",dtype=torch.bfloat16,attn_implementation='sdpa')
print("model ready",flush=True)
son='年轻男生，普通话，自然生活对话，语速稍快，'
mom='四十多岁的妈妈，普通话，语气温暖自然，语速轻快，'
torch.manual_seed(2414)
girl='年轻女生，普通话，生活化的口语，'
xs,sr=model.generate_custom_voice(text=['我钥匙呢？刚还在这儿啊。','别翻了，我让它响一下。','哎？怎么跟着我走啊？','换个兜摸摸。','找到了。'],speaker=['Dylan','Serena','Dylan','Serena','Dylan'],language=['Chinese']*5,instruct=[son+'出门前着急地找东西。',girl+'轻松自信。',son+'特别疑惑，语调上扬。',girl+'忍住笑，温柔地提醒。',son+'尴尬地小声说。'],max_new_tokens=78,temperature=.72,subtalker_temperature=.8)
for x,name in zip(xs,['keys','ping','follow','pocket','found']):
 sf.write('audio/'+name+'.wav',x,sr)
 print(name,len(x)/sr)

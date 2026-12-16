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
xs,sr=model.generate_custom_voice(text=['我手机呢？','沙发底下也没有啊。','小助手，帮我找下手机。','正在为你响铃。','哦。'],speaker=['Dylan','Dylan','Dylan','Serena','Dylan'],language=['Chinese']*5,instruct=[son+'急着出门，疑问上扬。',son+'疑惑，小声自言自语。',son+'稍微提高声音喊智能音箱。','普通话，智能助手，清晰、简短、礼貌。',son+'尴尬地小声说。'],max_new_tokens=60,temperature=.72,subtalker_temperature=.8)
for x,name in zip(xs,['where','sofa','find','ring','oh']):
 sf.write('audio/'+name+'.wav',x,sr)
 print(name,len(x)/sr)

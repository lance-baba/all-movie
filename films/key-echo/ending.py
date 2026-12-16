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
xs,sr=model.generate_custom_voice(text=["不可能，兜里没有。","这东西没白买。"],speaker=["Dylan","Dylan"],language=["Chinese"]*2,instruct=[son+"第一句斩钉截铁，第二句语气笃定，脱口而出。",son+"有点尴尬地笑着，小声夸一句，轻松自然，给自己找台阶。"],max_new_tokens=70,temperature=.72,subtalker_temperature=.8)
for x,name in zip(xs,['deny','worth']):
 sf.write('audio/'+name+'.wav',x,sr)
 print(name,len(x)/sr)

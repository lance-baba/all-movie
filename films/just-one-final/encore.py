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
torch.manual_seed(2415)
xs,sr=model.generate_custom_voice(text=['等会儿，我还没玩够呢！','等会儿！我还没玩够。','还剩多少啊？','哎，等会儿，我还没玩够呢！'],speaker=['Dylan']*4,language='Chinese',instruct=[son+'急忙拦住妈妈，然后开心地笑着说。',son+'撒娇，俏皮，带着笑意。',son+'喘气，有气无力。',son+'着急拦住，忍不住笑。'],max_new_tokens=52,temperature=.78,subtalker_temperature=.79)
for x,name in zip(xs,['more','wait','how','fun']):
 sf.write('audio/'+name+'.wav',x,sr)
 print(name,len(x)/sr)

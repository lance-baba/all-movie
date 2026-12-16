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
torch.manual_seed(715)
lines=['就擦这一下。','这儿怎么这么油啊？','试试这个。','嘿，真省劲。','行了，歇会儿吧。','等会儿，我还没擦够呢。']
instructions=['男生随口说一句，语速轻快。','男生突然发现真相，震惊疑惑，尾音上扬。','年轻女生轻松自然地提议。','男生如释重负，呼了一口气。','女生温柔随意地招呼对方休息。','男生笑着抢话，轻快又带点得意，语速稍快，语气自然。']
for i in range(0,6,2):
 xs,sr=model.generate_custom_voice(text=lines[i:i+2],speaker=['Dylan','Dylan','Serena','Dylan','Serena','Dylan'][i:i+2],language=['Chinese']*2,instruct=['普通话，日常口语，'+q for q in instructions[i:i+2]],max_new_tokens=85,temperature=.72,subtalker_temperature=.8)
 for j,x in enumerate(xs):
  if i+j in (1,4,5):sf.write(f'audio/{i+j}.wav',x,sr)
  print(i+j,len(x)/sr,flush=True)

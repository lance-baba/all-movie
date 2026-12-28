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
torch.manual_seed(127)
lines=[
('Serena','分个草莓，还得上秤啊？','妻子，好笑又不理解'),
('Dylan','上回分得不匀，俩人差点吵起来。','丈夫，低声解释，有点无奈'),
('Serena','咱俩啥时候吵过？','妻子，纳闷，重读咱俩'),
('Dylan','谁说给咱俩的？','丈夫，忍着笑反问'),
('Dylan','爸！妈！一人二百克，一克都不差！','儿子，提高声音向屋外喊，得意'),
('Uncle_Fu','哎，她比我多一颗！','老父亲，像小孩一样不服气，重读多'),
('Vivian','你那颗大呀！','老太太，理直气壮，重读大'),
('Dylan','下回，我给你俩打成汁儿。','丈夫，无奈叹口气，小声吐槽')]
for i,(speaker,line,tone) in enumerate(lines):
 x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=64,temperature=.73,subtalker_temperature=.8)
 sf.write('audio/%d.wav'%i,x[0],sr)
 print(i,len(x[0])/sr,flush=True)

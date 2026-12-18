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
('Dylan','家里有螺丝刀，买它干嘛？','年轻丈夫，嫌妻子乱花钱，嘴硬，反问'),
('Serena','行，那我退了。','年轻妻子，轻快，故意逗他'),
('Dylan','哎，等会儿！我试一下。','年轻丈夫，前半句突然着急，后面小声商量'),
('Serena','你不是说不用买吗？','年轻妻子，笑着打趣，反问'),
('Dylan','链接发我。','年轻丈夫，一本正经，干脆'),
('Serena','干嘛呀？','年轻妻子，疑惑'),
('Dylan','给我爸也买一个。','年轻丈夫，愉快，语气自然'),
('Serena','你问过爸了吗？','年轻妻子，笑着问'),
('Uncle_Fu','家里有螺丝刀，买它干嘛？','老父亲，带一点嫌弃，坚决反问')]
for i,(speaker,line,tone) in enumerate(lines):
 x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=64,temperature=.73,subtalker_temperature=.8)
 sf.write('audio/%d.wav'%i,x[0],sr)
 print(i,len(x[0])/sr,flush=True)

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
torch.manual_seed(278)
lines=[
('Dylan','熬个果酱，这一盆樱桃都得去核啊？','丈夫，看着一大盆快崩溃了，尾音上扬，疑问'),
('Dylan','我才抠完一颗。','丈夫，委屈地小声抱怨'),
('Serena','用这个，往下一按。','妻子，随手指点，轻快自然，停顿一下'),
('Dylan','嚯！核掉底下，果肉滚出来了！','丈夫，看到工具的效果，很惊喜，边看边说'),
('Dylan','哎？没啦？','男生很意外，意犹未尽，短促上扬'),
('Serena','刚才谁嫌多的？','妻子，笑着反问，带点戏谑'),
('Dylan','再洗一盆！我刚按出节奏来。','丈夫，兴致很高，迫不及待，理直气壮，带笑'),
('Dylan','这一盆樱桃，都得去核啊？','男生抱怨，疑问'),
('Dylan','再来一盆！我刚按出节奏来。','兴致勃勃，带笑打趣'),
('Dylan','核掉底下，果肉自己滚出来了！','惊喜地发现，非常自然')]
for i,(speaker,line,tone) in enumerate(lines):
 x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=60,temperature=.68,subtalker_temperature=.76)
 sf.write('audio/%d.wav'%i,x[0],sr)
 print(i,len(x[0])/sr,flush=True)

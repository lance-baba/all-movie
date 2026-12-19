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
lines=[('Serena','你这样得弄到明年。','年轻妻子，笑着打趣'),('Dylan','这不挺好使的吗？','年轻丈夫，得意地反问'),('Serena','别抱啊。','年轻妻子，带笑，拖长音提醒'),('Dylan','就抱一下。','年轻丈夫，轻声撒娇')]
for i,(speaker,line,tone) in enumerate(lines):
 x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=64,temperature=.73,subtalker_temperature=.8)
 sf.write('audio/%d.wav'%i,x[0],sr)
 print(i,len(x[0])/sr,flush=True)

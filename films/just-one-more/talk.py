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
xs,sr=model.generate_custom_voice(text=['就一个，用不着。','对，一个拱门。','妈，泵借我一下。'],speaker=['Dylan','Serena','Dylan'],language='Chinese',instruct=[son+'得意自信。',mom+'带着笑意，强调拱门。',son+'尴尬，小声向妈妈借东西。'],max_new_tokens=42,temperature=.75,subtalker_temperature=.79)
for x,name in zip(xs,['first','arch','ask']):
 sf.write('audio/'+name+'.wav',x,sr)
 print(name,len(x)/sr)

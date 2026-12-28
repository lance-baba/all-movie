"""Wife, on the way out. Same Qwen3-TTS CustomVoice 1.7B as the approved take."""
from pathlib import Path
import os,torch,soundfile as sf
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(4)
model=Qwen3TTSModel.from_pretrained(os.environ['QWEN_DIR'],device_map='cpu',dtype=torch.bfloat16,attn_implementation='sdpa')
for seed in [127,218,480]:
 torch.manual_seed(seed)
 x,sr=model.generate_custom_voice(text='再不走，上班迟到了！',speaker='Serena',language='Chinese',instruct='普通话，年轻妻子，着急出门，笑着催促丈夫，语速稍快，轻松自然的口语',max_new_tokens=44,temperature=.72,subtalker_temperature=.8)
 sf.write(Path(os.environ['B'])/f'commute{seed}.wav',x[0],sr)
 print(seed,len(x[0])/sr,flush=True)

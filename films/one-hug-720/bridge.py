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
x,sr=model.generate_custom_voice(text="那这边呢？试试这个。",speaker="Serena",language="Chinese",instruct="年轻妻子，普通话，轻松地笑着反问，然后递给丈夫东西，语速稍快",max_new_tokens=60,temperature=.72)
sf.write("audio/4.wav",x[0],sr)
print(len(x[0])/sr)

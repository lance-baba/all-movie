"""Wife, on the way out. Same Qwen3-TTS CustomVoice 1.7B as the approved take."""
from pathlib import Path
import os,torch,soundfile as sf
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(4)
model=Qwen3TTSModel.from_pretrained(os.environ['QWEN_DIR'],device_map='cpu',dtype=torch.bfloat16,attn_implementation='sdpa')
for seed in [127,218]:
 for i,speaker,line,tone in [(0,'Serena','你又抱猫啦？','年轻妻子，笑着打趣，明知故问'),(5,'Dylan','就抱了一下。','年轻丈夫，有点心虚，小声辩解，轻松自然'),(2,'Serena','别再抱了啊。','带笑，无奈提醒，拖长尾音')]:
  torch.manual_seed(seed)
  x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=40,temperature=.73,subtalker_temperature=.8)
  sf.write(Path(os.environ['B'])/f'{i}-{seed}.wav',x[0],sr)
  print(i,seed,len(x[0])/sr,flush=True)

# Retained offline Chinese voices, in order of generation.
from pathlib import Path
import torch,os,soundfile as sf
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(3)
m=Qwen3TTSModel.from_pretrained(os.environ['QWEN_DIR'],device_map='cpu',dtype=torch.bfloat16,attn_implementation='sdpa')
lines=[
('Dylan','就差这最后一颗了。','男青年，边修东西边自言自语，轻松'),
('Dylan','哎！别扒拉！','突然发现小猫要拿走东西，着急'),
('Dylan','完了，滚冰箱底下了。','无奈，哀叹，语速稍快'),
('Serena','拿尺子够一下。','年轻妻子，随口提醒，轻松自然'),
('Dylan','哎呀，越捅越远。','低声懊恼，小声叹气'),
('Serena','工具箱里，那个带镜头的夹子呢？','年轻妻子，提醒丈夫，轻快，像日常对话'),
('Dylan','嚯！你在这儿开了个玩具店啊？','男青年，看到一堆猫玩具，很惊讶，带笑调侃'),
('Dylan','看见了。','男青年，压低声音有点激动'),
('Dylan','张开……夹！','男青年，小声控制夹子，最后一个字用力'),
('Dylan','嘿，出来了！','男青年，得意，惊喜'),
('Dylan','还来？','对猫又好气又好笑，语气上扬'),
('Dylan','这回，慢了一步吧？','男青年，笑着调侃小猫，语气轻松'),
('Dylan','哎！别碰！','突然着急，短促，制止'),
('Dylan','嚯，这都是你藏的？','男青年，难以置信，笑着反问'),
('Dylan','逮着了！','男青年，得意，开心'),
('Dylan','我就掉了一颗，你藏了这么多？','男青年，惊讶，笑着问猫')]
torch.manual_seed(1327)
for i,(name,words,direction) in enumerate(lines):
 x,sr=m.generate_custom_voice(text=words,language='Chinese',speaker=name,instruct='自然的普通话，生活化口语，'+direction,max_new_tokens=59,temperature=.69,subtalker_temperature=.78)
 sf.write(f'audio/{i}.wav',x[0],sr)
 print(i,len(x[0])/sr,flush=True)

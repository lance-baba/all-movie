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
torch.manual_seed(349)
lines=[
('Dylan','哎，我手机呢？','丈夫，边找边问，略着急'),
('Serena','谁先找到，谁就不用洗碗。','妻子，兴致勃勃地提议，带一点挑战'),
('Dylan','我开了静音，打电话可没用啊。','丈夫，得意，提醒，带点儿笑意'),
('Dylan','静音也能响？','丈夫，很惊讶，语气上扬'),
('Serena','双击钥匙扣，就能找手机。','妻子，随口解释，轻快自然'),
('Dylan','那洗碗，有快捷键吗？','丈夫，开玩笑地试探，疑问，带笑'),
('Serena','有啊！','妻子，肯定，干脆俏皮，胸有成竹'),
('Dylan','哎，我的手机呢？','男生有点着急地发问'),
('Serena','有啊。','笑着随口一答，干脆利落'),
('Dylan','那洗碗有没有快捷键啊？','男生试探，疑问，带笑')]
for i,(speaker,line,tone) in enumerate(lines):
 x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=60,temperature=.68,subtalker_temperature=.76)
 sf.write('audio/%d.wav'%i,x[0],sr)
 print(i,len(x[0])/sr,flush=True)

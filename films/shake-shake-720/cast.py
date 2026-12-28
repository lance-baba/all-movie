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
('Dylan','装个葱花，还得专门买个盒子？','丈夫，半信半疑地反问，带点笑意'),
('Serena','那你撒点儿我看看。','妻子，轻松俏皮，接话，自信'),
('Serena','你看，里头这块板儿，会动。','妻子，轻声演示，轻快自然'),
('Dylan','我这个也有好处啊。','丈夫，故作镇定，一本正经，嘴硬'),
('Dylan','撒多了，还能夹回来。','丈夫，重读夹回来，得意又心虚，好笑，忍住笑'),
('Serena','你看，摇两下，就散了。','妻子随口说，轻声，带一点笑意'),
('Dylan','撒多了，我还能夹回来。','丈夫，幽默，嘴硬，一本正经')]
lines+=[
('Serena','底下这块板，能把冻葱花摇散。','妻子，解释给老公听，轻松自信，语气自然'),
('Serena','我这盒里有块板儿，冻葱花一摇就散了。','妻子，轻声讲解给丈夫听，不用太夸张，轻松'),
('Serena','这底下有块板，你一摇，葱花就散了。','妻子，平静说话，随口解释，自信，亲切')]
for i,(speaker,line,tone) in enumerate(lines):
 if Path(f'audio/{i}.wav').exists():continue
 x,sr=model.generate_custom_voice(text=line,speaker=speaker,language='Chinese',instruct='普通话，生活化口语，语速稍快，'+tone,max_new_tokens=64,temperature=.73,subtalker_temperature=.8)
 sf.write('audio/%d.wav'%i,x[0],sr)
 print(i,len(x[0])/sr,flush=True)

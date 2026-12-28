import os,torch,time,soundfile as sf
from pathlib import Path
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(3)
m=Qwen3TTSModel.from_pretrained(os.environ.get("QWEN_DIR","/tmp/voice3/qwen"),device_map='cpu',dtype=torch.bfloat16,attn_implementation="sdpa")
rows=[l.split('\t') for l in Path('script.tsv').read_text().splitlines()]
def dur(i):return (len(rows[i][2]),i)
todo=sorted([i for i in range(len(rows)) if not Path(f'audio/{i:02}.wav').exists()],key=dur)
for k in range(0,len(todo),9):
 ids=todo[k:k+9]
 torch.manual_seed(1245+ids[0])
 print('generating',ids,flush=True)
 xs,sr=m.generate_custom_voice(text=[rows[i][2] for i in ids],language='Chinese',speaker=[('Dylan' if rows[i][1]=='M' else 'Serena')for i in ids],instruct=['自然的普通话，年轻人日常对话，正常语速，'+rows[i][3] for i in ids],max_new_tokens=min(80,28+len(rows[ids[-1]][2])*3),temperature=.67,subtalker_temperature=.77)
 for i,y in zip(ids,xs):
  sf.write(f'audio/{i:02d}.wav',y,sr)
  print(i,rows[i][2],len(y)/sr,flush=True)

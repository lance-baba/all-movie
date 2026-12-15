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
queue=[
[('son','Dylan','妈，我得转两趟车呢，真拿不下了。',son+'有点无奈，向妈妈撒娇，重读真拿不下了。'),
 ('ask','Dylan','妈，你们自己也留点儿啊！',son+'突然很惊讶，稍微提高音量，关心爸妈。')],
[('yes','Serena','行，不让你拿。',mom+'胸有成竹，笑着爽快地答应，说完行略停顿。'),
 ('ship','Serena','这几箱，全寄给他。',mom+'笑着对快递员说，强调全。'),
 ('man','Ryan','您好，上门取件。','中国年轻快递小哥，用标准普通话，轻快干脆，礼貌地跟客户打招呼。'),
 ('dad','Uncle_Fu','留了。','五十多岁父亲，浑厚偏低的嗓音，标准普通话，很平静地简短回答，语调下落，冷幽默。')],
[('son2','Dylan','妈，我得转两趟车呢。真拿不下了！',son+'有点着急但亲切地跟妈妈解释，重音在两趟车。'),
 ('ask2','Dylan','妈，你们自己也留点儿啊！',son+'话说得很快，有点急了，想让妈妈给自己留一些。'),
 ('yes2','Serena','行！不让你拿。',mom+'带点笑意，行字干脆痛快，说完顿一下，像是想到了好主意。'),
 ('ship2','Serena','这几箱，全寄给他！',mom+'轻松自豪，声音明亮，重音在全字上。')],
[('man2','Aiden','您好，上门取件。','普通话，声音明亮，礼貌简短地打招呼。'),
 ('dad2','Uncle_Fu','留了。','中年男子，在家跟儿子说话，低沉自然，简短干脆。'),
 ('dad3','Uncle_Fu','留了！','中年父亲，嗓音醇厚，幽默中带着一点委屈和无奈，口语化。')]]
queue.append([('swap','Dylan','妈，我还得换两趟车呢，真拿不下了。',son+'跟妈妈小声抱怨，有点无奈地撒娇，重音放在真字上。'),
 ('swap2','Dylan','妈，我得换两趟车呢！真拿不下了。',son+'声音放松，一口气说完，带一点无可奈何的笑。'),
 ('ask3','Dylan','妈！你们自己也留点儿啊！',son+'惊讶地喊妈妈，后面温柔地关心爸妈，语气急切，带一点笑。'),
 ('girl','Vivian','您好，上门取件。','二十多岁的快递员，说普通话，轻快甜美地向客户打招呼。')]
)
out=Path(os.environ.get('CAST_DIR','auditions'))
out.mkdir(exist_ok=True,parents=True)
selected={'ask','man','yes2','ship2','dad2','swap2'}
for i in range(len(queue)):
 if len(sys.argv)>1 and str(i) not in sys.argv[1:]: continue
 torch.manual_seed(2413+i)
 names,speakers,lines,directions=zip(*queue[i])
 start=time.time()
 print('starting',i,flush=True)
 with torch.inference_mode():
  xs,sr=model.generate_custom_voice(text=list(lines),language='Chinese',speaker=list(speakers),instruct=list(directions),max_new_tokens=[64,44,65,36,61][i],temperature=.75,subtalker_temperature=.79)
 for n,x in zip(names,xs):
  if n not in selected:continue
  sf.write(out/(n+'.wav'),x,sr);print(n,sr,len(x)/sr,round(time.time()-start,2),flush=True)

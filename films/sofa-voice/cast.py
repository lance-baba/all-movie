"""Series preset cast from shake-shake-720 and fair-share-720. Do not clone voices."""
import os,sys,torch,soundfile as sf
from pathlib import Path
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(4)
m=Qwen3TTSModel.from_pretrained(os.environ.get('QWEN_DIR','/tmp/voice3/qwen'),device_map='cpu',dtype=torch.bfloat16,attn_implementation='sdpa')
lines=[l.split('\t') for l in Path('../sofa-hd/minute/lines.tsv').read_text().splitlines()]
cast={'邻居':'Vivian','妻子':'Serena','小周':'Dylan'}
direction=[
 '楼上邻居大姐，爽朗，随口跟熟人商量。五十块说完停一小下，后面放软，呗字自然上扬，带点讨价还价的亲切。',
 '嘴硬的年轻丈夫，听见有人想租自己的机器，果断报出三百，稍顿，干脆利落地说只卖不租，句尾落下。',
 '邻居大姐，接话很快，改主意了，笑着试探性地指着沙发问，重音在先试，尾音上扬。',
 '很自信，轻松随意地示意对方请便，随后有点得意地解释刚用吸尘器吸过这沙发，语速自然流畅。',
 '邻居大姐，看见吸出来的污水，故作疑惑。您昨晚后停半拍，忍住笑反问，轻轻重读开机，尾音抬起。',
 '邻居大姐，看完效果决定买了，痛痛快快，带点笑意，简短干脆。',
 '看到沙发变了颜色，先一惊，完了！然后小声懊恼地嘀咕，重读掉色，色读shai三声。',
 '妻子，刚掀开了靠垫，发现丈夫搞错了，平静地反驳，轻轻强调没字。',
 '年轻丈夫，从不敢相信到恍然大悟，发自内心的惊讶，重读绿字，尾音自然上扬。',
 '妻子，边抽走抱枕边理所当然地给他派活，带点忍着的笑，语速流畅，别用力。',
 '丈夫，突然泄气，有点尴尬，用很小的声音承认，短短四个字，平平地说完。',
 '妻子，早就想到解决办法了，干脆俏皮地接话，带点笑，重读租字。',
 '年轻丈夫，自己刚卖了机器，现在又得厚着脸皮求邻居。开口有点心虚，语气放软，小心翼翼地跟人打商量，呗字上扬。',
 '楼上邻居大姐，听见对方要租，得意地学他刚才那句话回敬他。三百，停一下，带着笑轻轻强调只卖不租。',
 '年轻丈夫，灵机一动，反过来讲条件，重读也，后半句语速稍快，笑着试探地反问。',
 '邻居大姐，爽快答应，然后很自然地交代一下，自己带个垫子上来，轻松随意。',
 '邻居大姐，临挂电话才想起补一句，重读一，明确提醒对方数量，只能一块，短促有力。',
 '邻居大姐，看到眼前的大坐垫，先是吃了一惊，然后被逗乐了，难以置信地反问，强调两米二字。',
 '年轻丈夫，刚抬完很沉的东西，略带点喘，一本正经装无辜。我家这沙发后停半拍，重音放在就这一个数量上，尾音自然落下，冷幽默。'
]
out=Path('voices')
jobs=[(7241,[5,10,11,16,7,2]),(7242,[1,13,4,6,8,17,14]),(7243,[0,12,3,9,15,18])]
if len(sys.argv)>1:
 import json
 preset=json.loads(Path(sys.argv[1]).read_text())
 jobs=preset['jobs']
 for k,v in preset.get('direction',{}).items():direction[int(k)]=v
 for k,v in preset.get('words',{}).items():lines[int(k)][2]=v
for seed,ids in jobs:
 torch.manual_seed(seed)
 files=[out/f'{i:02}_{seed}.wav' for i in ids]
 if all(p.is_file() for p in files): continue
 print('Cast',ids,flush=True)
 xx,sr=m.generate_custom_voice(text=[lines[i][2] for i in ids],language='Chinese',speaker=[cast[lines[i][1]] for i in ids],instruct=['标准普通话，生活喜剧里邻里间随口说话的口吻，清晰自然，正常语速，'+direction[i] for i in ids],max_new_tokens=75,temperature=.69,subtalker_temperature=.78)
 for i,y,f in zip(ids,xx,files):
  if not f.is_file():sf.write(str(f),y,sr)
  print(f,lines[i][2],round(len(y)/sr,3),flush=True)

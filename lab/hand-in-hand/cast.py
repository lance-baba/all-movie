import os,torch,soundfile as sf
from qwen_tts import Qwen3TTSModel
torch.set_num_threads(4)
model=Qwen3TTSModel.from_pretrained(os.environ['QWEN_DIR'],device_map='cpu',dtype=torch.bfloat16,attn_implementation='sdpa')
lines=[('嘶，勒死我了。','倒吸一口气，手被勒疼了，小声抱怨'),('老公，手给我。','走在一起，亲昵温柔地说'),('给，这袋轻。','关心妻子，随口一说'),('哎呀，都挂这儿。','有点无奈又好笑，轻快地指挥'),('哎，这下不勒了。','松了一口气，有点惊喜'),('手给我。','笑着，带一点撒娇，加重手字'),('真不用帮我拎。','带笑，安慰对方，自己能行'),('我要这只！','带着笑故意强调这两个字，俏皮'),('咱走大路吧。','会意，笑着突然提议'),('为啥呀？','好奇，有些意外'),('远点儿。','忍不住笑，有点害羞，温柔的气声')]
for i,(text,tone) in enumerate(lines):
 torch.manual_seed(127+i)
 x,sr=model.generate_custom_voice(text=text,speaker='Serena' if i%2 else 'Dylan',language='Chinese',instruct='普通话，生活化口语，语速稍快，年轻'+('妻子' if i%2 else '丈夫')+'，'+tone,max_new_tokens=46,temperature=.73,subtalker_temperature=.8)
 sf.write(f'audio/{i}.wav',x[0],sr)
 print(i,len(x[0])/sr,flush=True)
# One alternate take. A quiet chuckle precedes the last answer.
torch.manual_seed(233)
x,sr=model.generate_custom_voice(text='嘿嘿，远点儿。',speaker='Dylan',language='Chinese',instruct='普通话，一位温柔腼腆的年轻丈夫，笑着对身边的妻子轻声说悄悄话，声音轻柔带着笑意，慢慢说，语调下落。',max_new_tokens=35,temperature=.71,subtalker_temperature=.79)
sf.write('audio/10.wav',x[0],sr)

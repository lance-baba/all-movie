from pathlib import Path
import json
shots=[(int(a),b,c,d) for a,b,c,d in (l.split('\t') for l in Path('story.tsv').read_text().splitlines())]
cues=[(float(a),b) for a,b in (l.split('\t') for l in Path('script.tsv').read_text().splitlines())]
table=['''# 第七十三位乘客 · V09 开工表

180 秒，24 fps，2:1。原创虚构故事。无实拍、外部模型、生成图和借用剧情。空间站、撤离艇和九号机均为美术设定。回收装置的作用距离属科幻假设。嗓音使用 Kokoro v1.1 zh 预设 zm_011，经 sherpa-onnx 合成。字形为 Noto CJK。其余画面和声音由本片代码生成。

前三秒从舱门震动和三下敲击进入，反应是核对名单。驾驶员要带所有人离站，障碍是四号卡锁。转折为小九必须留在原地压住释放柄。选择是在不能返航时掉转船腹回收小九。结尾由驾驶员先敲三下，等待两下回答，数字从 72 增为 73。敲击通过接触的船体传入，外景听到舱内视点和主观配乐。

全部镜头采用动态三维。按 V09 继承构件、光线求交、视角运动、光色曲线、可见性与时间对齐。新布景独立适配空间光照、局部运动、合成与加速。V08 浴场参考密闭空间的材质和层次，不套用地面日照。锁定前试拍内外切、侧视机械接触、亮灭状态与首中末构图。镜头左至右以撤离方向为主，手柄局部以向下为压，外景用太阳左上、行星冷补光，回忆用暖色室内。人物在镜外，无需服装切换。机位、道具和灯态见对应编号的 scenes.h。

|镜与帧（含首尾）|场地、动作及叙事变化|声音|旁白起句，与字幕同文|
|---|---|---|---|''']
cuts=[]
for i,(t,b,c,d) in enumerate(shots):
 end=shots[i+1][0] if i+1<len(shots) else 180
 cuts.append([t*24,end*24-1])
 txt=' / '.join(s for p,s in cues if t<=p<end)
 table.append(f'|{i+1:02} · {t*24}–{end*24-1}|{b} · {c}|{d}|{txt}|')
table.append('''
## 试剪、删镜和交付

先核对开头声源、扣锁压下与分离，末段敲击前保留静默。删去没有推动线索的外景，重复门、眼睛、数字须改变信息。技术检查、主观复查、未测项、链接与分项开关另见 REVIEW.md。新场景和声音合成均留在片内，暂不进入基线。''')
Path('WORKSHEET.md').write_text('\n'.join(table)+'\n')
p=dict(engine='V09-orbit',frames=4320,fps=24,cuts=cuts,features={'surface':'m','lighting':'l','temporal':'t'},samples={k:{'36':'hatch','996':'robot'} for k in ('surface','lighting','temporal')})
Path('profile.json').write_text(json.dumps(p,indent=1)+'\n')
Path('cuts.h').write_text('constexpr int starts[]={'+','.join(str(a) for a,b in cuts)+',4320};\n')

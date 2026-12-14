"""Preproduction clock and sound cues. No picture renders or approval records."""
from pathlib import Path
import json
rows=[
 ('quay',72,28,'警示灯与停航牌同时可读','雨声中响起第一记汽笛'),
 ('coast',192,171,'长焦路面与护栏视差','汽笛拖尾，发动机从右入场'),
 ('truck',264,232,'飞水与两轴转速','轮胎破水'),
 ('truck',384,304,'引擎盖及风挡反射','换挡，汽笛盖过柴油机'),
 ('ferry',480,431,'汽渡名称可辨，车道留空','船舱混响'),
 ('quay',600,554,'远景工人信号手势','警铃和对讲机干扰声'),
 ('truck',696,652,'钢板、接地和俯仰','前后轮两次过缝'),
 ('ferry',792,751,'刹停与回弹','制动泄压，熄火'),
 ('ferry',888,845,'艉门与水线','绞盘和缆索落水'),
 ('quay',1008,967,'挥灯与追赶','岸上笛声逐渐变小'),
 ('ferry',1104,1065,'离岸缝隙与尾流','近处只剩船机'),
 ('ferry',1200,1165,'船名再次出现','汽笛突然中断'),
 ('memorial',1320,1276,'花束与铜牌焦点交接','拉空低频，花瓣滴水'),
 ('memorial',1440,1377,'沉没日期清晰','雨声中补完汽笛尾音')]
start=0
shots=[]
for i,(loc,stop,peak,risk,sound) in enumerate(rows):
    assert start<=peak<stop
    shots.append(dict(id=i,set=loc,first=start,last=stop-1,peak=peak,risk=risk,sound=sound))
    start=stop
assert start==60*24
if __name__=='__main__':
    print(json.dumps(dict(fps=24,frames=start,shots=shots),ensure_ascii=False,indent=2))

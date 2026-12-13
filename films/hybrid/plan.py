"""Plan in time order. Map evidence and visual goals to one medium per shot."""
import sys,json,copy,hashlib
from pathlib import Path
sys.path.insert(0,'../../lab/atlas')
import film
from cameras import rivers,views
old=json.load(open('../gongga/timeline.json'))
cuts=[]
def edit(t,key,beat,direction,start=0,cam=None,fx=(0,0),view='main'):
 source=key[0];idx=int(key[1:])
 if source=='G':
  prev=old['plan']['shots'][idx-1]
  view=prev['view']
  cam={**old['camera'][idx-1],**rivers.get(idx,{})}
 elif source=='W':
  eye,end,lens,count=views[idx]
  cam=dict(eye=eye,end=end,f=lens,people=count)
 elif source=='M':
  cam=dict(baseShot=[7,8,19,24][idx-1],offsetSeconds=.45 if idx==3 else 0,overlay='route.frag')
 cuts.append(dict(t=t,src=key,beat=beat,continuity=direction,offset=int(start*24),camera=cam,fx=fx,view=view))
def still(t,n,beat,direction,z1,z2,x=.5,y=.5,mist=0,rain=0):
 edit(t,'P'+str(n),beat,direction,cam=(z1,z2,x,y),fx=(mist,rain),view='close' if max(z1,z2)>1.32 else 'main')
# A single insert sets the question. Cut on the second phrase to the people looking.
still(0,32,'湿泥嵌进红色织带，包还在','扣具离开中心，雨向右',1.08,1.015,.52,.54,0,.37)
still(1.625,82,'人呢？头灯下只有雨','对讲机靠近嘴边，光朝右',1.06,1.01,.6,.4,0,.37)
edit(3.625,'W1','人沿石坡向右搜寻','承接灯光，远景跟拍')
still(6.25,12,'向下是看不到底的峡谷','切到队员的视野，向下看',1.17,1.04,.34,.03,.25)
edit(8.5,'G03','云开露出峰顶，二十天的约定','向西穿云')
edit(14.5,'G04','回到出发的山谷','从暗向亮越过前山')
still(17.5,21,'从山口看进谷地','前景石路引向右上',1.14,1.03,.33,.79,.08)
still(20,81,'出发那天，他朝镜头告别','人物在右，侧逆光',1.01,1.09,.69,.44)
still(23.5,22,'盛夏的野花','顺光切到同色高光',1.1,1.03,.33,.35)
edit(26,'W2','独行者走向山脊','侧逆光，人向右，逐渐拉远')
edit(30,'M1','野人沟出发，当日到两岔河','自左向右连到实心营地节点')
edit(34.5,'M2','四百多公里是全程估算，首峰只是计划','虚线向右，首峰用空心节点')
still(38.5,52,'山峰沿地平线铺开','左肩的晨光越过山顶',1.17,1.025,.18,.42,.08)
edit(41,'G09','穿过前山看到更远的山壁','向南绕行',1.5)
still(43.5,80,'负重落在湿透的靴子上','近切，下一步踏向右',1.08,1.01,.28,.6)
edit(45.25,'W3','重装一人走在坡上','从侧后上方看登山杖随步伐落下')
still(48,50,'天黑时两岔河边亮起一盏灯','溪流在左，帐篷在右',1.025,1.19,.96,.59,.08)
still(51,51,'第二天清早，从帐篷里看山','反打至开口，日光变暖',1.02,1.16,.47,.45)
edit(54,'M3','离开营地，从此只有目标方向','起点退去，营地到首峰保留虚线')
edit(58,'G13','从地形示意切到山脊的侧面','向西北露出背坡')
still(61.25,10,'第一座计划攀登的雪山','山顶露出最后一线光',1.04,1.13,.74,.18,.12)
edit(64,'G14','云盖住山脊，消息断在这里','继续向北，亮度逐渐降到黑',1)
still(68,40,'雨幕开始遮住森林','降雨向右下，视线落入山谷',1.035,1.21,.52,.5,.21,.78)
edit(71,'G15','雨线穿过山口','斜雨落向右',2)
edit(73,'G16','低空追随汇水的方向','沿谷底向下')
still(76.25,41,'浑水撞上岸边的树枝','树枝从左方探入',1.04,1.1,.31,.44,0,.52)
edit(77.75,'G17','山洪冲向镜头','沿水面下降',.5)
still(81.25,86,'水淹没了路面','在路面高度看向右前方',1.025,1.095,.39,.56,.045,.42)
edit(83.5,'G18','浪头漫到脚边','迎向右岸，切黑',1)
still(85.5,60,'七月二十四，视线回到山外','街灯落在湿路上',1.11,1.015,.33,.7,.07,.51)
still(89,61,'电话就在桌上，没有来电','镜头留在桌面右侧',1.01,1.27,.8,.71)
still(92.5,42,'窗光切到河对岸的三束光','由窗灯转到河边的头灯',1.19,1.03,.57,.5,.13,.54)
edit(95,'W4','救援队穿雨横切山坡','领队在右，跟队依次入画')
still(98,87,'搜救人员检查河边的障碍','越肩镜头，视线落到断木上',1.03,1.11,.33,.58,0,.45)
edit(100,'G22','河水阻断前路','反轴俯冲，水远离镜头')
still(102.5,83,'两个人停在水边观察','从背影拉开到河谷',1.12,1.018,.28,.78,.15,.53)
edit(105,'G23','时间流过山脊，七天过去','云影加速向东')
edit(108,'W5','搜寻还在继续','俯视沿坡走过的队列')
still(110.25,62,'二十天走完，雨还没停','焦点停在雨窗，灯火在远处',1.03,1.1,.47,.7)
edit(114.75,'W6','脚步渐远，头灯仍在扫地','队列逐渐远去')
still(117.75,70,'山路只剩下被雨淋湿的花','花在右下，收暗转季节',1.16,1.035,.8,.69,.1,.21)
edit(120,'G26','九月，山壁重见阳光','仰视向左靠近')
still(123,12,'从高处俯视山脚','视线沿右下碎石带搜寻',1.4,1.26,.87,.81,.13)
still(125,31,'驴友发现包，第一次交代它在坡上的大小','红点位于右下，停在中远景',1.04,1.36,.94,.68,.1)
still(129.75,84,'物品还在，帐篷与睡袋','俯视全貌，物品为示意',1.02,1.085,.35,.68)
still(132.75,88,'相机和食物也没带走','反打至熄灭的相机屏幕',1.035,1.145,.36,.56)
edit(135.5,'W7','第二次进山，人员开始分开','白昼横越石坡，队形拉宽')
edit(138.75,'M4','搜索从发现位置向周围展开','从点到扇区，只示意空间关系')
still(141.75,85,'俯身查看石缝','顺视线向右下看',1.035,1.13,.63,.65,.07)
edit(144.25,'W8','从上空看人和石坡的尺度','拉高，队员分散在坡上')
edit(147.75,'G31','山脊再次隐没，搜寻没有结果','向西穿云',1.25)
still(151,71,'人与物为何分开仍无从判断','远处光束照向空无一人的冰川',1.17,1.03,.6,.28,.11)
edit(155.5,'G33','事发当天的经历无法得知','退入云里，淡出')
still(160,21,'回到出发的那条路','回到暖色，远方山口居中',1.39,1.23,.53,.21,.05)
still(162.75,81,'再次看见那只手','熟悉的画幅切近，留出停顿',1.34,1.42,.77,.36)
still(166,72,'暮色降进山谷','向天空留白，远处灯火亮起',1.09,1.025,.63,.22,.17)
edit(169,'G36','只留下出发时的告别','峰顶的光消失')
edit(174.5,'G37','交代取材范围与重构边界','渐黑到片尾')
for i,c in enumerate(cuts):
 c['frames']=round(24*((cuts[i+1]['t'] if i+1<len(cuts) else 180)-c['t']))
 if c['src'][0]=='G':
  assert c['offset']+c['frames']<=old['plan']['shots'][int(c['src'][1:])-1]['frames'],c
if __name__=='__main__':
 import collections
 version='AM-05.1-Gongga.Edit.1'
 src=['cameras.py','plan.py','ridge.py','ridge.frag','compose.py','titles.py','mix.py','script.json','relief.py','flood.py','route.frag','finish.sh','../twenty/lens.vert','../gongga/voice.py','../gongga/lock.json','../twenty/lens.frag']
 src+=list(map(str,Path('assets').glob('*.webp')))+list(map(str,Path('../twenty/assets').glob('*')))
 data=json.load(open('../gongga/lock.json'))
 for k,v in data['files'].items():assert film.sha((Path('../gongga')/k).read_bytes())==v
 lock=dict(atlas=film.lock(),motion='e01ed7c',static='dcc3078',files={k:film.sha(Path(k).read_bytes())for k in sorted(src)})
 Path('lock.json').write_text(json.dumps(lock,indent=1))
 token=film.sha(Path('lock.json').read_bytes())
 film.profile={**film.profile,'id':version,'rooms':{s['src']:s['beat'] for s in cuts}}
 film.lock=lambda:film.sha(Path('lock.json').read_bytes())
 shots=[dict(id='H%02d'%(i+1),scene=s['src'],view=s['view'],frames=s['frames'],beat=s['beat'],continuity=s['continuity'],**{'in':s['offset']}) for i,s in enumerate(cuts)]
 spec=dict(title='二十天后见 · 混合剪辑',profile=version,kind='short',hookFrame=0,hook='扣具还在，人呢？切向搜救人员',lock=token,shots=shots)
 assert len(film.validate(spec))==4320
 film.test(dict(spec,kind='study',shots=shots[:2]))
 Path('timeline.json').write_text(json.dumps(dict(plan=spec,edit=cuts),ensure_ascii=False,indent=1))
 for k in 'PGMW':
  v=[s for s in cuts if s['src'][0]==k]
  print(k,len(v),sum(s['frames'] for s in v)/24)
 print(len(cuts))

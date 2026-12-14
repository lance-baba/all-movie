import os,json,subprocess as sp
from pathlib import Path
D=Path(os.environ['D'])
def write(p,data):Path(p).write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')
log=json.load(open('actions.json'))
cuts=json.load(open('profile.json'))['cuts']
for row in log['shots']:row.update(actions=[],reason='')
def take(name,fn,shots,title,params,contact,curve,example,notes):
 key='twice-'+name+'-v1'
 folder=Path('action-takes')/key
 (folder/'demo.mjs').write_text("""import {"""+fn+"""} from './rig.mjs'
const params=JSON.parse(process.argv[2]??'{}')
for(let f=0;f<1080;f++)console.log(JSON.stringify("""+fn+"""((f+.5)/24,params)))
""")
 sources=[p.name for p in sorted(folder.iterdir()) if p.suffix in ('.mjs','.inc')]
 write(folder/'take.json',dict(title=title,contacts=contact,curve=curve,params=params,sources=sources,preview='example.mp4',run='node demo.mjs 输出 1080 帧 JSON Lines。可传部分参数 JSON 覆盖 take.json。完整镜头绑定见 films/twice/resolve.cpp，按该片 README 复拍。',note='渲染段落见样片，时序提取为独立函数。限本片技术候选，独立观众原速评价及换道具复验待做。'))
 rows=[json.loads(s) for s in sp.check_output(['node',folder/'demo.mjs']).splitlines()]
 assert len(rows)==1080
 if name=='signal':assert [r['swing'] for r in rows]==list(map(float,(D/'beats').read_text().split()))
 if name=='circuit':assert rows[378]['work']==0 and rows[980]['work']==1
 if name=='beam':assert rows[520]['x']<rows[570]['x'] and rows[760]['strength']==1
 for shot,note in zip(shots,notes,strict=True):
  log['shots'][shot]['actions'].append(dict(id=key,status='passed',note=f'F{cuts[shot][0]} · '+note))
 sp.run(['ffmpeg','-nostdin','-v','error','-y','-i',D/'site/twice.mp4','-ss',str(example[0]),'-t',str(example[1]),'-vf','scale=640:320','-c:v','libx264','-crf','18','-c:a','aac','-b:a','96k','-movflags','+faststart',folder/'example.mp4'],check=True)
take('signal','sampleSignal',[0,4,5,10],'冲击传导与颗粒回应',dict(events=[.25,1.125,2.125,18.25,19.125,20.125,37.125,39],decay=7,frequency=43,axis=[.00166,0,.00038],amount=1,gain=1.15),'杯沿贴支撑面，位移 Y 为零。五倍近景单位。设备镜头仅传入机身震动引起的取景偏移。石灰按重力落至地面后消隐。','阻尼正弦叠加 shake 底噪，杯身九档位姿插值，敲击后颗粒延时发射。',[35.75,4.25],['杯与砂粒三次响应','停转前有取景微震','熄灯后楼板三次落灰','杯口两次响应，敲击间隔 1.875 秒'])
take('circuit','sampleCircuit',[1,2,3,4,5,6,8,11],'工灯熄灭、复电与独立车灯脉冲',dict(off=[14.94,15.32],on=[40.36,40.69],frequency=7.8,width=.041,phase=1.38),'灯具支架固定。工作灯混合两套光照，警灯光晕须通过视线及像素深度判断。','双脉冲，失电预闪和复电预闪，平滑过渡。',[39.95,4.3],['街口车顶双闪','水面红光变化','夜间工灯通电','失电，投射一起收暗','遮住灯体时约束眩光','应急色落在近景','保持暗场','复电，灯亮后脚步接近'])
take('beam','sampleBeam',[5,6,7,8,9,10,11],'搜索光扫过目标后停留',dict(path=[[498,582,-.91,1.73],[582,660,.88,-1.22],[660,762,-.44,.74]],fade=[20.7,22,40.4,41.4],radius=.56,focus=.28),'光束在镜头投影空间瞄准，响应来自可见三维表面。可调范围按半画宽计。','三段平滑寻迹，停留时保留手部低幅漂移。',[24.25,3.25],['冷光开始介入','扫向碎石','扫过杯子','缩小光束','定住目标','停留观察','工灯接管'])
assert all(r['actions'] for r in log['shots'])
write('actions.json',log)
